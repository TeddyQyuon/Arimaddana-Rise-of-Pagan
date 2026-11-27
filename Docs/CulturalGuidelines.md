# Cultural & Historical Guidelines (11th-Century Pagan)

**Arimaddana: Rise of Pagan** portrays one of Southeast Asia's most revered historical periods—the founding of the First Pagan Empire under King Anawrahta (r. 1044–1077 CE). Accuracy, nuance, and reverence for living religious traditions guide every system.

---

## 1. Sacred Sanctuary Rules (`ATempleSite`)

All consecrated pagodas, Buddha shrines, and monastery grounds are protected in C++ (`ATempleSite` + `ABaganCharacter::SetInSacredZone`):

- **Zero Combat & Weapons Sheathed:** Crossing a sacred boundary automatically sheaths *dha* swords, spears, daggers, and bows and disables offensive inputs.
- **Footwear Removed:** Entering pagoda precincts triggers respectful barefoot posture at entrance thresholds.
- **No Mounts Inside Precincts:** Ponies, ox carts, and war elephants halt peacefully outside sanctuary walls; players dismount to enter on foot.
- **No Climbing on Enshrined Stupas:** While players may climb earthen walls, timber rooftops, bamboo scaffolding on incomplete structures, and toddy palms, **completed enshrined stupas are strictly non-climbable**.
- **Monks & Sacred Images Protected:** Monks (*Sangha*—whether Theravada or peaceful rural elders) and Buddha images are never valid targets for violence, theft, or ragdoll physics.

---

## 2. Historical Accuracy & Chronicle Nuance

### 2.1 Distinguishing Chronicles from Archaeology & Epigraphy
Many famous dates from Anawrahta's reign derive from later Myanmar royal chronicles (*Mahayazawin*, *Hmannan Yazawin*) rather than contemporary stone inscriptions (see [HistoricalReference.md](HistoricalReference.md) for the full historiographical synthesis).
- **In-Game Rule:** Codex entries, loading lore, and dialogue qualify chronicle-derived dates and legends with phrases such as *"traditionally"* or *"according to chronicle date"* (for example, Tharabar Gate's traditional 849 CE founding or the 32 white elephants carrying the Thaton Tipitaka).
- **Archaeological & Epigraphic Context:** Incorporate **Bob Hudson's** findings (Pyu finger-marked brick continuity, c. 650–830 CE Otein Taung settlement layers, and 11th–13th c. radiocarbon dates for the standing eastern city walls), **Michael Aung-Thwin's** epigraphic critique of the Thaton conquest narrative (highlighting indigenous Kyaukse agrarian growth alongside Anawrahta's Tenasserim-wide votive tablets), and **Dr. Than Tun's** finding that contemporary Pagan inscriptions honor ***arañ* (*araññavāsī*)** forest monks rather than a demonized "Ari" sect.
- **Architectural Appearance:** In the late 11th century, Pagan temples were **not weathered red brick ruins**—they stood as true radiating brick voussoir structures gleaming in fresh white lime stucco accented with mineral pigments and gilded finials. Only a fraction of Bagan's later monument count existed.

### 2.2 Respectful Portrayal of Mon Culture & King Manuha
- Avoid framing the 1057 conquest of Thaton as simple hero-versus-villain triumphalism.
- **King Manuha** is portrayed with royal gravitas and quiet sorrow, and the **Mon scholars, weavers, and builders** brought to Myinkaba are shown as vital contributors to Pagan's golden age—balanced naturally through Mi Thaw's perspective.

### 2.3 Nuanced Depiction of the Ari Order & *Nat* Traditions
- **The Ari Monks:** Later chronicles often painted the pre-reform Ari order harshly. In-game, the Ari are depicted with historical nuance: an influential, diverse forest-and-village religious order encompassing worldly powerbrokers as well as ordinary rural teachers who sincerely served local communities.
- ***Nat* Worship & Mount Popa:** Indigenous *nat* spirits—including Mount Popa legends such as Byatta, Me Wunna, and the Shwe Hpyin brothers—are woven into world lore with cultural sensitivity rather than campy exaggeration.

### 2.4 Period Material Culture, Language & Advisory Process
- **11th-Century Dress & Body Art:** Verify authentic early Pagan silhouettes—tucked *paso* wraps, Mon woven skirts, knotted hair styles, traditional protective torso/thigh tattooing, bamboo/teak domestic halls, and period *dha* metallurgy—rather than importing 18th/19th-century Konbaung court costumes wholesale.
- **Language & Script:** Record dialogue in **Burmese** and **Mon** voice-over (with clean localization subtitles) and render inscriptions using valid Unicode Myanmar/Mon script.
- **Historian Review:** Retain **Myanmar and Mon historians, epigraphers, and archaeologists** before final asset freeze to audit temple reliefs, royal titles, and monastic etiquette.

---

## 3. Deliberately Excluded Later Monuments & Modern Context

*Note: This section documents real-world historical boundaries for the development team only; these monuments and modern facts do **not** appear inside the 1056–1060 CE game world.*

Because **Arimaddana: Rise of Pagan** takes place in **1056–1060 CE**, iconic later Bagan landmarks did not yet exist and are **deliberately excluded** from the world map:
- **Ananda Temple** (built 1105 CE under King Kyansittha)
- **Thatbyinnyu Temple** (built mid-12th c., c. 1144 CE under King Alaungsithu)
- **Dhammayangyi Temple** (built c. 1170 CE under King Narathu)
- **Sulamani Temple** (built 1183 CE under King Narapatisithu)
- **Htilominlo Temple** (built 1218 CE under King Nadaungmya)
- **Gawdawpalin Temple** (late 12th / early 13th c.)
- **Mingalazedi Pagoda** (completed c. 1284 CE)
- **Mahabodhi Temple** (early 13th c.)
- **Shwezigon Pagoda (completed state):** Begun by Anawrahta, so in 1056–1060 CE it appears under construction with bamboo scaffolding rather than in its finished 1102 CE form.

Modern real-world developments—including **New Bagan**, modern **UNESCO World Heritage status (2019)**, post-**2016 earthquake** restoration steel/brickwork, modern vehicles, and contemporary tourism infrastructure—are likewise completely omitted so players experience Bagan as it stood at the dawn of the First Empire.
