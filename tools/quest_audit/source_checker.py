#!/usr/bin/env python3
"""Source-story & primary historical source resolver for KCD2 quests.

Maps every quest/story in `npcs.sqlite` to:
  1. Its full authored source story in `../moonshine-voice-characters/data/kcd2/quest-design/`
     (`stories.md` or `generated-stories.md`), including `Drawn from:` and `Feasibility:` notes
     plus documented intentional editorial adaptations (such as skipping the wafer-eating mice
     stage in the *Holy Jest* / *A Beggar's Heart* questline for pacing).
  2. Verified primary historical sources:
     - Exact 14th/15th-century Bohemian archival records in `sources/happenings.sqlite`
       (consistory court acts, archidiaconal visitation protocols, town court books, castle
       accounts, execution confessions, Old Czech satires, Štítný treatises, and herbals) with
       verbatim Latin/Old Czech/German excerpts, English translations, scholarly citations, and
       direct `rbmonline.cz` / `vokabular.ujc.cas.cz` page + manuscript scan URLs.
     - Curated patristic, scholastic, canon-law, legal, chronicle, and literary primary sources
       directly invoked by or anchoring the quest (e.g. Aquinas *Summa Theologiae*, Augustine
       *De bono coniugali*, Peter Lombard *Sententiae*, Gratian *Decretum*, Jacobus de Voragine
       *Legenda Aurea* / Old Czech *Pasionál*, Wenceslas II *Ius regale montanorum*, Froissart
       *Chronicles*, Johannes von Tepl *Der Ackermann aus Böhmen*, Chaucer *Pardoner's Tale*).
  3. Ready-to-embed HTML citation blocks matching `kcd2-landing/site/assets/quests.css`.
"""

from __future__ import annotations

import dataclasses
import html
import re
import sqlite3
from pathlib import Path
from typing import Any

HERE = Path(__file__).resolve().parent
REPO_ROOT = HERE.parents[1]
VOICE_CHARS_ROOT = REPO_ROOT.parent / "moonshine-voice-characters"
QUEST_DESIGN_DIR = VOICE_CHARS_ROOT / "data" / "kcd2" / "quest-design"
DEFAULT_HAPPENINGS_DB = VOICE_CHARS_ROOT / "data" / "kcd2" / "sources" / "happenings.sqlite"
LANDING_QUESTS_DIR = REPO_ROOT.parent / "kcd2-landing" / "site" / "quests"

# Mirrors `moonshine-voice-characters/scripts/kcd2_stories.py` (`JOURNAL_IDS`) without requiring
# heavy bio-generation imports.
JOURNAL_IDS: dict[str, str] = {
    "Look Before You Leap": "feuding-miners",
    "The Beggar's Secret": "embarassing-relation",
    "Forget Me Not": "widow-s-view",
    "Midnight Milk": "feed-the-fairies",
    "Words at the Well": "suspicious-cow",
    "Dead Men's Silver": "vampire-masquerade",
    "A Sour Stomach": "sympathetic-magic",
    "Fools and their Money": "philosopher-s-stone",
    "Liquid Silver": "spirit-voices",
    "The Cursed Coat": "angry-birds",
    "Bad Company": "prodigal-son",
    "A Blind Eye": "who-guards-the-guardsmen",
    "Holy Jest": "merry-salvation",
    "A Beggar's Heart": "what-does-the-mouse-eat",
    "Water From a Stone": "where-does-the-water-come-from",
    "Fit for a Lord": "i-feel-quite-hungry",
    "By the Horns": "bal-des-ardents",
    "Sweepings and Strays": "cat-distribution-system",
    "Dirty Linen": "bath-house-wastrel",
    "Silver Linings": "thieving-from-thieves",
    "Bargain at Easter": "bred-in-horschan",
    "Bitter Bread": "four-copper-groschen",
    "Worn Groschen": "hallers-and-groschen",
    "Word of the Law": "on-this-i-swear",
    "Till Death Do Us Part": "two-margarethas",
    "Charity Begins at Home": "kept-out-of-charity",
    "God's Provision": "found-behind-the-altar",
    "The Promised Kettle": "the-kettle-promised",
    "Cold Comfort": "behind-the-door",
    "Hard Nut to Crack": "walnuts-on-the-road",
    "A Heavy Cup": "pawned-to-a-burgher",
    "Reap What You Sow": "two-strips-of-barley",
    "Let Sleeping Dogs Lie": "troyan",
    "Words Must Not Fail": "a-prayer-of-her-own",
    "The Tally Slate": "the-ore-tally",
    "In the Stocks": "the-bell-ringer-s-name",
    "Singing for Supper": "no-more-fables",
    "Served in Person": "not-at-home",
    "Bread and Penance": "look-in-on-them",
    "A Pattern of Spite": "four-groschen-a-week",
    "A Gentleman's Word": "a-knave-by-birth",
    "A Watchful Eye": "the-widow-s-bees",
}

# Maps `story_id` -> live quest landing page filename under `kcd2-landing/site/quests/`
LIVE_LANDING_PAGE_BY_STORY: dict[str, str] = {
    "a-bump-in-the-night": "a-bump-in-the-night.html",
    "cat-distribution-system": "plump-as-a-friar.html",
    "the-bell-ringer-s-name": "in-the-stocks.html",
    "a-prayer-of-her-own": "words-must-not-fail.html",
    "merry-salvation": "holy-jest.html",
    "what-does-the-mouse-eat": "holy-jest.html",
    "widow-s-view": "forget-me-not.html",
}

