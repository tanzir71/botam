# Getting it seen

The aim is a few of the right people: someone at a phone maker or design house, someone with a chip kit, someone who has opened one of these phones. Not a large number of visitors.

**Codex prepares, the owner posts.** Codex never posts, comments, votes or writes to anyone.

## Order

| When | What can be shown | Where |
|---|---|---|
| Day 1, website live | Pictures, the Hardware page, one question | The owner's own accounts: LinkedIn, X, Facebook, and Bangladeshi electronics and developer groups he already belongs to |
| Day 3, Home and colours in the browser | A link people can press | Show HN, r/dumbphones, r/embedded, and the first letters to makers |
| Day 5, Bangla by sound in the browser | A short film of typing | Bangla language and open source groups |
| Day 10, a hobby board, only once it has run on one | A film of a real board, parts and a flash file | Hackaday tip line and a hackaday.io page, r/esp32 |
| Day 11, the Nokia | Two minutes on a real phone, with "demo, no calls" in the picture | Everywhere again. This is the strongest one |

One place a day. Stay and answer for two hours after each post. An unanswered question costs more than a missed post.

## Rules of the places

Read on 18 December 2026. Read them again on the day.

| Place | Rule that matters |
|---|---|
| [Show HN](https://news.ycombinator.com/showhn.html) | It must be something people can try, not a landing page. Do not ask friends to vote. **So wait for Day 3** |
| r/opensource | Does not take projects made with AI, and wants a year of upkeep. **Do not post there** |
| r/dumbphones, r/embedded, r/esp32 | Not checked in detail. Read the sidebar, and ask a moderator if a project post is welcome |
| [Hackaday](https://hackaday.com/submit-a-tip/) | Wants a build with details, not a product. Put the details on hackaday.io first |
| Facebook groups | Ask the admin first |

Say plainly that the planning and the code were made with AI tools, if anyone asks or if the place wants to know. Never hide it.

## Repository front page

- **Description:** Open source system for button phones. Calls, scam warnings, guided mobile money, quiet modes, Bangla typed by sound. For any maker's hardware.
- **Topics:** `feature-phone`, `button-phone`, `dumbphone`, `embedded`, `firmware`, `c`, `open-source-hardware`, `bangla`, `bangladesh`, `ussd`, `unisoc`, `accessibility`
- **Social picture:** `design/site/link-previews/overview.png`. GitHub takes it only by hand, under Settings. This is a job for the owner.

## Posts

These Day 1 drafts are for the owner. Nothing has been posted. The live site shows designs, a hardware estimate and the tested port template. Day 2 adds an unlinked development preview of Home and Menu. Keep it out of the posts until the public simulator opens. Untested on hardware.

**LinkedIn, Day 1.** Picture: `makers.png`

> The menus on a new button phone look much like they did twenty years ago. I have been designing better ones, in the open.
>
> The Botam screens show how a phone could go quiet for prayer, tell you why a text looks suspicious, and let you type Bangla by sound on twelve keys.
>
> No phone has run it yet. You can check your hardware against the design in four questions. The port template and tests are public under Apache 2.0. A maker can keep its modem software private.
>
> If you work with button phones: which chip is in yours, and what would stop you from replacing its menus?
>
> https://tanzir71.github.io/botam/hardware/

**X, Day 1.** Picture: `scam.png`

> I’m designing an open source system for button phones. One screen shows why a text looks like a scam before you call back.
>
> The designs and port tests are public. Untested on hardware.
>
> What chip is in your button phone? https://tanzir71.github.io/botam/

**Facebook, Bangla, Day 1.** Picture: `bangla.png`. A draft for the owner to put in his own words.

> বাটন ফোনের জন্য একটা ওপেন সোর্স সিস্টেম বানাচ্ছি। নাম বোতাম।
>
> নকশায় দেখিয়েছি কীভাবে বারোটা বোতামেই উচ্চারণ দিয়ে বাংলা লেখা যেতে পারে। সন্দেহজনক মেসেজ এলে কেন সাবধান হওয়া দরকার, সেটাও পর্দায় দেখা যাবে।
>
> এখনো কোনো ফোনে চলেনি। ডিজাইন আর কোডের কাঠামো সবার জন্য খোলা।
>
> আপনার বাটন ফোনের মডেল কী? ব্যাটারির নিচের লেবেলে কী লেখা? IMEI ঢেকে ছবি দিলে অনেক কাজে লাগবে।
>
> https://tanzir71.github.io/botam/hardware/

## Later milestones — hold until verified

**Show HN, Day 3 at the earliest.** Wait until Try it is public. Link directly to the simulator, explain the pretend network and list only interactions that a visitor can reproduce. Ask for experience with Unisoc or ASR kits. The port contract has 44 functions and the template tests catch 13 kinds of broken port.

**Hackaday tip, Day 10 at the earliest.** Wait for a board test. Include the board and screen model, parts, wiring, flash file, tested interactions and limitations.

### A letter to a maker

The owner sends it, one company at a time, to its public business address. Never to a private person.

> Subject: New menus for your 4G button phones, free to use
>
> Hello,
>
> I am designing open software for button phones. Botam is a set of designs for menus, messages, alarms and mobile money. You can see the screens here: https://tanzir71.github.io/botam/
>
> Your modem software, drivers and signing keys can stay private. The port template is available under Apache 2.0.
>
> It has not run on a shop phone yet, and that is why I am writing. May I ask you three things?
>
> 1. On your 4G models, can a program written in C replace the menus?
> 2. If someone on your team looks at the guide, what stops them first? https://tanzir71.github.io/botam/port/
> 3. Would you lend one development phone, so that calls can be proven on it?
>
> A short no is useful to me as well.
>
> Tanzir
> tanziro.com

## Makers to write to

Codex fills this on Day 3 (T064) from public pages, with the date. Companies only.

| Company | Country | Sells | Chip, if published | Public business contact | Sent |
|---|---|---|---|---|---|

## Questions people will ask

| Question | Short answer |
|---|---|
| Can I install it on my phone? | No. The site shows the designs and a hardware estimate. The phone core and simulator have yet to be built |
| Why not Android or KaiOS? | Most 4G button phones have 16 to 64 MB of memory. KaiOS asks for 512 MB on 4G, and Android needs more |
| Why would a maker use it? | Their own name and colours, nothing to pay, and menus for 4G models they have to build anyway |
| Does it do WhatsApp? | No, and it is not promised. There is no official way on these phones |
| Is the money part safe? | It is a design for the provider's USSD menu. The rules forbid storing, logging or reading a PIN aloud. It has not been tested on a real network |
| Who is behind it? | One designer, Tanzir. The work so far was done with AI tools, and the log says what was done each day |

## What to count

The repository shows stars, views and where visitors came from for the last 14 days: `gh api repos/tanzir71/botam/traffic/popular/referrers`. Write the numbers into `RESUME.md` once a week. The website itself counts nothing.

What matters is in `status.json`: phones described, people with a kit, a phone on loan. Raise a number only for a real, named issue or a letter the owner has read.

## Do not

- Say or hint that it runs on a phone, until it does.
- Use a maker's, network's or bank's name as if they had agreed.
- Post the same text in many groups, buy votes or stars, or ask friends to comment.
- Show anyone's number, face or message without asking.
