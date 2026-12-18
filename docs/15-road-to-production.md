# The road to production

What has to happen before someone can buy a phone with Botam on it, who can do it, and what proves it. The short public version is the Road page. Its state lives in `data/site/status.json`.

**The part that decides everything is not code.** Only a phone maker holds the modem software and the signing keys. So the first job is to be seen by makers. That is why the website comes first.

## Seven stops

| Stop | Done when | Who | Days in [PLAN.md](../PLAN.md) |
|---|---|---|---|
| 1 Design and port kit | Every screen at two sizes. The template and its tests build | Done on 18 December 2026 | |
| 2 Website | A stranger can say what Botam is and whether their hardware fits | Us | 1 |
| 3 In your browser | Anyone can press the keys, at any screen size, in their own colours | Us | 2 to 9 |
| 4 In your hand | It draws and reads keys on a real Nokia, and eight people have used it | Us, with one phone | 10, 11 |
| 5 First call | Calls, texts, a USSD menu and 100 of 100 alarms on a board | Us, with one board and a licence answer | 12 to 14 |
| 6 First maker | Someone outside ports it from the documents alone | A maker, a design house or one person with a kit | 17 |
| 7 On sale | Approval, identity numbers, networks, factory and updates are settled | The maker | Not ours to plan |

A maker can join at any stop. The earlier one joins, the more the order should follow their hardware.

## What would move it forward

1. **Ten phones described by their owners.** Model, chip, what the label says. This shows which chip to start with.
2. **Three people with a chip kit,** even one they may not talk about in public.
3. **One development phone on loan,** with a way to load software, so calls can be proven on a real phone.

## What can stop it

| Risk | What we would see | Then |
|---|---|---|
| No maker is interested | Nobody with a kit writes within a few months of the browser version | Botam stays a design and a simulator. Say so on the site |
| A phone cannot answer an open USSD menu | The board test in T043 fails | Money becomes a form and a dialled code |
| Quectel's licence says no | The answer to T040 | Private port, or a separate processor with a module |
| Phones refuse unsigned software | The Nokia will not start it | People test on a board |
| The modem software leaves less than 4 MB | A maker measures it | Cut in the order given in T029 |

## What only a maker can do

Read on 18 December 2026. This is a list to start a conversation with a test lab, not legal advice.

| Where | What is asked | Source |
|---|---|---|
| Everywhere | The brand owner registers with the GSMA and gets a Type Allocation Code for each model. Every IMEI starts with it. One code covers a million phones | [GSMA](https://www.gsma.com/services/device/tac-allocation), [rules](https://imeidb.gsma.com/imei/resources/documents/GSMA%20TAC%20Allocation%20and%20IMEI%20Training%20Module%20No.1_Governing%20Rules%202.0.pdf) |
| Everywhere | A fee for each code. A 2019 guide says US$ 400. Ask for today's price | [GSMA, 2019](https://imeidb.gsma.com/imei/resources/documents/GSMA%20TAC%20Allocation%20Training%20Module%20No.3%20_TAC%20Payment%202.0.pdf) |
| Every network | Voice over 4G has to work with that operator. The GSMA runs interoperability testing | [GSMA](https://www.gsma.com/services/interoperability-testing) |
| Bangladesh | BTRC rules for making or importing phones, with the IMEI numbers reported before sale. BTRC plans to start its phone register again in early 2027, and it still needs government approval | [Prothom Alo](https://en.prothomalo.com/bangladesh/3omueuisfc), [Daily Star](https://www.thedailystar.net/business/news/btrc-plans-relaunch-neir-jan-1-4291246), [Dhaka Tribune](https://www.dhakatribune.com/bangladesh/426735/illegal-mobile-phones-face-network-ban-in-early) |
| India | BIS registration for each model, a WPC approval for the radio by self-declaration, the IMEI on the government's portal, and disaster alerts on button phones too | [DoT](https://eservices.dot.gov.in/equipment-type-approval-eta), [IndiaFilings](https://www.indiafilings.com/bis-certification/mobile-phones) |
| Pakistan | PTA type approval, with one sample and the GSMA certificate | [PTA](https://www.pta.gov.pk/index.php/en/type-approval-general-info) |

Also theirs: SAR, battery and charger safety, emergency call tests in a lab, codec patents, factory calibration, signing, updates, repair.

**Not looked up yet:** Nepal, Sri Lanka, Myanmar, Vietnam, Thailand, Indonesia, the Philippines, East Africa.

## Why a maker might care now

Bangladesh's regulator has proposed to approve no new 2G models after December 2026, to end their manufacture after 31 March 2027 and their sale after 30 June 2027 ([Dhaka Tribune](https://www.dhakatribune.com/feature/tech/423989/the-future-of-60m-button-phones-in-bangladesh), [bdnews24](https://bdnews24.com/business/hs5cvldp2i)). From January to August 2026, 12.07 million of the 18.22 million phones made there were 2G button phones ([Financial Express](https://thefinancialexpress.com.bd/trade/btrc-prepares-2g-sunset-plan-by-2029)). If the plan holds, those makers need 4G button phones, and software for them. **It is a proposal.** Say "has proposed" every time.

## Keep it true

- A stop is done only when `PROGRESS.md` shows the proof.
- Nobody's interest is announced without their written yes.
- If nothing happens for a month, the site says when it was last worked on. It does not pretend.
