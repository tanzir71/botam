# Languages

## Order

The design covers the languages of the places where Nokia sells button phones. HMD's own page for the [Nokia 110 4G](https://www.hmd.com/en_eg/nokia-110-4g-2021) lists read aloud in 13: English, Mandarin, French, German, Russian, Spanish, Italian, Portuguese, Hindi, Indonesian, Bengali, Vietnamese and Arabic. We added Urdu, Thai and Swahili.

| Step | Languages | State |
|---|---|---|
| M1 | English, Bangla | All strings. Bangla needs a native read through |
| M1, drafts | Hindi, Urdu, Arabic, French, Spanish, Portuguese, German, Italian, Russian, Indonesian, Vietnamese, Thai, Chinese, Swahili | Home, Menu and softkeys in [data/strings/draft/](../data/strings/draft/). Drawn in Figma at both sizes |
| Next | Tamil, Telugu, Marathi, Gujarati, Kannada, Malayalam, Punjabi, Odia | Anek covers all of these scripts. Strings to write |
| Later | Nepali, Sinhala, Burmese, Khmer, Filipino | Strings, and line breaking for Burmese and Khmer |

A language counts as supported when a native speaker has read the strings through, typing works, and read aloud covers menus, digits and money. **Until then it stays in `draft/`, and a product file cannot use it.**

| Script | Font | Note |
|---|---|---|
| Latin, Bangla, and the Indian scripts above | Anek | One family, one subset each |
| Arabic, Urdu | Noto Sans Arabic | Right to left. See [04-design.md](04-design.md) |
| Russian | Noto Sans | |
| Thai | Noto Sans Thai | Needs line breaking from a word list |
| Chinese | Noto Sans SC | Thousands of letters, so an optional pack for phones with the storage |

## Text

- Shape with HarfBuzz. Never draw one code point at a time.
- Run order: split by script, direction and font, shape each run, then place.
- Use a small subset of the bidi rules: one base direction per line, with numbers and Latin kept left to right. Write down what is left out.
- Break lines at spaces. Thai, Burmese and Khmer need a word list later. Until then, break between clusters.
- Normalise input to NFC. Search ignores case and zero width joiners.
- Keep digits Latin by default, because the keys show Latin digits. Local digits are a setting. Every parser accepts Bangla digits.

## Typing

Day 6 simulator scope: Arabic and Urdu labels use right-to-left shaping,
with ASCII runs kept in order. The sample labels have one base direction.
Embedding controls, arbitrary mixed-script input and dictionary-based Thai
breaks remain untested. English is the fallback beyond the draft screens.

| Language | Map | State |
|---|---|---|
| English and other Latin | [latin.json](../data/keymaps/latin.json) | Accents come from the word list: c, o, t, e offers côté |
| **Bangla, by sound** | [bn.json](../data/keymaps/bn.json) | Our own rules, with tests |
| Hindi, Urdu and the Indian languages | The same method, one rule file each | To write |
| Arabic, Russian, Thai | Letters as printed on the phone's keys | [TT9](https://github.com/sspanak/tt9) has maps, Apache-2.0 |
| Chinese | Pinyin on the a to z keys | Later, with its font pack |

### Bangla by sound

People think "a m i" and get আমি. One press for each sound, on the letters already printed on the keys.

1. **One press.** 2, 6, 4 could be a-m-i. The word list turns it into আমি, then বই and আনি. Left and right choose, and 0 takes the word and adds a space.
2. **Spell it**, for names and new words. Press a key until its letter shows. Right then changes the last sound: dh gives ধ, right gives ঢ.
3. **Learned words.** A word spelled once is offered next time. The list stays on the phone and can be cleared.

`#` switches between Bangla and Latin in one press. The last choice is remembered for each contact, because people write Latin to some and Bangla to others.

`tools/reference/bn_phonetic.py` is the specification, with cases in `tests/fixtures/phonetic.json`. Smart dial uses the same rules, so 7-6-4-4 (r-o-h-i) finds রহিমা.

**What was measured, and what was not.** By computer, on the 20,000 commonest words from film subtitles, with perfect spelling: the right word came first about 90 to 94% of the time and in the first three about 99% of the time. It took about 6 presses a word, against 11.5 for Latin multi-tap. This is the best case. **No person has tried it.** Those words cover about 95% of subtitle text, so about one word in twenty will be missing.

### Word lists and licences

| Source | Licence | Use |
|---|---|---|
| Our rules in `bn.json` | Apache-2.0 | In the program |
| [FrequencyWords](https://github.com/hermitdave/FrequencyWords), from film subtitles | CC BY-SA 4.0 | A separate pack with its credit. Clean out names and rude words first |
| [avro.py](https://github.com/hitblast/avro.py) | MIT or Apache-2.0 | Safe to compare with |
| pyAvroPhonetic, Hunspell bn_BD | GPL | Keep out |

## Read aloud

Two ways, one interface. If `BT_CAP_TTS` is on, the core sends a sentence. If not, it joins recorded clips: menu words, digits, numbers to 100, hundred, thousand, lakh, crore, currency, days and times.

Clips are mono at 16 kHz. Start with ADPCM, because it needs almost no code. Budget 2 MB per language. One voice per language, recorded by a person who agreed to an open licence in writing.

With clips only, names and message text cannot be read. The phone then reads the number and the time and says the rest is on screen.
