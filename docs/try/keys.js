// SPDX-License-Identifier: Apache-2.0
"use strict";

async function bt_preview() {
    const root = document.querySelector("[data-config]");
    const config = JSON.parse(root.dataset.config);
    const device = root.querySelector(".device");
    const keys = root.querySelector("#keys");
    const canvas = device.querySelector("canvas");
    const output = root.querySelector("[role=status]");
    const sizes = root.querySelectorAll("button[data-size]");
    const ctx = canvas.getContext("2d", {alpha: false});
    const held = new Map();
    const keyboard = {
        arrowup: "up", arrowdown: "down", arrowleft: "left", arrowright: "right",
        enter: "centre", q: "soft_left", e: "soft_right", c: "call", escape: "end"
    };
    let sim = 0, start, timer, frame, animation, maker;
    try {
        const wasm = await Botam();
        const keyCode = wasm.cwrap("bt_sim_key", "number", ["string"]);
        const title = wasm.cwrap("bt_sim_title", "string", ["number"]);
        const note = root.querySelector("#event-note");
        let words;
        function install() {
            const ptr = wasm._bt_sim_words(sim);
            if (!ptr || words.length > 120000) return false;
            wasm.HEAPU8.set(words, ptr);
            return wasm._bt_sim_install(sim, words.length) === 0;
        }

        function draw() {
            const pixels = wasm._bt_sim_pixels(sim) >>> 1;
            for (let i = 0; i < frame.data.length / 4; ++i) {
                const p = wasm.HEAPU16[pixels + i];
                frame.data[4*i] = Math.floor((p >> 11) * 255 / 31);
                frame.data[4*i+1] = Math.floor(((p >> 5) & 63) * 255 / 63);
                frame.data[4*i+2] = Math.floor((p & 31) * 255 / 31);
                frame.data[4*i+3] = 255;
            }
            ctx.putImageData(frame, 0, 0);
            const label = title(sim);
            if (output.textContent !== label) output.textContent = label;
            canvas.setAttribute("aria-label", label);
        }

        function step(code = 0, up = false) {
            cancelAnimationFrame(animation);
            clearTimeout(timer);
            const ms = Math.floor(performance.now() - start);
            const wait = wasm._bt_sim_step(sim, ms, code, Number(up)) >>> 0;
            draw();
            if (wait < 0xffffffff) timer = setTimeout(step, wait);
        }

        function replay(ready = false) {
            cancelAnimationFrame(animation);
            clearTimeout(timer);
            const now = new Date();
            const begin = performance.now();
            function paint() {
                const t = Math.floor(performance.now() - begin);
                if (t >= 1000) return step();
                wasm._bt_sim_start(sim, now.getHours()*60 + now.getMinutes(),
                    now.getFullYear(), now.getMonth()+1, now.getDate(), t);
                draw();
                animation = requestAnimationFrame(ready === true ? () => step() : paint);
            }
            paint();
        }

        function down(name, source) {
            if (held.has(source) || [...held.values()].includes(name)) return;
            if (note) note.textContent = "";
            held.set(source, name);
            keys.querySelector(`[data-key="${name}"]`).dataset.held = "";
            step(keyCode(name));
        }

        function up(source) {
            const name = held.get(source);
            if (!name) return;
            held.delete(source);
            delete keys.querySelector(`[data-key="${name}"]`).dataset.held;
            step(keyCode(name), true);
        }

        function resize(size) {
            clearTimeout(timer);
            if (note) note.textContent = "";
            held.clear();
            if (sim) wasm._bt_sim_close(sim);
            const [w, h] = size.split("x").map(Number);
            sim = wasm._bt_sim_open(w, h);
            if (!sim) throw Error(config.error);
            if (words && !install()) note.textContent = config.missingWords;
            start = performance.now();
            const body = config.phones[size];
            const [width, height] = body.size;
            function place(el, [x, y, a, b]) {
                el.style.left = `${100*x/width}%`;
                el.style.top = `${100*y/height}%`;
                el.style.width = `${100*a/width}%`;
                el.style.height = `${100*b/height}%`;
            }
            device.style.setProperty("--body", width + "px");
            device.style.setProperty("--radius", (w === 128 ? 34 : 36) + "px");
            device.style.setProperty("--ink", "var(--bg-stage)");
            device.style.aspectRatio = `${width}/${height}`;
            device.querySelector("img").src = body.image;
            canvas.width = w;
            canvas.height = h;
            frame = ctx.createImageData(w, h);
            const [sx, sy, sw, sh] = body.screen;
            const scale = Math.min(sw / w, sh / h, w === 128 ? 1.5 : 1);
            place(canvas, [sx + (sw-w*scale)/2, sy + (sh-h*scale)/2, w*scale, h*scale]);
            keys.replaceChildren();
            const [x, y, a, b] = body.direction;
            const [cx, cy, cw, ch] = body.centre;
            const inset = `${100*(cy-y)/b}%`;
            const end = `${100*(cy+ch-y)/b}%`;
            const pads = {
                up: [x, y, a, cy-y], down: [x, cy+ch, a, y+b-cy-ch],
                left: [x, y, cx-x, b], right: [cx+cw, y, x+a-cx-cw, b],
                centre: body.centre, ...body.keys
            };
            for (const [name, box] of Object.entries(pads)) {
                const button = document.createElement("button");
                button.dataset.key = name;
                button.setAttribute("aria-label", config.names[name] || name);
                place(button, box);
                if (name === "left") {
                    button.style.clipPath = `polygon(0 0,100% ${inset},100% ${end},0 100%)`;
                }
                if (name === "right") {
                    button.style.clipPath = `polygon(100% 0,0 ${inset},0 ${end},100% 100%)`;
                }
                button.onpointerdown = e => {
                    if (e.button !== 0) return;
                    e.preventDefault();
                    button.setPointerCapture(e.pointerId);
                    down(name, e.pointerId);
                };
                button.onpointerup = button.onlostpointercapture = button.onpointercancel =
                    e => up(e.pointerId);
                button.onclick = e => {
                    // Touch clicks may have detail 0 too. Pointer events already
                    // delivered those presses; only synthesize keyboard/AT clicks.
                    if (e.detail === 0 && !e.pointerType) {
                        down(name, "activate");
                        up("activate");
                    } else button.blur();
                };
                keys.append(button);
            }
            for (const button of sizes) {
                button.setAttribute("aria-pressed", String(button.dataset.size === size));
            }
            maker?.apply();
            step();
        }
        resize(sizes[0].dataset.size);
        fetch("bn.words?v=" + config.wordHash.slice(0, 12)).then(async response => {
            if (!response.ok) throw Error();
            const bytes = new Uint8Array(await response.arrayBuffer());
            if (bytes.length > 120000) throw Error();
            const hash = new Uint8Array(await crypto.subtle.digest("SHA-256", bytes));
            if (Array.from(hash, b => b.toString(16).padStart(2, "0")).join("") !== config.wordHash)
                throw Error();
            words = bytes;
            if (!install()) throw Error();
        }).catch(() => { note.textContent = config.missingWords; });
        if (config.maker) {
            maker = bt_maker(root, config, wasm, () => sim, resize, step, replay);
            maker.apply();
        }
        // Home is already available. Replace the first frame at the next paint.
        replay(true);
        for (const button of root.querySelectorAll("[data-event]")) {
            const demo = ["alarm", "storm", "prayer", "power-cut"].indexOf(button.dataset.event) + 1;
            if (!demo && !["missed-call", "unknown", "scam-text"].includes(button.dataset.event)) continue;
            button.onclick = () => {
                step();
                const result = demo ? wasm._bt_sim_demo(sim, demo) :
                    button.dataset.event === "scam-text" ? wasm._bt_sim_scam(sim) :
                    wasm._bt_sim_ring(sim, Number(button.dataset.event === "unknown"));
                note.textContent = result ? (result === -1 ? config.busy : config.blocked) : "";
                step();
                button.blur();
                if (!result) device.scrollIntoView({block: "nearest"});
            };
        }
        sizes.forEach(button => {
            button.onclick = () => {
                resize(button.dataset.size);
                button.blur();
            };
        });
        document.addEventListener("keydown", e => {
            if (e.altKey || e.metaKey || e.ctrlKey || e.target.closest("input")) return;
            if (e.key === "Enter" && e.target.closest("a, button:focus-visible")) return;
            const name = keyboard[e.key.toLowerCase()] || (/^[0-9*#]$/.test(e.key) && e.key);
            if (!name) return;
            e.preventDefault();
            if (!e.repeat) down(name, e.code || e.key);
        });
        document.addEventListener("keyup", e => up(e.code || e.key));
        window.addEventListener("blur", () => [...held.keys()].forEach(up));
        device.oncontextmenu = e => e.preventDefault();
    } catch (error) {
        output.textContent = config.error;
        console.error(error);
    }
}

bt_preview();
