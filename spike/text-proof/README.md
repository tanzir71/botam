# Text proof

Question: can a tiny renderer draw Bangla correctly on a 240x320 screen inside the code budget?

Answer: yes. `result.png` shows two screens at twice real size, drawn by `main.c` with HarfBuzz and stb_truetype. Joined letters such as দুর্যোগ, ঘূর্ণিঝড় and ব্যালেন্স are right, and so is "৳১,২৫০".

| Measured on 18 December 2026 | Value |
|---|---|
| Whole program, x86-64, `-Os`, unused code removed | 284 KB of code |
| HarfBuzz with `HB_TINY`, before unused code is removed | 369 KB |
| Full screen redraw on a server CPU, no glyph cache | 0.74 ms |
| Anek Bangla, Bangla plus ASCII, hinting removed | 217 to 220 KB per weight |

Limits of this proof: it ran on a desktop CPU, not on a phone. Only Bangla and Latin were drawn. Icons are placeholder squares. Task T002 repeats it on ARM and adds Hindi, Urdu, Thai and Burmese.

Sources used: HarfBuzz `55bf903bbe1e`, stb `21866938dc82`, Anek Bangla from `google/fonts` (OFL).

To run it, put the three subset fonts beside the program as `Regular.ttf`, `Medium.ttf` and `SemiBold.ttf`, then:

    g++ -Os -DHB_TINY -fno-exceptions -fno-rtti -ffunction-sections -fdata-sections -c hb/src/harfbuzz.cc -o hb.o
    gcc -Os -ffunction-sections -fdata-sections -c main.c -o main.o
    g++ -Wl,--gc-sections main.o hb.o -o proof -lm && ./proof

`main.c` is throwaway code. Do not grow the core out of it.