# Documented intentional editorial adaptations where stages or details in `stories.md` /
# `generated-stories.md` were deliberately compressed, split across scenes, or adapted for KCD2's
# world limits while preserving the spirit of the story.
INTENTIONAL_STORY_ADAPTATIONS: dict[str, list[str]] = {
    "merry-salvation": [
        "Split across two scenes ('Holy Jest' -> 'Letter of the Law') leading into 'A Beggar's Heart' and 'Blind Pride' as a four-part Kuttenberg–Sedletz–Bylany arc.",
        "Brother Thomas at the Sedletz gate answers Benesh's inquiry in place of the Abbot indoors so the encounter occurs in accessible exterior Abbey grounds, delivering the exact Thomas Aquinas ruling on boorishness (ST II-II q. 168 a. 4).",
        "In 'Letter of the Law', Father Dominic's red-leather Quaestiunculae is recovered from Heinz Torwart near Havel's Tavern (lent on a wager) to give the player persuasion/intimidation/payment/stealth agency.",
    ],
    "what-does-the-mouse-eat": [
        "Intentional stage skip for pacing: the sacristy mice eating the consecrated host (Aquinas ST III q. 80 a. 3) and the wasp-in-the-chalice beat from `stories.md` were deliberately omitted because the four-part 'Holy Jest' arc was already substantial; jumping directly from 'Letter of the Law' into Father Dominic's concern for Benesh's lonely heart and Bald Ellen in Bylany preserves the spirit and emotional core of the story.",
        "In 'Blind Pride', the `beat` quest kind is intentionally overridden with a three-round theological disputation on the goodness of marriage (armed with chapter-and-verse notes from Brother Thomas at Sedletz) rather than a literal fistfight, culminating in Benesh and Ellen's reconciliation rather than debating St. Anne's three husbands (which is carried by 'Water From a Stone').",
    ],
    "widow-s-view": [
        "The whittled wooden keepsake in the wild meadow grass is a carved wooden songbird (Humphrey teased Joan she sang as sweet as a nightingale) rather than a wooden heart, using an authentic in-game physical prop while keeping the exact emotional beat.",
    ],
    "a-bump-in-the-night": [
        "Split into two standalone-playable scenes ('A Bump in the Night' for Alice's upstairs window/ladder clues and 'Digging in the Dark' for the midnight cellar stakeout and silver-smuggling miner Andrew the Hophead), without requiring a base-game prerequisite quest.",
    ],
    "cat-distribution-system": [
        "Titled 'Plump as a Friar' in-game; preserves the full neighbourhood inquiry (including Sibyl Bauer's 'devil's playthings' superstition and two neighbours feeding scraps) and the live step-by-step cat audio/movement trail to Maggie's litter of newborn kittens.",
    ],
    "the-bell-ringer-s-name": [
        "Expanded from a single retrieval sketch into a four-part parish noir ('In the Stocks' -> 'Back on the Altar' -> 'A Witness Before the Bailiff' -> 'Under the Light of the Moon'), adding Elsbeth the gravedigger's housegirl, a gate-watch shift clue in Paul Schmidt's chest, Benesh's fear of retaliation, and a moonlight yard ambush with a spare-or-kill choice.",
    ],
    "a-prayer-of-her-own": [
        "Expanded into a two-part arc ('Words Must Not Fail' -> 'Proof Against Her'): Part I lets Henry shape three passages of Christine's prayer for her brother lost at Nicopolis; when written faithfully, Father Ernest confiscates it as 'blasphemy', unlocking Part II's dusk tailing to catch Ernest in housekeeper Matilda's bed.",
    ],
}


@dataclasses.dataclass
class HistoricalCitation:
    citation_id: str
    relation: str                # "direct_archival_record" | "period_archival_parallel" | "primary_historical_work"
    short_title: str
    bibliographic_citation: str
    date_and_place: str
    summary: str
    original_excerpt: str = ""
    english_translation: str = ""
    url: str = ""
    scan_url: str = ""


@dataclasses.dataclass
class StorySourceDossier:
    story_id: str
    story_title: str
    source_file: str             # "stories.md" | "generated-stories.md" | ""
    source_story_text: str
    companion_story_text: str    # e.g. paired half of Holy Jest / A Beggar's Heart
    requirements: list[str]
    drawn_from: str
    feasibility_note: str
    intentional_adaptations: list[str]
    landing_page_file: str       # e.g. "holy-jest.html" if live, else ""
    citations: list[HistoricalCitation]


