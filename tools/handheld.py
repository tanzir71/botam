# SPDX-License-Identifier: Apache-2.0
"""Build model-specific UMS9117 RAM images, without connecting a phone."""
import hashlib
import json
from pathlib import Path
import re
import subprocess
import sys
import tarfile
from urllib.request import urlopen
from zipfile import ZipFile, ZIP_DEFLATED

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build"
OUT = BUILD / "handheld"
FP = OUT / "drivers"
REV = "0311a6d5166a94066463ce65bad0d214daa394ed"
SHA = "7ec6bb56c46f6b12a6f4f50e456ae18f51ac67309c6e26e974d759c176b06da2"
PREFIX = "arm-none-eabi-"
CPU = ["-mcpu=cortex-a7", "-mthumb", "-mfloat-abi=soft"]
FLAGS = CPU + ["-Os", "-fno-pie", "-ffunction-sections", "-fdata-sections",
               "-fno-unwind-tables", "-fno-asynchronous-unwind-tables", "-DNDEBUG"]
WARN = ["-Wall", "-Wextra", "-Wpedantic", "-Werror"]
DEFAULT = "nokia-110-4g-ta1543"
# Pinned README model list and UMS9117 lcd_config.h. Width, height, nominal
# ppi, panel identifier, SPI mode, RGB level, white level. The TA-1278 uses
# the driver's GC9305 table shared with the 225. Only the flip's main LCD.
BOARDS = {
    DEFAULT:                (128, 160, 114, 0x773503, 3, 0x0e, 0),
    "nokia-106-4g-ta1553":  (128, 160, 114, 0x83760f, 3, 0x0e, 0),
    "nokia-3210-4g-ta1618": (240, 320, 167, 0x8888b6, 1, 0x14, 0x14),
    "nokia-215-4g-ta1278":  (240, 320, 167, 0x009305, 1, 0x16, 0x16),
    "hmd-2660-flip-ta1711": (240, 320, 143, 0x009307, 3, 0x19, 0),
}


def bt_board(board):
    width, height, ppi, panel, spi, rgb, white = BOARDS[board]
    flags = [f'-DBT_BOARD_ID="{board}"', f"-DBT_LCD_ID={panel}", f"-DBT_SPI_MODE={spi}",
             f"-DBT_LCD_WIDTH={width}", f"-DBT_LCD_HEIGHT={height}", f"-DBT_LCD_PPI={ppi}",
             f"-DBT_BL_RGB={rgb}", f"-DBT_BL_WHITE={white}"]
    if board == "hmd-2660-flip-ta1711":
        flags.append("-DBT_FLIP=1")
    return flags


def bt_drivers():
    path = BUILD / "fp.tar.gz"
    if not path.is_file():
        url = f"https://codeload.github.com/ilyakurdyukov/fpdoom/tar.gz/{REV}"
        with urlopen(url, timeout=90) as response:
            path.write_bytes(response.read())
    if hashlib.sha256(path.read_bytes()).hexdigest() != SHA:
        raise ValueError("Unexpected driver archive; remove build/fp.tar.gz and retry")
    with tarfile.open(path) as archive:
        for item in archive:
            if not item.isfile():
                continue
            rel = Path(item.name).relative_to("fpdoom-" + REV)
            if rel.parts[0] not in ("ums9117", "fpdoom", "LICENSE"):
                continue
            dst = FP / rel
            dst.parent.mkdir(parents=True, exist_ok=True)
            content = archive.extractfile(item).read()
            if not dst.exists() or dst.read_bytes() != content:
                dst.write_bytes(content)


def bt_run(*args):
    subprocess.run(args, cwd=ROOT, check=True)


def bt_compile(src, extra, directory=OUT):
    cxx = src.suffix == ".cc"
    obj = directory / ("-".join(src.relative_to(ROOT).parts) + ".o")
    compiler = PREFIX + ("g++" if cxx else "gcc")
    flags = FLAGS + extra
    dep = obj.with_suffix(".d")
    stamp = obj.with_suffix(".flags")
    tag = repr(flags)
    if obj.exists() and dep.exists() and stamp.exists() and stamp.read_text() == tag:
        files = dep.read_text().replace("\\\n", " ").split(":", 1)[1].split()
        if all((ROOT / p).exists() and (ROOT / p).stat().st_mtime <= obj.stat().st_mtime
               for p in files):
            return obj
    if src.suffix != ".s":
        # Generated tables and HarfBuzz are on system include paths.
        flags += ["-MD", "-MF", dep]
    bt_run(compiler, *flags, "-c", src, "-o", obj)
    stamp.write_text(tag)
    return obj


