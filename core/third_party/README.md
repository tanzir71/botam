# Text libraries

`tools/fonts.py` pins the three upstream revisions and checks the SHA-256 of
each download. It extracts the sources and licence notices under `build/`.
HarfBuzz builds as one C++ translation unit with `HB_TINY`; stb_truetype and
the core build as C11. Only the three compiled Anek subsets reach the rasterizer.

HarfBuzz has process-wide caches and allocator hooks without a user pointer.
The adapter binds one instance at a time and runs the cache destructors on
shutdown. Release the core before replacing its arena.