# Curated primary-source citations & archival parallels (`hap_ids` resolved live from `happenings.sqlite`,
# plus canonical medieval primary texts/events with scholarly links).
CURATED_STORY_SOURCES: dict[str, dict[str, Any]] = {
    # --- 6 Enabled Questlines ---------------------------------------------------------------
    "a-bump-in-the-night": {
        "hap_parallels": [
            (
                7341,
                "Late-14th-century Old Czech sermon tale (*Příběhy římské*) on household servants slipping out behind their master's back to go dancing — the mundane explanation behind Alice's bolted door and ladder scrapes.",
            ),
            (
                8616,
                "Tomáš Štítný's Czech household treatise (*Knížky o hospodářovi, o hospodyni a o čeledi*, 1370s–90s) warning masters about household members dressing up to slip off to dances and night festivities.",
            ),
        ],
        "works": [
            HistoricalCitation(
                citation_id="ius-regale-montanorum-urbura",
                relation="primary_historical_work",
                short_title="Wenceslas II, Ius regale montanorum (Constitutiones iuris metallici, c. 1300)",
                bibliographic_citation="King Wenceslas II & Gozzo of Orvieto, Ius regale montanorum (Kutná Hora mining code, c. 1300), Books II & IV; ed. Jaromíruška / J. Bílek, Kutnohorské dolování 9 (Czech Museum of Silver).",
                date_and_place="c. 1300–1403 · Kutná Hora (Kuttenberg)",
                summary="Established the Bohemian crown's silver monopoly (urbura) administered from the Italian Court (Vlašský dvůr) and severe penalties for miners smuggling unassayed silver ore through the labyrinth of medieval shafts and burgher cellars beneath Kutná Hora.",
                url="https://www.cms-kh.cz/sites/default/files/books/bilek-kutnohorske_dolovani_9Hst.pdf",
            ),
        ],
    },
    "cat-distribution-system": {
        "hap_parallels": [
            (
                7123,
                "Mid-14th-century Old Czech *Desatero kázanie božie* (Hradec Manuscript) condemning townsfolk who see witchcraft, charms, and devilry in everyday neighbourhood life — echoing Sibyl Bauer's suspicion on Wine Street.",
            ),
            (
                8406,
                "Late-14th-century Old Czech household manual (*Řeč Bernarda doktora o řádném hospodářství*) on plain kitchen fare and scraps in burgher yards.",
            ),
        ],
        "works": [
            HistoricalCitation(
                citation_id="bartholomaeus-de-murilego",
                relation="primary_historical_work",
                short_title="Bartholomaeus Anglicus, De proprietatibus rerum, Book XVIII, c. 76 (De murilego / musione)",
                bibliographic_citation="Bartholomaeus Anglicus, De proprietatibus rerum (c. 1240; widely copied in 14th-century Prague university & monastic manuscripts), Lib. XVIII, cap. 76 ('De musione / murilego').",
                date_and_place="13th–14th c. · Circulated across Latin & Czech clerical libraries",
                summary="Standard medieval encyclopaedic portrait of the domestic tabby mouser (murilegus / cattus): playful in youth, a fierce hunter of mice in grain-stores and hen-yards, and fiercely protective of a hidden litter.",
                url="https://archive.org/details/medievalencastle00steeuoft",
            ),
            HistoricalCitation(
                citation_id="vox-in-rama-cats",
                relation="primary_historical_work",
                short_title="Pope Gregory IX, Papal Bull Vox in Rama (1233)",
                bibliographic_citation="Gregory IX, Vox in Rama (11–13 June 1233), in Epistolae saeculi XIII e regestis pontificum Romanorum, ed. C. Rodenberg, MGH (1883), no. 537.",
                date_and_place="1233 · Mainz & Central Europe",
                summary="Monumental papal letter associating cats with diabolical night gatherings — the theological root of medieval European suspicion (voiced by Sibyl Bauer) that cats were 'the devil's playthings'.",
                url="https://en.wikipedia.org/wiki/Vox_in_Rama",
            ),
        ],
    },
    "the-bell-ringer-s-name": {
        "hap_parallels": [],  # #233 and #346 are already resolved automatically from `Drawn from:`!
        "works": [],
    },
    "a-prayer-of-her-own": {
        "hap_parallels": [
            (
                817,
                "Archdeacon Pavel of Janovice's visitation protocol (1379–82): a parish bell-ringer testifies that his priest never lets his concubine sleep in the parsonage bed, slipping out instead to visit her in town — the exact real-world pattern behind Part II (*Proof Against Her*).",
            ),
        ],
        "works": [
            HistoricalCitation(
                citation_id="nicopolis-1396-froissart-schiltberger",
                relation="primary_historical_work",
                short_title="Battle of Nicopolis (25 September 1396) — Froissart & Johann Schiltberger",
                bibliographic_citation="Jean Froissart, Chronicles, Book IV (c. 1400); Johann Schiltberger, Reisebuch / Bondage and Travels (eyewitness crusader captured at Nicopolis in 1396 under King Sigismund), Hakluyt Society (1879).",
                date_and_place="25 September 1396 · Nicopolis on the Danube",
                summary="King Sigismund's crusading army — including Bohemian and Hungarian contingents — was routed by Sultan Bayezid I at Nicopolis seven years before KCD2's 1403 setting, leaving Bohemian families mourning brothers and sons whose fate was never recorded.",
                url="https://en.wikipedia.org/wiki/Battle_of_Nicopolis",
            ),
        ],
    },
    "merry-salvation": {
        "hap_parallels": [
            (
                1684,
                "Direct 1393 Kutná Hora consistory record: a Kutná Hora preacher was forced to swear under pain of a year's imprisonment neither to tell fables nor to laugh or weep during sermons — the historical spark for Benesh Bell's complaint against Father Dominic.",
            ),
        ],
        "works": [
            HistoricalCitation(
                citation_id="aquinas-summa-ii-ii-q168",
                relation="primary_historical_work",
                short_title="Thomas Aquinas, Summa Theologiae II-II, q. 168, a. 2–4 ('Whether there can be a virtue about games, and whether there is a sin in lack of mirth')",
                bibliographic_citation="Thomas Aquinas, Summa Theologiae, Secunda Secundae, Quaestio 168, Articuli 2–4 (c. 1271–72), citing Aristotle's Nicomachean Ethics IV.8 on eutrapelia vs. the boorish agrestis.",
                date_and_place="c. 1271–72 · Standard theological authority at Prague & Sedlec c. 1400",
                summary="Brother Thomas's exact reply to Benesh Bell: Aquinas rules that moderate mirth and playful speech restore the soul, whereas a man who never says anything playful and is burdensome to others' recreation is 'boorish and rude' (agrestis et durus) and sins by defect.",
                original_excerpt="Ad tertium dicendum quod in rebus humanis illud quod est contra rationem, est peccatum. Est autem contra rationem ut aliquis se aliis onerosum exhibeat, puta dum nihil delectabile exhibet, et etiam delectationes aliorum impedit... Et ideo tales sunt vitiosi, et dicuntur duri et agrestes, ut Philosophus dicit, in IV Ethic.",
                english_translation="Whatever is against reason in human affairs is sinful. Now it is against reason for a man to be burdensome to others, by offering no pleasure himself and hindering the enjoyment of others... Wherefore such men are vicious, and are called boorish and rude, as the Philosopher states (Ethics IV, 8).",
                url="https://www.newadvent.org/summa/3168.htm#article4",
            ),
        ],
    },
    "what-does-the-mouse-eat": {
        "hap_parallels": [
            (
                1684,
                "1393 Kutná Hora consistory act binding a local preacher neither to laugh nor tell fables in the pulpit — anchoring the parish quarrel that opens the four-part 'Holy Jest' storyline.",
            ),
            (
                8729,
                "Tomáš Štítný's Old Czech *Knížky o hře šachové a jiné* (c. 1376–1400) explaining the thirty-fold, sixty-fold, and hundred-fold spiritual fruit of marriage, widowhood, and virginity in Bohemian lay households — the exact hierarchy Klara twisted against marriage.",
            ),
        ],
        "works": [
            HistoricalCitation(
                citation_id="augustine-lombard-good-of-marriage",
                relation="primary_historical_work",
                short_title="Augustine, De bono coniugali & Peter Lombard, Sententiae IV, dist. 26",
                bibliographic_citation="Augustine of Hippo, De bono coniugali (401 CE), §§3–24 (proles, fides, sacramentum); Peter Lombard, Libri IV Sententiarum (c. 1155), Lib. IV, dist. 26, c. 1–2 ('officium ante peccatum, remedium post peccatum').",
                date_and_place="401 & c. 1155 · Core curriculum of Charles University & Cistercian studia",
                summary="The exact patristic and scholastic texts Brother Thomas writes down for Henry in 'Blind Pride' to refute Benesh's misreadings of 1 Corinthians 7 and Tertullian: marriage was instituted by God in Paradise as a duty before the Fall and blessed as a sacrament and remedy after it, while forbidding marriage is condemned in 1 Timothy 4:1–3.",
                url="https://www.newadvent.org/fathers/1309.htm",
            ),
            HistoricalCitation(
                citation_id="aquinas-summa-iii-q80-a3-mouse",
                relation="primary_historical_work",
                short_title="Thomas Aquinas, Summa Theologiae III, q. 80, a. 3 ad 3 ('Whether a mouse or brute animal eating the consecrated host receives the Body of Christ')",
                bibliographic_citation="Thomas Aquinas, Summa Theologiae, Tertia Pars, Quaestio 80, Articulus 3, ad 3 (c. 1273); cf. Peter Lombard, Sententiae IV, dist. 13 ('Quid sumit mus?').",
                date_and_place="c. 1273 · Famous medieval scholastic quaestio ('Quid sumit mus?')",
                summary="Inspired the authored `stories.md` stage (deliberately skipped in-game to keep the four-part questline concise while preserving its spirit) in which a mouse nibbles a church wafer and theologians debate how the sacramental species behaves outside human reception.",
                url="https://www.newadvent.org/summa/4080.htm#article3",
            ),
        ],
    },
    "widow-s-view": {
        "hap_parallels": [
            (
                8773,
                "Tomáš Štítný's Old Czech treatise (*Knížky o hře šachové a jiné*, c. 1376–1400) on the devotion and spiritual estate of faithful widows in late-14th-century Bohemia.",
            ),
            (
                1565,
                "1392 Sedlec & Kutná Hora consistory record establishing annual anniversary vigils and remembrance rites (*anniversarium*) for departed spouses and kin.",
            ),
        ],
        "works": [
            HistoricalCitation(
                citation_id="ackermann-aus-boehmen-1401",
                relation="primary_historical_work",
                short_title="Johannes von Tepl (Jan ze Žatce), Der Ackermann aus Böhmen (c. 1401)",
                bibliographic_citation="Johannes von Tepl, Der Ackermann aus Böhmen / Oráč z Čech (composed in Bohemia c. 1401 following his wife Margaretha's death in 1400).",
                date_and_place="c. 1401 · Žatec & Prague, Kingdom of Bohemia",
                summary="Bohemia's most celebrated work of personal spousal grief written almost to the year of KCD2's 1403 setting, testifying to the tender domestic remembrance of a late spouse in turn-of-the-century Bohemia.",
                url="https://en.wikipedia.org/wiki/Der_Ackermann_aus_B%C3%B6hmen",
            ),
        ],
    },
    # --- Remaining 19 Handwritten `stories.md` Stories --------------------------------------
    "angry-birds": {
        "hap_parallels": [(8406, "Old Czech household husbandry rules on scattering grain and managing yard fowl and game.")],
        "works": [
            HistoricalCitation(
                citation_id="gaston-phoebus-livre-de-chasse",
                relation="primary_historical_work",
                short_title="Gaston III Phoebus, Livre de chasse (1387–89) & Central European Beizbücher",
                bibliographic_citation="Gaston Phoebus, Livre de chasse (1387–89); cf. Emperor Frederick II, De arte venandi cum avibus (1240s), on foresters reading warning calls of jays, magpies, and crows around deer and boar.",
                date_and_place="1387–89 · Late-14th-century European hunting craft",
                summary="Medieval huntsmen relied on corvid and songbird alarm calls to locate hidden boar and deer — and knew that tame or grain-fed birds following a forester's familiar coat would give a stalker away.",
                url="https://en.wikipedia.org/wiki/Livre_de_chasse",
            ),
        ],
    },
    "bal-des-ardents": {
        "hap_parallels": [],
        "works": [
            HistoricalCitation(
                citation_id="froissart-bal-des-ardents-1393",
                relation="primary_historical_work",
                short_title="Jean Froissart, Chronicles Book IV & Michel Pintoin, Chronique du Religieux de Saint-Denis — The Bal des Ardents (28 January 1393)",
                bibliographic_citation="Jean Froissart, Chroniques, Livre IV (c. 1400), ch. on the Hôtel Saint-Pol charivari; Michel Pintoin, Chronique du Religieux de Saint-Denis, Tome II (1392–1401), Book XIII, ch. 27.",
                date_and_place="28 January 1393 · Hôtel Saint-Pol, Paris",
                summary="Direct historical source: King Charles VI of France and five noblemen danced disguised as 'wild men' (hommes sauvages) in linen suits coated with pitch and frayed flax/tow; despite orders banning torches, Duke Louis of Orléans brought a lighted torch too close, burning four nobles to death while one survived by leaping into a wine vat.",
                url="https://en.wikipedia.org/wiki/Bal_des_Ardents",
            ),
        ],
    },
    "bath-house-wastrel": {
        "hap_parallels": [
            (492, "1379–82 Prague archidiaconal visitation record of a heated bathhouse confrontation nearly coming to blows."),
        ],
        "works": [
            HistoricalCitation(
                citation_id="kutna-hora-miners-bathhouses",
                relation="primary_historical_work",
                short_title="Kutná Hora Wage-Miners (Havíři) & Bohemian Lazebníci (Bathhouse Guilds), c. 1400",
                bibliographic_citation="J. Bílek, Kutnohorské dolování 9 (Czech Museum of Silver); Sociální studia: 'Město a společnost: Kutná Hora v dlouhém 14. století' (Masaryk University).",
                date_and_place="Late 14th c. · Kutná Hora",
                summary="Wage miners (havíři) worked shift-by-shift without guild protection under German mine-shareholders (těžaři/kverci), while urban bathhouses (lázně) served simultaneously as respectable wash-houses, surgical/cupping parlours, and rowdy evening taverns.",
                url="https://journals.muni.cz/socialni_studia/article/download/5542/4640",
            ),
        ],
    },
    "cooked-books": {
        "hap_parallels": [
            (185, "1401 Rožmberk execution-book confession detailing organized Bohemian highway bands splitting silver loot and relying on receivers and tallies."),
            (1460, "Rožmberk execution record of a mixed band of townsmen, ploughmen, and literate clerks dividing stolen goods."),
        ],
        "works": [],
    },
    "embarassing-relation": {
        "hap_parallels": [
            (8404, "Old Czech *Řeč Bernarda doktora o řádném hospodářství* on burgher household status anxiety, prudence, and fear of public shame."),
            (6045, "Jihlava Oberhof ruling illustrating the acute sensitivity of rising burghers and councillors to public disgrace in the street."),
        ],
        "works": [],
    },
    "feed-the-fairies": {
        "hap_parallels": [
            (7123, "Old Czech *Desatero kázanie božie* (Hradec Manuscript, p. 56) rebuking laypeople who turn to folk charms and offerings when misfortune strikes."),
            (8257, "Old Czech *Herbář se zdravovědou* (c. 1410, fol. 276v) prescribing boiled wild mallow in water and butter when cows lose their milk."),
        ],
        "works": [
            HistoricalCitation(
                citation_id="prague-synodal-statutes-1349",
                relation="primary_historical_work",
                short_title="Synodal Statutes of Prague (Statuta synodalia Arnesti, 1349 & 1360s)",
                bibliographic_citation="Jaroslav Polc & Zdeňka Hledíková (eds.), Pražské synody a koncily předhusitské doby (Prague: Karolinum, 2002), statutes of Archbishop Arnošt of Pardubice condemning rural offerings, charms over livestock, and nocturnal folk rites.",
                date_and_place="1349–1390s · Archdiocese of Prague",
                summary="Ecclesiastical prohibitions from pre-Hussite Bohemia provide primary evidence that rural households continued leaving nocturnal offerings at stones, springs, and woods to protect dairy cattle.",
                url="https://en.wikipedia.org/wiki/Arno%C5%A1t_of_Pardubice",
            ),
        ],
    },
    "feuding-miners": {
        "hap_parallels": [
            (3718, "1401 Prague consistory injunction ordering rival groups of townsmen/scholars to pass each other in the streets without brawling."),
        ],
        "works": [
            HistoricalCitation(
                citation_id="kutna-hora-mining-corporations",
                relation="primary_historical_work",
                short_title="Kutná Hora Mining Corporations: German Těžaři/Kverci vs. Czech Havíři (Ius regale montanorum)",
                bibliographic_citation="Sociální studia, 'Město a společnost: Kutná Hora v dlouhém 14. století' (Masaryk University); Wenceslas II, Ius regale montanorum (c. 1300).",
                date_and_place="14th–early 15th c. · Kutná Hora",
                summary="Documents the historical linguistic and class fault line in 1400 Kutná Hora between German-speaking patrician mine-shareholders/foremen and Czech-speaking shift miners hired pit-by-pit.",
                url="https://journals.muni.cz/socialni_studia/article/download/5542/4640",
            ),
        ],
    },
    "i-feel-quite-hungry": {
        "hap_parallels": [
            (8405, "Old Czech *Řeč Bernarda doktora* on lavish lordly feasts and household provisioning."),
        ],
        "works": [
            HistoricalCitation(
                citation_id="dacziczky-kucharka-ondrej-z-dube",
                relation="primary_historical_work",
                short_title="Bohemian Forest/Hunting Prerogative (Ondřej z Dubé, Práva zemská česká, c. 1400) & Medieval Central European Feast Cookery",
                bibliographic_citation="Ondřej z Dubé, Práva zemská česká (c. 1400), ed. F. Čáda (1930, rbmonline book 541); cf. Daz buoch von guoter spise (c. 1350) & 15th-century Old Czech culinary receipts (Kuchařství).",
                date_and_place="c. 1350–1400 · Bohemia & Central Europe",
                summary="High game (red deer, wild boar) belonged to the lord's forest prerogative, making illicit procurement poaching, while noble banquets demanded fresh venison, hare, wild mushrooms, and spiced meat pies.",
                url="https://www.rbmonline.cz/portal/book/541",
            ),
        ],
    },
    "philosopher-s-stone": {
        "hap_parallels": [
            (3517, "1408 Prague corrector of the clergy record of Blasius of Brod confessing to alchemical/metallurgical coin fraud."),
        ],
        "works": [
            HistoricalCitation(
                citation_id="chaucer-canons-yeomans-tale-spondebat",
                relation="primary_historical_work",
                short_title="Pope John XXII, Extravagantes 'Spondent quas non exhibent' (1317) & Chaucer, The Canon's Yeoman's Tale (c. 1390s)",
                bibliographic_citation="Pope John XXII, Decretal Spondent quas non exhibent (1317, against alchemical gold-makers defrauding clerics and laymen); Geoffrey Chaucer, The Canterbury Tales: The Canon's Yeoman's Tale (c. 1390s, tricking a priest with concealed metal in a hollow rod/crucible).",
                date_and_place="1317 & c. 1390s · Papal canon law & Anglo-Bohemian court era",
                summary="Both canon law and late-14th-century satire describe destitute alchemists staging rigged transmutation demonstrations with pre-hidden gold/silver to gull clerics into parting with church or personal silver.",
                url="https://en.wikipedia.org/wiki/The_Canon%27s_Yeoman%27s_Tale",
            ),
        ],
    },
    "prodigal-son": {
        "hap_parallels": [
            (7175, "Old Czech *Podkoní a žák* (Hradec Manuscript, c. 1380–1400, p. 122) portraying destitute or dissolute Prague/Bohemian students drinking in taverns."),
            (7189, "Old Czech *Podkoní a žák* (p. 128) on student tavern life erupting into violence."),
        ],
        "works": [
            HistoricalCitation(
                citation_id="podkoni-a-zak-c1400",
                relation="primary_historical_work",
                short_title="Old Czech Verse Satire Podkoní a žák ('The Groom and the Student', c. 1400) & Luke 15:11–32",
                bibliographic_citation="Staročeské satiry Hradeckého rukopisu a Smilovy školy, ed. Josef Hrabák (Prague, 1962), pp. 113–129; Oxford Medieval Czech Literature overview.",
                date_and_place="c. 1380–1400 · Kingdom of Bohemia",
                summary="Contemporary Bohemian tavern satire about a wayward student squandering his youth in inns and bathhouses, paired with the medieval custom of penitential pilgrimage to wayside shrines after bloodshed.",
                url="https://czech.mml.ox.ac.uk/podkoni-zak",
            ),
        ],
    },
    "spirit-voices": {
        "hap_parallels": [
            (7123, "Old Czech *Desatero kázanie božie* (Hradec Manuscript, p. 56) on credulous belief in nocturnal signs and prophecies."),
        ],
        "works": [
            HistoricalCitation(
                citation_id="boccaccio-kaufringer-fake-angel-voice",
                relation="primary_historical_work",
                short_title="Heinrich Kaufringer, Gedichte (c. 1400) & Medieval Fabliau Tradition of Counterfeited Nocturnal Voices",
                bibliographic_citation="Heinrich Kaufringer, Gedichte, ed. Karl Euling (1888; composed c. 1400 in neighboring Bavaria/Swabia); cf. Giovanni Boccaccio, Decameron IV.2 & VIII.9.",
                date_and_place="c. 1350–1400 · Central European & Italian vernacular tales",
                summary="Late-14th-century comic tales repeatedly feature pranksters crouching outside a gullible neighbour's shutter or bedroom at night to intone 'heavenly' or 'spirit' revelations.",
                url="https://archive.org/details/bub_gb_M7ALAAAAIAAJ",
            ),
        ],
    },
    "suspicious-cow": {
        "hap_parallels": [
            (
                31,
                "1379 Prague archidiaconal visitation of Božkovice: a parishioner refuses to attend, confess, or take communion at his local parish church for years, claiming when pressed that he confesses elsewhere — the exact canonical detail in 'Words at the Well'.",
            ),
            (
                499,
                "1379 visitation record of an unwed village pregnancy driving a young woman into social stigma and displacement.",
            ),
        ],
        "works": [],
    },
    "sympathetic-magic": {
        "hap_parallels": [
            (
                7123,
                "Old Czech *Desatero kázanie božie* (Hradec Manuscript, p. 56): townspeople breaking the First Commandment by secretly seeking out wise-women and charm-makers on the edge of town to lift curses.",
            ),
        ],
        "works": [
            HistoricalCitation(
                citation_id="consistory-written-charms-amulet",
                relation="primary_historical_work",
                short_title="Prague Consistory Trials of Written Paper Charms (Breve / Amulets) & Synodal Bans, late 14th c.",
                bibliographic_citation="Ferdinand Tadra (ed.), Acta judiciaria consistorii Pragensis I–IV (1893–98); Polc & Hledíková, Pražské synody a koncily předhusitské doby (2002), banning written slips of nonsense Latin/names worn against sickness or curses.",
                date_and_place="1370s–1404 · Prague & Kutná Hora",
                summary="Pre-Hussite Bohemian church courts repeatedly prosecuted healers and tricksters who charged silver and demanded a client's garment in exchange for a folded paper charm (breve) of garbled words.",
                url="https://www.rbmonline.cz/portal/book/1409?lpage=56",
            ),
        ],
    },
    "thieving-from-thieves": {
        "hap_parallels": [
            (78, "1389 Rožmberk execution confession showing Bohemian thieves stashing stolen bolts and goods with receivers who sometimes double-crossed the gang."),
            (185, "1401 Rožmberk execution record of an organized gang splitting silver and fenced plunder."),
        ],
        "works": [],
    },
    "vampire-masquerade": {
        "hap_parallels": [
            (1127, "1379 Radotín visitation record of illicit grave-opening and theft of burial goods from a church tomb."),
        ],
        "works": [
            HistoricalCitation(
                citation_id="neplach-chronicle-bohemian-revenants",
                relation="primary_historical_work",
                short_title="Abbot Jan Neplach of Opatovice, Summula chronicae tam Romanae quam Bohemicae (c. 1360s) — Bohemian Revenant Accounts (1336 & 1344)",
                bibliographic_citation="Jan Neplach, Summula chronicae tam Romanae quam Bohemicae, in Fontes rerum Bohemicarum, Tom. III, ed. Josef Emler (Prague, 1882), entries for 1336 (Myslata of Blov near Kadaň) and 1344 (woman of Lewin).",
                date_and_place="1336–1360s · Kingdom of Bohemia",
                summary="Famous 14th-century Bohemian monastic chronicle recording panics over uncorrupted corpses (revenants/vampires) in Bohemia, here paired with the mundane medieval hazard of foul miasma ('damp') in sealed Kutná Hora vaults.",
                url="https://en.wikipedia.org/wiki/Jan_Neplach",
            ),
        ],
    },
    "where-does-the-water-come-from": {
        "hap_parallels": [
            (
                103,
                "1398 Rožmberk execution confession: Trs and two accomplices confess to digging up wooden water pipes from a pond conduit — direct 1398 Bohemian evidence for 'Water From a Stone'.",
            ),
            (
                1625,
                "1392 Kutná Hora consistory act: preacher Johannes Kosselhuch is examined for preaching apocryphal Nativity of Mary stories from the Protevangelium/Golden Legend tradition in Kutná Hora.",
            ),
        ],
        "works": [
            HistoricalCitation(
                citation_id="golden-legend-pasional-gelasian",
                relation="primary_historical_work",
                short_title="Jacobus de Voragine, Legenda Aurea (c. 1260), Old Czech Pasionál (c. 1357), & Gratian, Decretum D. 15 c. 3 (Gelasian Decree)",
                bibliographic_citation="Jacobus de Voragine, Legenda Aurea, cap. 131 ('De nativitate beatae Mariae virginis' — St. Anne's trinubium); Old Czech Pasionál commissioned under Charles IV (c. 1357); Gratian, Decretum, Prima Pars, Dist. 15, c. 3 ('Sancta Romana').",
                date_and_place="c. 1260–1400 · Charles IV's Prague court & Sedlec Abbey",
                summary="Captures a real, live debate among educated Bohemian clergy around 1400: a canon-law purist armed with Gratian's Gelasian list and Aquinas could reject St. Anne's three marriages as apocryphal, while his colleague could point out that Charles IV's own Czech Pasionál and half the side-altars in the diocese honoured it.",
                url="https://en.wikipedia.org/wiki/Golden_Legend",
            ),
            HistoricalCitation(
                citation_id="kutna-hora-wooden-water-conduits",
                relation="primary_historical_work",
                short_title="Kutná Hora Wooden Water Conduits (Roury) & the Stone Fountain System, 14th–15th c.",
                bibliographic_citation="J. Bílek, Kutnohorské dolování 9 (Czech Museum of Silver); historical accounts of Kutná Hora's bored timber water-pipes carrying spring water from the Bylany/Střekov hills into town cisterns (later monumentalized in Rejsek's 1495 Kamenná kašna).",
                date_and_place="14th–15th c. · Bylany & Kutná Hora",
                summary="Because intense silver mining drained Kutná Hora's local water table, the town depended on miles of bored wooden pipes (roury) laid across monastery and village lands west of the walls — vulnerable to leaks, disputes, and pilfering.",
                url="https://www.cms-kh.cz/sites/default/files/books/bilek-kutnohorske_dolovani_9Hst.pdf",
            ),
        ],
    },
    "who-guards-the-guardsmen": {
        "hap_parallels": [
            (191, "1399 Rožmberk execution confession revealing armed retainers and local officials colluding with highwaymen to ambush merchants' caravans."),
            (4758, "Jihlava execution record of insiders tipping off highway robbers about merchant wagons leaving town."),
        ],
        "works": [],
    },
}