def bt_image(directory, board):
    elf = directory / "botam.elf"

    def inspect(tool, *args):
        return subprocess.check_output([PREFIX+tool, *args, elf], text=True)

    names = inspect("nm", "-n")
    (directory / "symbols.txt").write_text(names)
    symbols = {name: int(addr, 16) for addr, _, name in
               re.findall(r"^([0-9a-f]+) (\w) (\S+)$", names, re.M)}
    forbidden = re.compile(r"flash|nand|nor_write|sdio|sfc_|imei|calibrat|modem|nvram|"
                           r"nv_?(write|erase)|write_?nv|efuse|bt_preview|bt_languages|"
                           r"bt_font_([3-9]|\d\d)|bt_sim_|_sbrk|_impure_ptr|_fclose_r|"
                           r"_fflush_r", re.I)
    bad = [line for line in names.splitlines() if forbidden.search(line)]
    if bad or inspect("nm", "-u").strip():
        raise ValueError(f"Unexpected symbols: {bad}")
    header = inspect("readelf", "-h")
    entry = int(re.search(r"Entry point address:\s*(\S+)", header)[1], 16)
    if not re.search(r"Machine:\s+ARM\b", header) or entry != 0x80100000:
        raise ValueError("Wrong architecture or load address")
    for name in ("_start", "bt_core_step", "sys_framebuffer", "sys_event", "sys_brightness",
                 "bt_english", "bt_bangla", "__wrap__malloc_init"):
        if name not in symbols:
            raise ValueError("Missing " + name)
    startup = inspect("objdump", "-d", "--disassemble=entry_main")
    if "<__wrap__malloc_init>" not in startup or "<_malloc_init>" in startup:
        raise ValueError("Startup does not use the bounded allocator")
    if "<__wrap_scan_firmware>" not in startup:
        raise ValueError("Startup does not select the board before display detection")
    sections = inspect("objdump", "-h")
    allocated = re.findall(r"^\s*\d+\s+(\S+).*\n[^\n]*\bALLOC\b", sections, re.M)
    if set(allocated) != {".text", ".bss"}:
        raise ValueError(f"Unexpected RAM layout: {allocated}")
    code = symbols["__bt_code_end"] - entry
    heap = symbols["__bt_heap_limit"]
    if not 0 < code <= 768*1024 or not 0 < heap <= 4*1024*1024:
        raise ValueError(f"Over budget: code={code}, heap={heap}")
    image = directory / "botam.bin"
    bt_run(PREFIX+"objcopy", "-O", "binary", "-j", ".text", elf, image)
    data = image.read_bytes()
    if (data[:4] != b"DHTB" or int.from_bytes(data[48:52], "little")+512 != len(data)
            or len(data) != symbols["__image_size"]):
        image.unlink()
        raise ValueError("Bad RAM image header")
    print(f"{board}: {len(data)} bytes, ARM code {code}, heap cap {heap}. Untested on hardware.")
    width, height, _, panel, *_ = BOARDS[board]
    return {"board": board, "file": board + ".bin", "screen": f"{width}x{height}",
            "panel_id": f"{panel:#08x}", "load_address": hex(entry), "bytes": len(data),
            "code_bytes": code, "bss_bytes": symbols["__bss_size"], "heap_limit": heap,
            "sha256": hashlib.sha256(data).hexdigest()}


