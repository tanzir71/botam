// SPDX-License-Identifier: Apache-2.0
"use strict";

function bt_menu() {
    const header = document.querySelector("header");
    const button = header.querySelector("button");
    const mobile = matchMedia("(max-width: 719px)");
    function toggle(open) {
        header.classList.toggle("open", open);
        button.setAttribute("aria-expanded", String(open));
    }
    button.hidden = false;
    button.onclick = () => toggle(!header.classList.contains("open"));
    header.onclick = event => {
        if (event.target.closest("a")) toggle(false);
    };
    document.addEventListener("keydown", event => {
        if (event.key === "Escape" && header.classList.contains("open")) {
            toggle(false);
            button.focus();
        }
    });
    mobile.onchange = () => toggle(false);
    header.addEventListener("focusout", event => {
        if (event.relatedTarget && !header.contains(event.relatedTarget)) toggle(false);
    });
}

function bt_rule(rules, answers) {
    return rules.find(rule => Object.entries(rule.when).every(
        ([name, options]) => options.includes(answers[name])
    ));
}

function bt_check(form) {
    const fit = JSON.parse(form.dataset.fit);
    const result = document.querySelector(".answer");
    const section = document.getElementById("check");
    section.querySelector("section").hidden = false;
    function update() {
        const answers = Object.fromEntries(new FormData(form));
        const rule = bt_rule(fit.rules, answers);
        result.querySelector("h2").textContent = rule.title;
        const note = fit.screen_note[answers.screen];
        result.querySelector("p").textContent = rule.text + (note ? " " + note : "");
        const link = result.querySelector("a");
        [link.textContent, link.href] = rule.action;
        result.querySelectorAll("img").forEach(img => {
            img.hidden = !img.src.endsWith("/" + fit.picture[answers.screen] + ".png");
            img.alt = rule.title + ". " + rule.text;
        });
    }
    function restore() {
        const values = location.hash.slice(7).split(",");
        if (location.hash.startsWith("#check=") && values.length === fit.questions.length &&
            fit.questions.every((q, i) => q.options.some(([v]) => v === values[i]))) {
            fit.questions.forEach((q, i) => { form.elements[q.id].value = values[i]; });
            section.scrollIntoView();
        }
        update();
    }
    form.onchange = () => {
        update();
        const values = Array.from(new FormData(form).values());
        history.replaceState(null, "", "#check=" + values.join(","));
    };
    window.addEventListener("hashchange", restore);
    restore();
}

function bt_day(day) {
    const times = [...day.querySelectorAll("button")];
    const screen = document.querySelector(".phone img:last-child");
    const sentence = day.querySelector("p");
    function position() {
        const active = day.querySelector("[aria-pressed=true]");
        day.style.setProperty("--elapsed", `${active.offsetLeft + active.offsetWidth / 2}px`);
    }
    function show(button) {
        times.forEach(b => b.setAttribute("aria-pressed", String(b === button)));
        position();
        const {skyName, text, screen: src} = button.dataset;
        day.closest(".hero").dataset.sky = skyName;
        screen.src = src;
        screen.alt = text;
        sentence.textContent = text;
    }
    times.forEach((button, i) => {
        button.disabled = false;
        button.onfocus = button.onclick = () => show(button);
        button.onkeydown = event => {
            if (!["ArrowLeft", "ArrowRight"].includes(event.key)) return;
            event.preventDefault();
            const step = event.key === "ArrowLeft" ? -1 : 1;
            times[(i + step + times.length) % times.length].focus();
        };
    });
    const now = new Date();
    const minute = 60 * now.getHours() + now.getMinutes();
    show(times.filter(t => Number(t.dataset.minute) <= minute).pop() || times[times.length - 1]);
    new ResizeObserver(position).observe(day);
}

// Native lazy loading may fetch several full photo rows on the first view.
function bt_photos() {
    const photos = document.querySelectorAll(".photo");
    if (!photos.length) return;
    function load(photo) {
        const img = photo.querySelector("[data-src]");
        img.src = img.dataset.src;
        img.hidden = false;
    }
    if (!("IntersectionObserver" in window)) {
        photos.forEach(load);
        return;
    }
    const observer = new IntersectionObserver(entries => {
        for (const entry of entries) {
            if (!entry.isIntersecting) continue;
            observer.unobserve(entry.target);
            load(entry.target);
        }
    }, {rootMargin: "280px 0px"});
    photos.forEach(photo => observer.observe(photo));
}

async function bt_copy(event) {
    event.preventDefault();
    const link = event.currentTarget;
    try {
        await navigator.clipboard.writeText(link.href);
        link.textContent = link.dataset.copied;
    } catch {
        window.prompt(link.dataset.manual, link.href);
    }
}

if (typeof document === "undefined") {
    module.exports = bt_rule;
} else {
    bt_menu();
    bt_photos();
    const day = document.querySelector(".day");
    if (day) bt_day(day);
    document.querySelectorAll("[data-copied]").forEach(link => { link.onclick = bt_copy; });
    const form = document.querySelector("[data-fit]");
    if (form) bt_check(form);
}