def _slug(title: str) -> str:
    return re.sub(r"[^a-z0-9]+", "-", title.lower()).strip("-")


def load_authored_stories(design_dir: Path = QUEST_DESIGN_DIR) -> dict[str, dict[str, Any]]:
    """Parse `stories.md` and `generated-stories.md` into `story_id -> dict`."""
    out: dict[str, dict[str, Any]] = {}
    for fname in ("stories.md", "generated-stories.md"):
        fpath = design_dir / fname
        if not fpath.is_file():
            continue
        cur_title: str | None = None
        cur_lines: list[str] = []
        blocks: list[tuple[str, list[str]]] = []
        for line in fpath.read_text(encoding="utf-8").splitlines():
            if line.startswith("# "):
                if cur_title is not None:
                    blocks.append((cur_title, cur_lines))
                cur_title, cur_lines = line[2:].strip(), []
            elif cur_title is not None:
                cur_lines.append(line)
        if cur_title is not None:
            blocks.append((cur_title, cur_lines))

        for title, lines in blocks:
            if title == "Generated stories":
                continue
            sid = JOURNAL_IDS.get(title, _slug(title))
            body = "\n".join(lines).split("\n---", 1)[0]
            body = re.sub(r"\n## .*", "", body)
            paras: list[str] = []
            reqs: list[str] = []
            drawn = ""
            feas = ""
            mode = "text"
            for ln in body.splitlines():
                s = ln.strip()
                if not s:
                    continue
                if s.lower().startswith("participant requirements"):
                    mode = "reqs"
                    continue
                if s.startswith("Drawn from:"):
                    drawn, mode = s[len("Drawn from:") :].strip(), "drawn"
                    continue
                if s.startswith("Feasibility:"):
                    feas, mode = s[len("Feasibility:") :].strip(), "feas"
                    continue
                if s.startswith("- "):
                    reqs.append(s[2:].strip())
                    mode = "reqs"
                    continue
                if mode == "text":
                    paras.append(s)
                elif mode == "drawn":
                    drawn += " " + s
                elif mode == "feas":
                    feas += " " + s
            out[sid] = {
                "id": sid,
                "title": title,
                "source_file": fname,
                "text": "\n\n".join(paras),
                "requirements": reqs,
                "drawn_from": drawn.strip(),
                "feasibility": feas.strip(),
            }
    return out


