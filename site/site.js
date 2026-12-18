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

bt_menu();
