# Fonts for the website

All are under the [SIL Open Font License 1.1](../../../LICENSES/OFL-1.1.txt), taken from the Fontsource packages on npm on 18 December 2026.

| File | Typeface | Use |
|---|---|---|
| `anek-bangla-latin-{400,500,600}-normal.woff2` | Anek Bangla, 2021 The Anek Project Authors | Everything in Latin letters |
| `anek-bangla-bengali-{400,500,600}-normal.woff2` | The same | Bangla. Give it a `unicode-range`, so a page with no Bangla never loads it |
| `ibm-plex-mono-latin-400-normal.woff2` | IBM Plex Mono, 2017 IBM Corp. | Code |
| `words-*.woff2` | Anek Devanagari and Anek Latin, 2021 The Anek Project Authors. Noto Sans Arabic, Thai, SC and Cyrillic, 2022 The Noto Project Authors | Only the letters of the words in "Sixteen languages", so they are about 1 KB each. A changed word needs a new file |

Unicode range for the Bengali files: `U+0951-0952, U+0964-0965, U+0980-09FE, U+200C-200D, U+20B9, U+25CC`.