class SourceCorpusResolver:
    """Resolves authored story texts and primary historical sources for all quests."""

    def __init__(
        self,
        design_dir: Path = QUEST_DESIGN_DIR,
        happenings_db: Path = DEFAULT_HAPPENINGS_DB,
    ) -> None:
        self.design_dir = design_dir
        self.happenings_db = happenings_db
        self.stories = load_authored_stories(design_dir)
        self._hap_conn: sqlite3.Connection | None = None
        self._sources_by_book: dict[int, dict[str, Any]] = {}
        if happenings_db.is_file():
            self._hap_conn = sqlite3.connect(f"file:{happenings_db}?mode=ro", uri=True, check_same_thread=False)
            self._hap_conn.row_factory = sqlite3.Row
            self._sources_by_book = {
                int(r["book"]): dict(r)
                for r in self._hap_conn.execute("SELECT * FROM source")
            }

    def close(self) -> None:
        if self._hap_conn is not None:
            self._hap_conn.close()
            self._hap_conn = None

    def resolve_happening(
        self,
        hap_id: int,
        relation: str = "direct_archival_record",
        custom_note: str = "",
    ) -> HistoricalCitation | None:
        if self._hap_conn is None:
            return None
        row = self._hap_conn.execute("SELECT * FROM happening WHERE id = ?", (hap_id,)).fetchone()
        if not row:
            return None
        src = self._sources_by_book.get(int(row["book"]), {})
        short_ed = src.get("short") or f"Book {row['book']}"
        editor = src.get("editor") or ""
        ed_title = src.get("title") or short_ed
        ed_year = src.get("year") or ""
        written = src.get("written") or ""
        lpage = row["lpage"] or ""
        page_part = f", p. {lpage}" if lpage else ""
        ed_part = f"{editor}, " if editor else ""
        yr_part = f" ({ed_year})" if ed_year else ""
        bib = f"{ed_part}{ed_title}{yr_part}{page_part} [Record #{hap_id}]."

        rec_year = str(row["year"]) if row["year"] and int(row["year"]) > 0 else (written or "late 14th–early 15th c.")
        place_mod = (row["place_modern"] or "").strip()
        place_orig = (row["place"] or "").strip()
        if place_mod and place_orig and place_mod.lower() != place_orig.lower():
            place_str = f"{place_mod} ({place_orig})"
        else:
            place_str = place_mod or place_orig or "Bohemia / Moravia"

        summary_txt = (row["summary"] or "").strip()
        if custom_note:
            summary_txt = f"{custom_note} (Archival summary: {summary_txt})"

        return HistoricalCitation(
            citation_id=f"hap-{hap_id}",
            relation=relation,
            short_title=f"{short_ed} (#{hap_id})",
            bibliographic_citation=bib,
            date_and_place=f"{rec_year} · {place_str}",
            summary=summary_txt,
            original_excerpt=(row["excerpt"] or "").strip(),
            english_translation=(row["literal"] or "").strip(),
            url=(row["url"] or src.get("portal_url") or "").strip(),
            scan_url=(row["scan_url"] or "").strip(),
        )

    def get_story_dossier(self, story_id: str, fallback_title: str = "") -> StorySourceDossier:
        st = self.stories.get(story_id)
        if st is None:
            return StorySourceDossier(
                story_id=story_id,
                story_title=fallback_title or story_id,
                source_file="",
                source_story_text="",
                companion_story_text="",
                requirements=[],
                drawn_from="",
                feasibility_note="",
                intentional_adaptations=[],
                landing_page_file=LIVE_LANDING_PAGE_BY_STORY.get(story_id, ""),
                citations=[],
            )

        # Pair companion halves of the 4-part Holy Jest questline so both halves see full context
        companion_txt = ""
        if story_id == "merry-salvation" and "what-does-the-mouse-eat" in self.stories:
            c = self.stories["what-does-the-mouse-eat"]
            companion_txt = f"Companion Continuation (`{c['title']}` in `{c['source_file']}`): {c['text']}"
        elif story_id == "what-does-the-mouse-eat" and "merry-salvation" in self.stories:
            c = self.stories["merry-salvation"]
            companion_txt = f"Companion Opening (`{c['title']}` in `{c['source_file']}`): {c['text']}"

        adaptations = list(INTENTIONAL_STORY_ADAPTATIONS.get(story_id, []))
        if st["feasibility"]:
            adaptations.append(f"Engine scope & world-limit design note (`Feasibility`): {st['feasibility']}")

        citations: list[HistoricalCitation] = []
        seen_ids: set[str] = set()

        # 1. Resolve explicit `#<id>` archival records in `Drawn from:` and story text
        raw_hids = re.findall(r"#(\d+)", (st["drawn_from"] or "") + "\n" + (st["text"] or ""))
        for m in raw_hids:
            hid = int(m)
            cid = f"hap-{hid}"
            if cid in seen_ids:
                continue
            cit = self.resolve_happening(hid, relation="direct_archival_record")
            if cit is not None:
                citations.append(cit)
                seen_ids.add(cid)

        # 2. Resolve curated primary historical works & archival parallels
        curated = CURATED_STORY_SOURCES.get(story_id, {})
        for work in curated.get("works", []):
            if work.citation_id not in seen_ids:
                citations.append(dataclasses.replace(work))
                seen_ids.add(work.citation_id)
        for hid, custom_note in curated.get("hap_parallels", []):
            cid = f"hap-{hid}"
            if cid in seen_ids:
                continue
            cit = self.resolve_happening(hid, relation="period_archival_parallel", custom_note=custom_note)
            if cit is not None:
                citations.append(cit)
                seen_ids.add(cid)

        # 3. Check `inspiration.md` cultural notes mentioned in `Drawn from:` if not yet linked
        drawn_low = (st["drawn_from"] or "").lower()
        if "inspiration.md" in drawn_low and not any(c.relation == "primary_historical_work" for c in citations):
            if "satire" in drawn_low or "butcher" in drawn_low:
                citations.append(
                    HistoricalCitation(
                        citation_id="hradec-ms-satires",
                        relation="primary_historical_work",
                        short_title="Old Czech Satires on Craftsmen and Councillors (Hradec Manuscript, c. 1360s–70s)",
                        bibliographic_citation="Staročeské satiry Hradeckého rukopisu a Smilovy školy, ed. Josef Hrabák (Prague, 1962), 'O řemeslnících' (cheating butchers, bakers, and cobblers).",
                        date_and_place="1360s–1370s · Kingdom of Bohemia",
                        summary="Vernacular Old Czech town satire skewering urban butchers and tradesmen who pass off inferior meat and short-measure customers.",
                        url="https://www.rbmonline.cz/portal/book/1409",
                    )
                )
            elif "sedletz" in drawn_low or "sedlec" in drawn_low or "guild" in drawn_low or "groschen" in drawn_low:
                citations.append(
                    HistoricalCitation(
                        citation_id="kutna-hora-corporations-mint",
                        relation="primary_historical_work",
                        short_title="Kutná Hora Mining, Minting & Parish Institutions in the Long 14th Century",
                        bibliographic_citation="Sociální studia, 'Město a společnost: Kutná Hora v dlouhém 14. století' (Masaryk University); Wenceslas II, Ius regale montanorum (c. 1300).",
                        date_and_place="14th–early 15th c. · Kutná Hora & Sedlec Abbey",
                        summary="Documents the historical tensions around Wenceslaus IV's weakening Prague groschen, Italian Court coiners, Czech hewers vs. German foremen, and Sedlec Abbey's parish/burial monopoly.",
                        url="https://journals.muni.cz/socialni_studia/article/download/5542/4640",
                    )
                )
            elif "bruncv" in drawn_low or "gesta" in drawn_low:
                citations.append(
                    HistoricalCitation(
                        citation_id="bruncvik-gesta-romanorum",
                        relation="primary_historical_work",
                        short_title="Old Czech Bruncvík, Kronika trojánská & Příběhy římské (Gesta Romanorum), late 14th c.",
                        bibliographic_citation="Příběhy římské: Staročeská Gesta Romanorum, ed. František Šimek (Prague, 1967, rbmonline book 1514); Old Czech Bruncvík & Kronika trojánská (late 14th c.).",
                        date_and_place="Late 14th c. · Kingdom of Bohemia",
                        summary="The shared narrative stock between pulpit exempla and tavern entertainment in late-14th-century Bohemian towns.",
                        url="https://www.rbmonline.cz/portal/book/1514",
                    )
                )

        return StorySourceDossier(
            story_id=story_id,
            story_title=st["title"],
            source_file=st["source_file"],
            source_story_text=st["text"],
            companion_story_text=companion_txt,
            requirements=list(st["requirements"]),
            drawn_from=st["drawn_from"],
            feasibility_note=st["feasibility"],
            intentional_adaptations=adaptations,
            landing_page_file=LIVE_LANDING_PAGE_BY_STORY.get(story_id, ""),
            citations=citations,
        )


