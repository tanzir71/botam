# Web and Lens

A button phone cannot run a browser. Lens is a small server that opens the page in Chromium and sends the phone a picture, or only the text.

## What people see

One Web screen with pinned sites and "Open an address". Arrows move between links, centre opens, left is options, right goes back. The strip under the status bar shows the address and the data used so far, because data costs money.

| Screen | Rule |
|---|---|
| `web-server-choice` | Shown once, before the first page. Nothing is chosen for the person |
| `web-pair` | Address and a code from the server. The code works once |
| `web-loading` | Shows data used. Centre is Stop |
| `web-page` | Focus box drawn by the phone |
| `web-text-only` | Large text, no pictures, links as rows. The cheapest way to read |
| `web-error` | Says what happened and what it cost |

Text only is the default when the signal is two bars or less. The choice is remembered for each site.

Pins are links, nothing more. All can be removed. Pick light sites that were tested through Lens. **No video and no sites that need a bank or wallet sign-in.**

If the port has no `BT_CAP_NET`, the Web tile says this phone cannot open pages.

## Focus script

`web/focus.js` runs in the page on the server.

- Finds visible links, buttons, fields and anything with a click handler.
- Sends `SoftLeft`, `SoftRight`, `Enter`, `Backspace`, arrows and digits as ordinary key events. These are KaiOS's names, so open KaiOS web apps can work.
- If a page handles arrows itself, the script steps aside.
- A pointer mode in Options covers pages that focus cannot reach.

## Server

Start from the ideas in [WRP](https://github.com/tenox7/wrp) and its client [Archaic](https://github.com/tenox7/archaic), both Apache-2.0.

**Measured while planning, one run on eight pages:** 5 to 20 KB per screen at 240x320, and about 150 MB of server memory per open page, from 17 to 598 MB. So a 2 GB server holds roughly 8 to 10 open pages. **Shared hosting cannot run it.** It needs a VPS or a home computer. Text only needs the same server memory but far less data.

## Protocol, version 0

One TLS connection. Frames are little endian: `type u8`, `flags u8`, `seq u16`, `length u32`, then the body. Largest body is 256 KB. Strings are `u16` length plus UTF-8. Unknown types are skipped.

| Type | From | Body |
|---|---|---|
| 1 HELLO | phone | version u8, width u16, height u16, codecs u8, language string, token string |
| 2 READY | server | version u8, limits: idle seconds u16, pages u8 |
| 3 OPEN | phone | mode u8 (0 picture, 1 text), url string |
| 4 KEY | phone | key u16 (`bt_key`), target u16 or 0xFFFF |
| 5 TEXT | phone | target u16, text string. Flag 1 means secret |
| 6 SCROLL | phone | dy i16 |
| 7 BACK | phone | empty |
| 8 ACK | phone | seq u16 of the last drawn TILES |
| 9 PAIR | phone | code string. Answered by a READY that carries a new token string |
| 16 PAGE | server | flags u8 (1 = HTTPS), url string, title string, height u32 |
| 17 TILES | server | scroll y u32, x u16, y u16, w u16, h u16, codec u8, data |
| 18 COPY | server | from y u16, to y u16, rows u16 |
| 19 TARGETS | server | count u16, then per target: id u16, kind u8 (link, button, text, secret, choice), x i16, y i16, w u16, h u16 |
| 20 STATUS | server | loading u8, kilobytes used u32 |
| 21 ERROR | server | code u16 |
| 22 DOC | server | text mode: count u16, then per block: kind u8 (heading, text, link, field), target u16, text string |

Codec 1, required: palette of up to 64 RGB565 colours, then 8-bit indices packed with raw deflate. Codec 2, optional: WebP.

The phone draws the focus box itself from TARGETS, so an arrow press answers at once even on a slow network. The server sends at most two unacknowledged TILES frames. Text is typed on the phone's own screen and sent whole. In text mode the phone shapes and draws the words itself with its own fonts.

## Privacy, not optional

- First use shows `web.server_text`. There is no default server.
- No phone number, IMEI, SIM or device ID is ever sent. The token is random, made by the server, and can be reset.
- The server keeps no address log and no page content on disk. Each session is a fresh browser profile in memory, wiped after 10 idle minutes. Keeping sign-ins is a choice per server, off by default.
- Pages of banks and mobile money providers are refused, with a pointer to Money. The list is a data file.
- The server blocks private network addresses, `file:` and its own metadata address, so a page request cannot reach the owner's network. Check after DNS lookup and after every redirect.
