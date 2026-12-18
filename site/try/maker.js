// SPDX-License-Identifier: Apache-2.0
"use strict";

// Parse as an isolated image. Only its 64 by 64 alpha mask goes to C.
async function bt_mask(text) {
    if (text.length > 65536 || /<!|\0/.test(text)) throw Error();
    const svg = new DOMParser().parseFromString(text, "image/svg+xml").documentElement;
    if (svg.localName !== "svg" || svg.namespaceURI !== "http://www.w3.org/2000/svg") throw Error();
    for (const el of [svg, ...svg.querySelectorAll("*")]) {
        if (!/^(svg|g|path|circle|rect|ellipse|polygon|polyline|line)$/.test(el.localName) ||
            el.namespaceURI !== svg.namespaceURI) throw Error();
        for (const a of el.attributes) {
            if (/^on|href|style/i.test(a.localName) || /url/i.test(a.value)) throw Error();
        }
    }
    const image = new Image();
    svg.setAttribute("width", 64);
    svg.setAttribute("height", 64);
    image.src = "data:image/svg+xml," + encodeURIComponent(new XMLSerializer().serializeToString(svg));
    await image.decode();
    const canvas = document.createElement("canvas");
    canvas.width = canvas.height = 64;
    const ctx = canvas.getContext("2d");
    ctx.drawImage(image, 0, 0);
    const alpha = ctx.getImageData(0, 0, 64, 64).data.filter((_, i) => i % 4 === 3);
    if (!alpha.some(Boolean)) throw Error();
    return alpha;
}

async function bt_pack(bytes) {
    const view = new DataView(bytes);
    const digest = await crypto.subtle.digest("SHA-256", bytes.slice(36));
    if (view.getUint32(0) !== 0x42545001 ||
        !new Uint8Array(digest).every((v, i) => v === view.getUint8(4+i))) throw Error();
    const size = `${view.getUint16(36,true)}x${view.getUint16(38,true)}`;
    const n = view.getUint32(40,true), logo = view.getUint32(44,true);
    const start = 48 + 16 * 6; // v1 has sixteen day/night RGB888 pairs
    if (n > 16384 || logo > 65536 || bytes.byteLength !== start + n + logo) throw Error();
    const decoder = new TextDecoder("utf-8", {fatal: true});
    const product = JSON.parse(decoder.decode(bytes.slice(start, start+n)));
    const fields = [product.theme.ink, product.theme.mark, product.model];
    if (fields.some(v => typeof v !== "string")) throw Error();
    return {size, fields, svg: decoder.decode(bytes.slice(start+n))};
}

function bt_maker(root, config, wasm, sim, resize, step, replay) {
    const get = id => root.querySelector("#" + id);
    const fields = ["ink", "mark", "name"].map(get);
    const m = config.maker;
    const brand = wasm.cwrap("bt_sim_brand", "number",
        ["number", "number", "number", "string", "number"]);
    let mask, fileError = false, svg = config.logo;
    const current = () => fields.map(el => el.value.trim());
    function apply() {
        const [ink, mark, name] = current();
        const valid = c => /^#[0-9a-f]{6}$/i.test(c);
        for (const el of root.querySelectorAll("[data-swatch]")) {
            const c = get(el.dataset.swatch).value;
            el.style.background = valid(c) ? c : "";
        }
        let error;
        if (fileError) error = m.errors[5];
        else if (!valid(ink) || !valid(mark)) error = m.errors[0];
        else if (!/^[A-Za-z0-9\u0980-\u09ff .-]{1,14}$/.test(name)) error = m.errors[4];
        else {
            const rc = brand(sim(), parseInt(ink.slice(1),16), parseInt(mark.slice(1),16),
                name === m.start[2] && !mask ? "" : name, Number(!!mask));
            if (rc) error = m.errors[rc];
            else {
                if (mask) wasm.HEAPU8.set(mask, wasm._bt_sim_logo(sim()));
                root.querySelector(".device").style.setProperty("--ink", ink);
                step();
            }
        }
        get("feedback").textContent = error || m.good;
        get("feedback").toggleAttribute("data-error", !!error);
        get("save").disabled = get("replay").disabled = !!error;
        return !error;
    }
    const fill = values => fields.forEach((el, i) => el.value = values[i]);
    fields.forEach(el => el.oninput = () => {
        if (apply() && el.id === "name") replay();
    });
    get("replay").onclick = replay;
    get("reset").onclick = () => {
        fill(m.start);
        get("logo").value = "";
        mask = null;
        svg = config.logo;
        fileError = false;
        apply();
    };
    get("logo").onchange = async e => {
        const file = e.target.files[0];
        if (!file) return;
        try {
            const pack = /\.btp$/i.test(file.name);
            if (file.size > (pack ? 83000 : 65536)) throw Error();
            const data = pack ? await bt_pack(await file.arrayBuffer()) : {svg: await file.text()};
            if (pack && !Object.hasOwn(config.phones, data.size)) throw Error();
            const pixels = await bt_mask(data.svg);
            if (file !== get("logo").files[0]) return;
            fileError = false;
            mask = pixels;
            svg = data.svg;
            if (pack) {
                fill(data.fields);
                resize(data.size);
            }
            if (apply()) replay();
        } catch {
            fileError = true;
            apply();
        }
    };
    function save(name, text, type) {
        const a = document.createElement("a");
        a.href = URL.createObjectURL(new Blob([text], {type}));
        a.download = name;
        a.click();
        setTimeout(() => URL.revokeObjectURL(a.href), 1000);
    }
    get("save").onclick = () => {
        if (!apply()) return;
        const [ink, mark, model] = current();
        const device = "sim-" + root.querySelector("[data-size][aria-pressed=true]").dataset.size;
        const product = {id:"preview", maker:model, model, device, theme:{ink, mark},
            logo:"logo.svg", countries:["BD"], languages:["en"], default_language:"en",
            text_size:"regular"};
        save("product.json", JSON.stringify(product, null, 2) + "\n", "application/json");
    };
    get("download").onclick = () => save("logo.svg", svg, "image/svg+xml");
    return {apply};
}