def render_landing_page_citations_html(dossier: StorySourceDossier, lede_override: str = "") -> str:
    """Render a drop-in `<section class="quest-section" id="historical-sources">` HTML snippet
    styled to match `kcd2-landing/site/assets/quests.css`."""
    if not dossier.citations:
        return ""
    lede = lede_override or (
        "Every story in Talk to Anyone is rooted in surviving fourteenth- and early fifteenth-century "
        "Bohemian court books, visitation protocols, theological disputes, or period literature."
    )
    lines: list[str] = []
    lines.append('  <section class="quest-section" id="historical-sources">')
    lines.append('    <div class="wrap">')
    lines.append('      <h2>Historical sources &amp; period inspiration</h2>')
    lines.append(f'      <p class="lede">{html.escape(lede)}</p>')
    lines.append('      <div class="source-list">')
    for cit in dossier.citations[:4]:
        badge = {
            "direct_archival_record": "Bohemian Archival Record",
            "period_archival_parallel": "14th-c. Bohemian Parallel",
            "primary_historical_work": "Primary Period Source",
        }.get(cit.relation, "Historical Source")
        lines.append('        <article class="source-card">')
        lines.append('          <div class="source-card-top">')
        lines.append(f'            <h3>{html.escape(cit.short_title)}</h3>')
        lines.append(f'            <span class="quest-badge">{html.escape(badge)}</span>')
        lines.append('          </div>')
        lines.append(f'          <p class="source-meta">{html.escape(cit.date_and_place)}</p>')
        lines.append(f'          <p>{html.escape(cit.summary)}</p>')
        if cit.english_translation:
            tr = cit.english_translation
            if len(tr) > 280:
                tr = tr[:277].rstrip() + "..."
            lines.append(f'          <blockquote class="source-quote">&ldquo;{html.escape(tr)}&rdquo;</blockquote>')
        links: list[str] = []
        if cit.url:
            links.append(f'<a href="{html.escape(cit.url)}" rel="noopener" target="_blank">Read primary edition &rarr;</a>')
        if cit.scan_url:
            links.append(f'<a href="{html.escape(cit.scan_url)}" rel="noopener" target="_blank">View page scan &rarr;</a>')
        bib_html = html.escape(cit.bibliographic_citation)
        lines.append('          <div class="source-cite-foot">')
        lines.append(f'            <span class="source-bib">{bib_html}</span>')
        if links:
            lines.append(f'            <span class="source-links">{" &middot; ".join(links)}</span>')
        lines.append('          </div>')
        lines.append('        </article>')
    lines.append('      </div>')
    lines.append('    </div>')
    lines.append('  </section>')
    return "\n".join(lines)
