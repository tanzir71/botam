# Phonetic Bangla typing on 12 keys, and on-screen hints for the direction keys

Researched 18 December 2026. "Own calculation" marks numbers worked out for these notes; they are estimates, not published results. Licence names were read from the licence or metadata file unless the line says otherwise. Nothing here is legal advice.

## A1. What are the Avro Phonetic rules, and how can a keypad with no capitals tell ত from ট?

### Takeaway
Avro is a longest-match table of 289 Latin patterns with a few rules that look at the neighbouring letter. Capitals are the only thing that separates ত/ট, দ/ড, ন/ণ, র/ড়, শ/ষ and ি/ী. On a keypad both letters of each pair already sit on the same digit, so a word list can choose between them. Losing capitals costs little; putting three or four letters on one key costs more.

### Cited Findings

**How the engine works**
- The rule data holds 289 patterns, plus lists of vowels, consonants and the letters whose case matters (o i u d g j n r s t y z). Every other letter is lower-cased first — [rule data, pyAvroPhonetic avrodict.json](https://raw.githubusercontent.com/kaustavdm/pyAvroPhonetic/master/pyavrophonetic/resources/avrodict.json)
- The JavaScript original also has 289 patterns and tries them in list order at each position, with longer ones mostly placed first — [jsAvroPhonetic avro-lib.js](https://raw.githubusercontent.com/torifat/jsAvroPhonetic/master/src/avro-lib.js)
- 185 of the 288 different patterns produce a joined letter (own count from the same data; one pattern is listed twice). Clusters are listed pair by pair. A pair that is not listed stays unjoined, and some are deliberately unjoined, such as ksh, lkh and psh — [same data](https://raw.githubusercontent.com/kaustavdm/pyAvroPhonetic/master/pyavrophonetic/resources/avrodict.json)

**Rule table (own layout; digits added for this project).** All letter rules come from [the same rule data](https://raw.githubusercontent.com/kaustavdm/pyAvroPhonetic/master/pyavrophonetic/resources/avrodict.json). "Start" = at the start of a word or after another vowel. "After C" = after a consonant.

Vowels

| id | Avro Latin | Start | After C | Digits |
|---|---|---|---|---|
| inherent | o | অ (ও after a different vowel) | nothing written | 6 |
| aa | a | আ (য়া after a vowel other than a) | া | 2 |
| i-short | i | ই | ি | 4 |
| i-long | I, ee | ঈ | ী | 4, 33 |
| u-short | u, oo | উ | ু | 8, 66 |
| u-long | U | ঊ | ূ | 8 |
| ri | rri | ঋ | ৃ | 774 |
| e | e | এ | ে | 3 |
| oi | OI | ঐ | ৈ | 64 |
| o-full | O | ও | ো | 6 |
| ou | OU | ঔ | ৌ | 68 |
| ae | aZ (after C: Za) | অ্যা | ্যা | 29 (92) |

Consonants

| id | Avro Latin | Bangla | Digits | Twin on the same digits |
|---|---|---|---|---|
| k / kh | k, q / kh | ক / খ | 5, 7 / 54 | |
| g / gh | g / gh | গ / ঘ | 4 / 44 | |
| nga | Ng | ঙ | 64 | ং, ঞ |
| c / ch | c / ch | চ / ছ | 2 / 24 | |
| j / jh | j / jh | জ / ঝ | 5 / 54 | |
| nya | NG | ঞ | 64 | ঙ, ং |
| hard t / th | T / Th | ট / ঠ | 8 / 84 | ত / থ |
| hard d / dh | D / Dh | ড / ঢ | 3 / 34 | দ / ধ |
| hard n | N | ণ | 6 | ন |
| soft t / th | t / th | ত / থ | 8 / 84 | ট / ঠ |
| soft d / dh | d / dh | দ / ধ | 3 / 34 | ড / ঢ |
| n | n | ন | 6 | ণ |
| p / ph | p / ph, f | প / ফ | 7 / 74, 3 | |
| b / bh | b / bh, v | ব / ভ | 2 / 24, 8 | |
| m | m | ম | 6 | |
| z | z | য | 9 | |
| r | r | র | 7 | ড় |
| l | l | ল | 5 | |
| sh | sh, S | শ | 74, 7 | ষ |
| hard sh | Sh | ষ | 74 | শ |
| s | s | স | 7 | |
| h | h | হ | 4 | |
| flap r / rh | R / Rh | ড় / ঢ় | 7 / 74 | র / - |
| y | y after a vowel, Y anywhere (y at a word start gives ইয়) | য় | 9 | |

Marks and joins

| id | Avro Latin | Result | When |
|---|---|---|---|
| ya-phala | y or Z | ্য | after C |
| ra-phala | r | ্র | after C |
| ba-phala | w | ্ব | after C; otherwise ও, or ওয় at a word start before a vowel |
| reph | rr | র্ | not after C, and before a consonant |
| hasanta | ,, | U+09CD then U+200C | typed by hand, keeps the mark visible |
| khanda ta | t`` | ৎ | anywhere |
| chandrabindu | ^ | ঁ | anywhere |
| anusvara | ng | ং | when no vowel or h follows |
| bisarga | : | ঃ | anywhere |
| break or force | ` | nothing written | stops a join, or forces the vowel sign |
| ks | x | ক্স (এক্স at a start) | |
| khiya | kkh, kSh, kx | ক্ষ | |
| gya | gg, jNG | জ্ঞ | |
| ng + vowel | nga, ngi, ngu, nge, ngo | ঙ্গা, ঙ্গি, ঙ্গু, ঙ্গে, ঙ্গ | gives ঙ্গ, not ং |
| n before k group | nk, nkh, ngh | ঙ্ক, ঙ্খ, ঙ্ঘ | |
| n before c group | nc, nch, nj, njh | ঞ্চ, ঞ্ছ, ঞ্জ, ঞ্ঝ | |
| doubled | kk, cc, jj, tt, TT, dd, DD, nn, pp, bb, mm, ll | same letter joined | |
| soft cluster | nt, nd, ndh, nth, st, sth, kt, pt | ন্ত, ন্দ, ন্ধ, ন্থ, স্ত, স্থ, ক্ত, প্ত | |
| hard cluster | nT, nD, NT, ND, sT, ShT, ShTh, kT | ন্ট, ন্ড, ণ্ট, ণ্ড, স্ট, ষ্ট, ষ্ঠ, ক্ট | |

- Sounds that share digits although Avro tells them apart without capitals: kh and jh (54); ph, sh and Rh (74); g and h (4); k, j and l (5); p, r and s (7). The word list has to settle these too (read off the table above).
- Two surprises to carry over with care: in this data nch gives ঞ্ছ and nc gives ঞ্চ, and oo gives short উ, not ঊ — [rule data](https://raw.githubusercontent.com/kaustavdm/pyAvroPhonetic/master/pyavrophonetic/resources/avrodict.json)

**Other answers to the missing-capital problem**
- TT9, an open source Nokia-style T9 keyboard for Android, ships a Hinglish layout that is plain a-b-c to w-x-y-z on keys 2 to 9 with a word list behind it — [TT9 Hinglish.yml](https://raw.githubusercontent.com/sspanak/tt9/master/app/languages/definitions/Hinglish.yml)
- Its Hindi layout puts native letters on the key of their Latin sound. Key 8 carries त थ ट ठ together and key 3 carries द ध ड ढ, with no capital step — [TT9 Hindi.yml](https://raw.githubusercontent.com/sspanak/tt9/master/app/languages/definitions/Hindi.yml)

### Inferences
- **Own calculation, cost of no capitals.** The 20,000 most common Bangla words in a [subtitle frequency list](https://raw.githubusercontent.com/hermitdave/FrequencyWords/master/content/2018/bn/bn_full.txt) were spelled by a simple sound rule, all lower case. If the most common match is always taken, 97.7% of running words come out right. With the same words reduced to digits 2 to 9, the figure is 92.8%.
- **Own calculation, digit typing** (weighted by word use; counts digits, presses to reach the word, and the space):

| Word list size | Spellings held | Digit strings | Intended word first | In top 3 | In top 5 | Keystrokes per Bangla code point |
|---|---|---|---|---|---|---|
| 10,000 | one | 8,532 | 93.3% | 99.5% | 99.9% | 1.14 |
| 20,000 | one | 16,680 | 92.8% | 99.4% | 99.9% | 1.14 |
| 20,000 | with variants | 77,900 | 88.8% | 98.0% | 99.2% | 1.16 |
| 50,000 | with variants | 213,127 | 88.3% | 97.8% | 99.1% | 1.16 |

- These are best-case numbers. The ranking and the test use the same list, the person is assumed to type the expected spelling, and words outside the list are left out.
- Worked examples from that run, in rank order: 264 gives আমি, then বই, আনি. 8252 gives টাকা, then তাজা, তালা. 8253 gives তাকে, তাঁকে, টাকে. 54 gives কি, then কী. 8864 is তুমি and 226452 is বাংলা.
- Suggested design, three layers: (1) press each sound once and let the list rank the words; (2) step through at most five words with the direction keys; (3) a spell-it mode for new names, where repeated presses of one key cycle the native letters in twin order (8: ত থ ট ঠ; 3: দ ধ ড ঢ ফ), plus one key that swaps the last letter for its twin.
- The spell-it mode can drop the typed codes for hasanta, khanda ta, chandrabindu and bisarga, since a keypad cannot type ^ or a backtick easily. Put them on key 1 or on the twin-swap key.

### Gaps
- The OmicronLab help page for Avro Phonetic was not opened. The table comes from code derived from it.
- The rule table was read by machine and checked by eye, not tested against a running Avro install.
- Twin-swap and spell-it mode are proposals. No study of them was found.

## A2. What licences cover the open implementations and the data?

### Takeaway
For an Apache-2.0 product, avro.py (MIT or Apache-2.0) is the cleanest code to borrow. The Hunspell bn_BD list is GPL. The best frequency lists are CC BY-SA 4.0, so they would need to ship as a separate data file under that licence with credit.

### Cited Findings

| Item | Licence | Read where | Status |
|---|---|---|---|
| Avro Keyboard (omicronlab) | Mozilla Public License 1.1 | [MPL-1.1.txt in repo](https://raw.githubusercontent.com/omicronlab/Avro-Keyboard/master/MPL-1.1.txt) | Verified file; per-file headers not checked |
| jsAvroPhonetic | Mozilla Public License 1.1 | [README](https://raw.githubusercontent.com/torifat/jsAvroPhonetic/master/README.md), [licence file](https://raw.githubusercontent.com/torifat/jsAvroPhonetic/master/MPL-1.1.txt) | Verified |
| ibus-avro | Mozilla Public License 2.0 | [LICENSE](https://raw.githubusercontent.com/sarim/ibus-avro/master/LICENSE) | Verified |
| riti | Mozilla Public License 2.0 | [LICENSE](https://raw.githubusercontent.com/OpenBangla/riti/master/LICENSE) | Verified |
| OpenBangla Keyboard | GNU General Public License 3 | [LICENSE](https://raw.githubusercontent.com/OpenBangla/OpenBangla-Keyboard/master/LICENSE) | Verified |
| pyAvroPhonetic | GNU General Public License 3 or later | [LICENSE](https://raw.githubusercontent.com/kaustavdm/pyAvroPhonetic/master/LICENSE), [README](https://raw.githubusercontent.com/kaustavdm/pyAvroPhonetic/master/README.rst) | Verified |
| avro.py | MIT or Apache License 2.0, user's choice | [pyproject.toml](https://raw.githubusercontent.com/hitblast/avro.py/main/pyproject.toml), [LICENSE-MIT](https://raw.githubusercontent.com/hitblast/avro.py/main/LICENSE-MIT), [LICENSE-APACHE](https://raw.githubusercontent.com/hitblast/avro.py/main/LICENSE-APACHE) | Verified |
| TT9 code | Apache License 2.0 | [LICENSE.txt](https://raw.githubusercontent.com/sspanak/tt9/master/LICENSE.txt) | Verified for code; word lists not checked |
| IndicXlit code and models | MIT License | [LICENSE](https://raw.githubusercontent.com/AI4Bharat/IndicXlit/master/LICENSE), [README](https://raw.githubusercontent.com/AI4Bharat/IndicXlit/master/README.md) | Verified |
| Aksharantar data | CC BY for hand-collected pairs; CC0 for mined pairs and for existing sources | [dataset card](https://huggingface.co/datasets/ai4bharat/Aksharantar) | Card only |
| Dakshina data (Google) | CC BY-SA 4.0 | [README](https://raw.githubusercontent.com/google-research-datasets/dakshina/master/README.md) | Verified in README |
| BanglaTLit | MIT License | [LICENSE](https://raw.githubusercontent.com/farhanishmam/BanglaTLit/main/LICENSE) | Verified file; rights in the source posts not checked |
| Hunspell bn_BD (LibreOffice) | GNU General Public License 2 | [COPYING](https://raw.githubusercontent.com/LibreOffice/dictionaries/master/bn_BD/COPYING) | Verified |
| wordfreq | Apache License 2.0 for code; data files CC BY-SA 4.0 | [LICENSE.txt](https://raw.githubusercontent.com/rspeer/wordfreq/master/LICENSE.txt), [NOTICE.md](https://raw.githubusercontent.com/rspeer/wordfreq/master/NOTICE.md) | Verified |
| FrequencyWords (subtitle lists) | MIT License for code; CC BY-SA 4.0 for the lists | [README](https://raw.githubusercontent.com/hermitdave/FrequencyWords/master/README.md) | Verified in README |
| wikilangs/bn (Wikipedia statistics) | MIT, as stated on the card | [model card](https://huggingface.co/wikilangs/bn/blob/main/README.md) | Card only |
| Leipzig Corpora | CC BY for downloadable corpora, CC BY-NC for other data, according to a third party | [Danish language resource listing](https://sprogressource.digst.govcloud.dk/dataset/leipzig-corpora-collection) | **Not verified.** The project's [own terms page](https://wortschatz.uni-leipzig.de/en/usage) was behind a bot check |
| Google Input Tools / Google transliteration | - | - | **Not verified**, not opened |

- Aksharantar has about 1,231,000 Bengali training pairs, 11,000 validation pairs and 5,009 test pairs — [dataset card](https://huggingface.co/datasets/ai4bharat/Aksharantar)
- The wordfreq notice requires its author to be credited exactly as Robyn Speer — [NOTICE.md](https://raw.githubusercontent.com/rspeer/wordfreq/master/NOTICE.md)

### Inferences
- Two conflicts to clear up before shipping. Aksharantar marks its "existing sources" as CC0 while Dakshina itself is CC BY-SA 4.0, and it is unclear whether Dakshina is one of those sources. The pyAvroPhonetic data file calls its licence "MIT 1.1", which looks like a slip for MPL 1.1.
- The safest route for code is to write a new rule file from the table in A1, or to use avro.py. MPL code can sit beside Apache code if its files stay under MPL. GPL code and the bn_BD list should stay out of an Apache-2.0 build.
- The safest route for words is a separate data pack under CC BY-SA 4.0 with a credits file, or a list built from the CC0 and CC BY parts of Aksharantar with counts made in-house.

### Gaps
- Where avro.py took its rules from was not traced, so its MIT/Apache claim rests on its own statement.
- The licence of the Avro and riti dictionary data apart from the repository licence was not found.

## A3. What earlier work exists, and what do Bangladeshi users prefer today?

### Takeaway
Earlier Bangla keypads placed native letters on keys and needed many presses. No published Bangla phonetic T9 with measured results was found. Evidence for phonetic preference is indirect: in January 2023 the app Ridmik had over 50 million downloads against over 100,000 for the Bijoy app.

### Cited Findings
- A 2009 Dhaka conference paper lists the Bangla methods then in use: alphabet-order multitap, AKTEL's one-layer multitap, GrameenPhone's Amar Bhasha matrix, and Citycell's Latin-letter writing — [Prince et al., ICCIT 2009](https://enamulh.github.io/papers/bangla_text_entry.pdf)
- Its own design uses two presses per letter (row, then column) plus a word list seeded from Bangla SMS. The authors claim 60.34% fewer keystrokes than a general keypad and 70.82% fewer than a phonetic keypad, counted on about 100 messages — [same paper](https://enamulh.github.io/papers/bangla_text_entry.pdf)
- Sharmeen and others ordered letters by frequency from about 950,000 words, with vowels on key 9. They claim 30% less key jamming but report no user test and no keystroke rate — [arXiv 1009.4979](https://arxiv.org/pdf/1009.4979)
- A 2015 study with 15 people on a touch phone measured keystrokes per character of 5.08 (InScript), 6.23 (Swarachakra), 6.25 (Bhattacharya) and 7.86 (Panini). It gives no figure for Avro or Bijoy — [Sarcar, Arif and Mazalek](https://arxiv.org/pdf/1706.08205)
- Nokia patented a Hindi numeric-keypad method (filed 2001, granted 2005, listed as expired). Vowels sit on keys 2 and 3, consonants on 4 to 9 by sound class, marks on key 1, and the star key switches form. The sign or the full vowel is picked from context — [US6934564](https://patents.google.com/patent/US6934564)
- Quillpad did predictive Latin-to-Indic typing for full keyboards, trained on about 500,000 Hindi words. The paper reports no accuracy — [Ram Prakash, COLING workshop 2012](https://aclanthology.org/www.mt-archive.info/Coling-2012-Prakash.pdf)
- Google Play figures in January 2023: Ridmik over 50 million downloads, rated 3.9; another app named Bangla Keyboard over 1 million, rated 4.5; Bijoy over 100,000, rated 1.1. The article gives no market share and does not discuss phonetic layouts — [The Business Standard](https://www.tbsnews.net/features/panorama/why-not-ridmik-571026)

### Inferences
- The download gap fits the user's own choice of phonetic, but it does not prove it. People may install Ridmik for other layouts, and the Bijoy rating came during a row over making it compulsory.
- The 70.82% claim against phonetic typing concerns multitap spelling of sounds. One press per letter with a word list removes most of that cost (A1 estimate: about 1.14 keystrokes per code point).

### Gaps
- No survey with percentages on phonetic against fixed layouts in Bangladesh was found.
- Nothing solid was found on "Mayabi", on which Nokia models shipped Bangla input, or on Urdu 12-key phonetic input.
- Whether TT9 has a Bangla definition is unknown. Files named Bangla.yml and Bengali.yml do not exist in its definitions folder, but the folder listing could not be read.

## A4. Which Banglish spellings must the lookup accept?

### Takeaway
People drop vowels and swap bh for v freely. The research confirms that variation is wide, but no count of spellings per word was found. Index several digit strings for each word.

### Cited Findings
- Real examples for the same words: cholo and chlo; balo and vlo for ভালো; and many shortenings such as tnx and 10x — [BanglaTLit, EMNLP Findings 2024](https://aclanthology.org/2024.findings-emnlp.859.pdf)
- That data set has 42,705 samples, with 81,848 different Latin-script words against 60,644 in Bangla script — [same paper](https://aclanthology.org/2024.findings-emnlp.859.pdf)
- Avro already treats several spellings as equal: v = bh, f = ph, S = sh, ee = I, oo = u, q = k — [rule data](https://raw.githubusercontent.com/kaustavdm/pyAvroPhonetic/master/pyavrophonetic/resources/avrodict.json)
- The riti engine ships a table of 5,314 typed forms with corrections (own count) — [riti autocorrect.json](https://raw.githubusercontent.com/OpenBangla/riti/master/data/autocorrect.json)

### Inferences
- Swaps that change the digits, so each needs its own index entry:

| Sound | Spellings | Digits | Basis |
|---|---|---|---|
| ভ | bh, v, b | 24, 8, 2 | BanglaTLit, Avro |
| ফ | ph, f | 74, 3 | Avro |
| চ / ছ | c, ch, s | 2, 24, 7 | Avro for c and ch; s is an assumption |
| জ / য | j, z | 5, 9 | Avro has both letters; the free swap is an assumption |
| শ ষ স | sh, s | 74, 7 | Avro (S = sh); the free swap is an assumption |
| ই ঈ | i, ee, y | 4, 33, 9 | Avro for i and ee; y is an assumption |
| উ ঊ | u, oo | 8, 66 | Avro |
| অ | o, a, left out | 6, 2, none | BanglaTLit for left out; a is an assumption |
| খ | kh, k | 54, 5 | assumption |
| য় | y, e, left out | 9, 3, none | assumption |

- Swaps that stay on one key cost nothing: t/T, d/D, n/N, r/R, i/I, u/U, o/O, and n/m.
- Own calculation: 20,000 words with about a dozen swaps of this kind gave about 101,700 index entries, roughly five per word. For someone typing the plain spelling, the extra entries cut the first-place rate from 92.8% to 88.8%. Rank the plain spelling above the variants to win some of that back.

### Gaps
- No frequency for each swap was found. BanglaTLit or Dakshina could supply it, but neither data set was downloaded.

## A5. How large a word list is needed?

### Takeaway
About 20,000 word forms covers roughly 90 to 95% of everyday written talk. Encyclopaedia text needs far more. Plan for 20,000 to 30,000 words weighted to conversation, plus learning of new words.

### Cited Findings
- Bangla Wikipedia, 71.9 million tokens and 838,913 word forms: the top 100 words cover 23.9%, 1,000 cover 50.1%, 5,000 cover 71.3% and 10,000 cover 78.8% — [wikilangs/bn](https://huggingface.co/wikilangs/bn/blob/main/README.md)
- Bangla film subtitles, 2.43 million tokens: 1,000 words cover 69.2%, 5,000 cover 85.7%, 10,000 cover 90.9%, 20,000 cover 94.9% and 50,000 cover 98.5% — own calculation from [FrequencyWords bn_full.txt](https://raw.githubusercontent.com/hermitdave/FrequencyWords/master/content/2018/bn/bn_full.txt)
- Using a different list against the same subtitles: the top 10,000 words of wordfreq cover 86.0%, 20,000 cover 90.5% and 50,000 cover 94.8% — own calculation from [wordfreq large_bn](https://raw.githubusercontent.com/rspeer/wordfreq/master/wordfreq/data/large_bn.msgpack.gz)
- For scale, the Avro word list has about 159,400 different words (own count from [ibus-avro](https://raw.githubusercontent.com/sarim/ibus-avro/master/avrodict.js)), and the bn_BD list states 87,639 entries — [bn_BD.dic](https://raw.githubusercontent.com/LibreOffice/dictionaries/master/bn_BD/bn_BD.dic)

### Inferences
- The wordfreq check is the fairer of the two, since it tests one list on another text. It is not fully independent, because wordfreq also draws on OpenSubtitles.
- Between one word in ten and one in twenty will be missing, mostly names and inflected forms. Spell-it mode and a personal word list are needed from the first release.

### Gaps
- No count from real Bangla SMS was found. Subtitles are the nearest stand-in.

## B1. How did button phones show what left and right do?

### Takeaway
Nokia's Series 60 guide gives the clearest model: small arrows at both ends of a title, shown only when there is more that way, plus a counter such as item 3 of 12. KaiOS lets left and right switch tabs, but its component page names no arrow hint.

### Cited Findings
- Series 60 UI Style Guide 1.4 (Nokia, October 2001) — [archive copy](https://dn760008.eu.archive.org/0/items/manualsonline-id-96b24367-0348-49d3-8aee-040c28cbf7d6/96b24367-0348-49d3-8aee-040c28cbf7d6.pdf):
  - Up and down arrows sit between the two softkey labels, and only when a list does not fit the screen. The arrow with nothing more on its side is dimmed or removed. Lists have no scroll bar.
  - Tabs get an arrow at an end only when more tabs are hidden there. About six tabs is the suggested limit.
  - Title text that can be stepped through, such as calendar dates, has arrows at both ends.
  - Folders show their number out of the total, and left and right move straight to the next folder.
  - Each softkey has a text label directly above it. The left is usually the action and the right is usually Back.
- The later Symbian guide keeps arrows at both ends of steppable title text and again suggests six tabs at most — [Symbian developer library](https://docs.huihoo.com/symbian/nokia-symbian3-developers-library-v0.8/GUID-76FD2A71-E8A3-4C82-9704-3F7F6AD4DFD8.html)
- The Nokia 3660 manual teaches the same marks to owners: small arrows or tabs mean there are more views, folders or files — [Nokia 3660 manual, page 13](https://www.manualslib.com/manual/112039/Nokia-3660.html?page=13)
- KaiOS tabs sit under the header and switch with left and right. Sliders change value with left and right. The centre softkey may show an icon if everyone knows it, such as play — [KaiOS UI components](https://developer.kaiostech.com/docs/design-guide/ui-component)
- KaiOS designers let left and right switch tabs from anywhere on the page because moving up to the tab row first was slow. The cost is that the page content can no longer use left and right — [Design at Kai](https://medium.com/design-at-kai/basic-navigation-for-smart-feature-phones-e0dff7c75fbe)
- They also pause at the end of a list during a long press, so people do not think they are stuck in a loop — [same article](https://medium.com/design-at-kai/basic-navigation-for-smart-feature-phones-e0dff7c75fbe)

### Inferences
- A small set that could serve every screen:
  1. **Title row:** `‹ 3/12 ›`. Drop the left arrow on the first item and the right arrow on the last.
  2. **Softkey bar:** two words and a centre word (Options, Open, Back), always shown.
  3. **First visits only:** one short line above the softkey bar with the key drawn and a verb, such as "▶ Next message".
- Give left and right one meaning per screen. In a message they step between messages; in a list they change tabs; in a slider they change the value.
- While typing, left and right are also wanted for choosing words. Show the word row with its own arrows so the change of meaning is visible.

### Gaps
- The Nokia Series 40 guide for non-touch phones was not found, only its existence. The findings above are for Series 60, a richer line than the target phones.
- No source was found for Sony Ericsson or JioPhone, or for a navi-key icon in the softkey bar.

## B2. What is the evidence on new, older or low-literacy users, and on hints that fade?

### Takeaway
Many first-time users cannot read scroll bars, deep menus or unlabelled softkeys without being shown. Nothing found proves that hints should fade after use. The evidence supports short hints at the right moment and a permanent small mark that stays.

### Cited Findings
- In fieldwork with 90 people in India, Kenya, the Philippines and South Africa, 56 could not at first work hierarchical menus. All 40 people who did not use phones failed — [Medhi et al., ACM TOCHI](https://www.microsoft.com/en-us/research/wp-content/uploads/2016/02/ToCHI2711_Medhi.pdf)
- In the same study 48 of 90 did not understand vertical scroll bars until shown, and up to 45 had trouble linking soft keys to their changing functions — [same paper](https://www.microsoft.com/en-us/research/wp-content/uploads/2016/02/ToCHI2711_Medhi.pdf)
- In its test with 58 low-literacy people in Bangalore, 0 of 20 finished a task with a text menu, 13 of 18 with spoken dialogue and 20 of 20 with a graphical screen. The advice includes pictures, voice, local language, shallow menus, less scrolling and fewer changing soft keys — [same paper](https://www.microsoft.com/en-us/research/wp-content/uploads/2016/02/ToCHI2711_Medhi.pdf)
- People who could not read did better with one 40-item list spread over seven pages than with a four-level menu — [Microsoft Research summary](https://microsoft.com/en-us/research/?p=164808)
- In a shortcut-learning test with 42 adults, shortcut use was 28.9% with normal menus, 66.6% when the shortcut was spoken aloud and 72.8% when the menu item was switched off so the key had to be used. On-screen visual cues did no better than normal menus in a five-person pilot — [Grossman et al., CHI 2007](https://www.dgp.toronto.edu/~ravin/papers/chi2007_learninghotkeys.pdf)
- Nielsen Norman Group advises one hint at a time, shown when it is needed and kept short, since people dismiss hints fast and forget them in about 20 seconds. Its support is mostly expert observation — [NN/g](https://www.nngroup.com/articles/mobile-instructional-overlay/)
- A ten-student prototype removed each shortcut hint once the shortcut had been used. Students said the removal did not help them remember, and some were annoyed by hints for things they seldom used. The authors call the result preliminary — [Raursø et al., 2020](https://vbn.aau.dk/ws/files/438685057/HCII2020_cameraready.pdf)

### Inferences
- Keep the arrows and counter for good, since they are small and carry live information. Retire only the worded hint.
- A reasonable rule to test: show the worded hint on the first three visits to a screen, stop once the person has pressed that key twice, and bring it back after a long pause or from a help key. These numbers are guesses, not findings.
- A spoken hint ("right key, next message") has better support than a purely visual one, and it helps people who cannot read. Make it optional.
- A press that does nothing should say why, for example "Last message", because Series 60 lists gave almost no feedback at the end.

### Gaps
- Work by Jones, Huenerfauth and Chipchase was not opened.
- No study of older adults with direction-key hints was read. Search results pointed to some on older adults and phone menus.
- The Grossman and Raursø studies used desktop computers and mostly young adults, so they carry over only in part.