def bt_host(target):
    exe = OUT / ("host-" + target)
    host = BUILD / target
    sanitize = ["-fsanitize=address,undefined", "-fno-omit-frame-pointer", "-no-pie"]
    bt_run("cc", "-std=c11", *WARN, *(sanitize if target == "test" else []),
           "-DBT_HOST_TEST", "-DUMS9117=1", *bt_board(DEFAULT),
           "-Icore/include", "-Icore/src", "-Iports/template",
           "-Iports/handheld", "-Itests/port", "-Ibuild/deps", "-Ibuild", "-I"+str(FP/"fpdoom"),
           "ports/handheld/nokia.c", "ports/template/bt_port_template.c", "tests/core/handheld.c",
           "tests/port/bt_port_check.c", host/"libbotam.a", host/"libbt_fonts.a",
           "-lstdc++", "-lm", "-o", exe)
    bt_run(exe)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    target = sys.argv[1] if len(sys.argv) > 1 else DEFAULT
    if len(sys.argv) > 2 or target not in (*BOARDS, "all", "sim", "test"):
        raise SystemExit("usage: python3 tools/handheld.py [all|sim|test|" + "|".join(BOARDS) + "]")
    bundle = OUT / "botam-devices.zip"
    if target == "all":
        bundle.unlink(missing_ok=True)
    bt_drivers()
    if target in ("sim", "test"):
        bt_host(target)
        return
    driver = FP / "ums9117"
    common = FP / "fpdoom"
    flags = ["-Icore/src", "-Icore/include", "-Iports/template", "-isystem",
             "build/deps", "-Ibuild"]
    cxx = ["-std=c++17", "-fno-exceptions", "-fno-rtti", "-fno-threadsafe-statics",
           "-fno-use-cxa-atexit"]
    objects = [bt_compile(ROOT / "core/third_party/hb.cc", flags+cxx)]
    objects.append(bt_compile(ROOT / "core/third_party/stb.c", flags))
    platform = ["-ffreestanding", "-fno-strict-aliasing", "-DUMS9117=1", "-DTWO_STAGE=0",
                "-DCXX_SUPPORT", "-I"+str(common), "-isystem", common / "include"]
    for filename in ("start.s", "asmcode.s", "usbio.c", "entry.c", "syscode.c", "syscomm.c"):
        objects.append(bt_compile(driver / filename, platform))
    for filename in ("common.c", "libc.c"):
        objects.append(bt_compile(common / filename, platform))
    sources = sorted((ROOT / "core/src").rglob("*.c"))
    sources += [BUILD / "deps/strings.c", BUILD / "deps/fonts.c",
                ROOT / "ports/template/bt_port_template.c"]
    for src in sources:
        objects.append(bt_compile(src, flags + WARN + ["-std=c11"]))
    # Keep the vendor-independent FPDoom layout. Mark where code ends before
    # the linker folds fonts and other read-only data into the load image.
    script = (driver / "ums9117_fdl2.ld").read_text()
    script = script.replace("*(.rodata", "__bt_code_end = .;\n\t\t*(.rodata")
    ld = OUT / "ram.ld"
    ld.write_text(script)
    images = []
    for board in BOARDS if target == "all" else [target]:
        directory = OUT if board == DEFAULT else OUT / board
        directory.mkdir(exist_ok=True)
        (directory / "botam.bin").unlink(missing_ok=True)
        extra = ["-std=c11", "-DUMS9117=1", "-I"+str(common)] + bt_board(board)
        adapter = bt_compile(ROOT / "ports/handheld/nokia.c", flags + WARN + extra, directory)
        bt_run(PREFIX+"gcc", *CPU, "-nostdlib", "-static", "-T", ld,
               "-Wl,--gc-sections,--wrap=_malloc_init,--wrap=scan_firmware",
               "-Wl,--defsym=__bt_heap_limit=4194304", "-Wl,-Map="+str(directory / "botam.map"),
               *objects, adapter, "-Wl,--start-group", "-lm", "-lc", "-lgcc", "-Wl,--end-group",
               "-o", directory / "botam.elf")
        images.append((directory / "botam.bin", bt_image(directory, board)))
    if target == "all":
        manifest = {"status": "RAM only; untested on hardware", "driver_revision": REV,
                    "images": [info for _, info in images]}
        with ZipFile(bundle.with_suffix(".tmp"), "w", compression=ZIP_DEFLATED) as out:
            out.writestr("manifest.json", json.dumps(manifest, indent=2) + "\n")
            out.write(ROOT / "ports/handheld/README.md", "README.md")
            out.write(ROOT / "LICENSE", "LICENSE")
            out.write(ROOT / "NOTICE", "NOTICE")
            out.write(FP / "LICENSE", "licences/FPDoom.txt")
            out.write(ROOT / "design/icons/LICENSE", "licences/Phosphor.txt")
            out.write(Path("/usr/share/doc/libnewlib-arm-none-eabi/copyright"),
                      "licences/newlib.txt")
            for name in ("deps/HarfBuzz-COPYING", "deps/HarfBuzz-COPYING.unicode",
                         "stb-LICENSE", "Anek-OFL.txt"):
                out.write(BUILD / name, "licences/" + Path(name).name)
            for path, info in images:
                out.write(path, info["file"])
        bundle.with_suffix(".tmp").replace(bundle)


if __name__ == "__main__":
    main()
