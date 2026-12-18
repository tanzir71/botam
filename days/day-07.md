# Day 7: Build Botam for a Nokia

| | |
|---|---|
| Milestone | M3 In the hand, first build |
| Live at the end | A reproducible ARM build of the Botam core for one Nokia, the handheld port source and a local test guide. Mark it “untested on hardware” until the owner tests it. |
| Needs from the owner | Nothing to begin. For a device test: confirm the exact TA number and use a phone you own. Keep its files local. |
| Cards | T030, T031 |

## Order

1. **T030.** Read [the handheld notes](../docs/05-ports.md#handheld-port-a-real-nokia-no-calls) and [the cards](../tasks/M3.md). Start with the Nokia 110 4G TA-1543, 128×160, unless the owner identifies another supported model. Verify the exact revision, available RAM loading method and licences against upstream sources. Record a short buying and recovery note. Do not wait for a purchase to start coding.
2. **T031.** Start `ports/handheld/` and a separate cross-build target. Link the real C core, startup code, memory layout, display flush, clock, backlight and keypad into an ARM program for RAM. Keep simulator fonts and drafts out. First interaction: Home → Menu → Home. Use the existing port contract. Unsupported services stay disabled. Document the build command, toolchain, memory map, local inputs and output. Push the build and tests.
3. Run the owner-independent checks below. If model files or documented hardware details are missing, finish the cross-build and test the adapters with host fixtures where possible. Report exactly what still prevents a runnable image. Never substitute a simulator executable for a Nokia build.
4. **Owner only:** check the phone, run the temporary demo if supported, verify keys and return to normal. Stop if the phone refuses loading. No unlocking, flash writes, firmware replacement, SIM or network tests.

## Light checks

- Checker, privacy scan, port tests, native and sanitizer suites, WebAssembly build and the two-size walk.
- Keep output short: summarize required checks, inspect failure details only, and skip optional sweeps.
- Inspect the linked architecture, entry point, map and symbols. Fail on flash or protected-storage writers. Keep device files, dumps and binaries out of Git.
- Check 768 KB code and 4 MB heap including the framebuffer on this first build and every later phone build. Distinguish measured peaks from static bounds. Record any missing measurements.
- Keep the site at `browser`. Record the owner test separately from build results.

## Not today

Smart features start on Day 8. No ESP32, second device, permanent installation, calls, sound or sleep.

## If time runs short, drop in this order

1. USB scenario playback.
2. Extra documentation and videos. Keep the build, safety checks, limitations and recovery instructions.

## End of the day

Follow “Ending a day” in [AGENTS.md](../AGENTS.md). Then stop. Do not begin the next day.
