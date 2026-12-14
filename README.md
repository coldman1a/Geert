# Geert

Het eigen besturingssysteem van Geert, vanaf nul gebouwd.
De kernel — het hart van het systeem, dat met de computer
zelf praat (scherm, toetsenbord, klok, netwerkkaart,
muis, geheugen en schijf) — heet **Coldcore**. Het bureaublad en de
assistent **Alissa** draaien bovenop Coldcore.

Bij het opstarten zie je een rustig opstartscherm zoals op een iMac:
groot **Hallo** in het midden, met daaronder **Geert** en
"met Coldcore als hart", een
menubalk bovenaan en een dock onderaan, zoals macOS. Daarna kan je
op Enter drukken en praten met je eigen assistent
**Alissa** (zoals Jarvis, met vrouwenstem):
hij begroet je en voert getypte commando's uit in het Nederlands,
met een AZERTY-toetsenbord (België).

## Wat zit erin?

- `boot/boot.asm` — bootloader: laadt Coldcore van schijf
  (max. 448 KiB), schakelt naar 32-bit protected mode en
  springt naar Coldcore.
- `kernel/kernel.c` — Coldcore, de kernel in C:
  VGA-tekstscherm, het grote Hallo-opstartscherm, toetsenbord-invoer (AZERTY België) en de
  assistent Alissa met commando's.
- `kernel/entry.asm` — instappunt van Coldcore.
- `kernel/linker.ld` — linkerscript (Coldcore op adres 0x8000).
- `Makefile` — bouwt alles tot één schijfimage `geert.img`.

## Vereisten

- `nasm` (assembler)
- `gcc` met 32-bit ondersteuning (`gcc -m32`)
- `make`
- `qemu-system-i386` om te testen

Op Debian/Ubuntu:

```sh
sudo apt install nasm gcc make qemu-system-x86
```

## Bouwen

```sh
make
```

Dat maakt `geert.img` (1 MB schijfimage).

## Testen in QEMU

```sh
make run
```

Er opent een QEMU-venster met het Hallo-scherm. Typen kan meteen;
de toetsenbordindeling is AZERTY (België).

## Eerste opstart: Alissa stelt zich voor

Na het Hallo-scherm druk je op Enter. Dan start de
setup-assistent Alissa, zoals bij een nieuwe iMac: zij
stelt zich voor als Alissa, vertelt dat
het hart van Geert Coldcore heet en vraagt stap
voor stap je naam, je favoriete kleur, of je van muziek en
grapjes houdt, een slotcode (leeg = geen slot) en welke stem
je wil (vrouwenstem of mannenstem; Geert koos vrouwenstem). Zij
reageert persoonlijk ("Hallo <naam>, leuk je te ontmoeten!"),
bevestigt je keuzes en past naam en kleur meteen toe op het
bureaublad en in de assistent.

Eerlijk over de stem: echte spraak kan nog niet, daar is een
geluidsdriver voor nodig. De assistent "praat" nu met grote
duidelijke teksten met een geluidssymbool en vrolijke
PC-speaker-piepjes bij elke vraag (hoger en vriendelijker
bij de vrouwenstem), als eerste stap naar een
echte stem. Je antwoorden typ je met het toetsenbord.

## De assistent: Alissa

Na de setup begroet Alissa je:
"Hallo <naam>, ik ben Alissa. Waarmee kan ik helpen?" Typ een commando en druk op Enter:

- `instellingen` — de setup opnieuw doen of wijzigen
- `over mij` — je gekozen instellingen tonen

- `help` — lijst met commando's
- `over` — Alissa stelt zich voor; info over Geert en
  de Coldcore-kernel
- `kernel` (of `coldcore`) — uitleg over Coldcore, het hart
  van Geert
- `tijd` — hoe laat het is (klok van de computer)
- `datum` — welke dag het vandaag is
- `reken` — rekenmachine, bijvoorbeeld `reken 5+3` (ook `-`, `*`, `/`)
- `kleur` — schermkleur veranderen, bijvoorbeeld `kleur groen`
  (zwart, blauw, groen, cyaan, rood, paars of bruin)
- `naam` — vertel de assistent je naam; hij onthoudt die
- `spel` — raad het getal van 1 tot 10
- `notitie` — notitie bewaren en teruglezen, bijvoorbeeld
  `notitie melk kopen`; daarna toont `notitie` hem weer
  (`notitie wis` wist hem). Bewaard tijdens de sessie.
- `taak` — taak toevoegen, bijvoorbeeld `taak brood bakken`
- `taken` — je takenlijst tonen
- `klaar` — taak afvinken, bijvoorbeeld `klaar 1`
- `weer` — het weer vragen (hij kan nog geen weer ophalen)
- `muziek` — de assistent speelt een liedje via de PC-speaker
- `kalender` — maandkalender tonen, met vandaag tussen `[ ]`
- `timer` — afteltimer in seconden, bijvoorbeeld `timer 10`,
  met piepjes aan het einde
- `tekening` — ASCII-tekening van een kat;
  `tekening hart` tekent een hart
- `dobbelsteen` — gooi een dobbelsteen van 1 tot 6
- `munt` — kop of munt
- `klok` — grote digitale klok die elke seconde bijwerkt;
  druk op een toets om te stoppen
- `stopwatch` — stopwatch: druk op een toets om te starten
  en nog eens om te stoppen
- `steen-papier-schaar` — spel tegen de computer
- `compliment` — de assistent geeft je een compliment
- `bureaublad` — bureaublad dat hard lijkt op een iMac/macOS,
  in tekstmodus: menubalk bovenaan (Geert, Archief, Bewerk,
  Weergave, Help, datum en klok), vensters met
  stoplichtknoppen (rood, geel, groen) voor klok, kalender,
  taken, notities en agenda, en een dock onderaan met
  Kalender, Browser, Notities, Taken, Boodschappen, Muziek,
  Spel, Coldmania en Help.
  Druk op een toets om terug te gaan. Eerlijk: het is
  VGA-tekst (80x25), dus het lijkt op macOS maar het is
  geen echte grafische macOS.
- `logo` — grafisch scherm: het echte Coldmania-logo
  in echte pixels, 640x480 via de
  Bochs/QEMU-framebuffer, met menubalk en dock. Het
  logo is precies zoals op de site: dik zwart
  unicursal hexagram in een doorlopende lijn (punt
  boven en onder, punten links en rechts) met een
  gevuld zwart klavertjevier in het midden, geen
  vierkant en geen cirkel eromheen, op lichte
  achtergrond. Hetzelfde logo staat in de
  Coldmania-kaart en het dock van `grafisch`, en als
  tekstlogo naast "Hallo" op het opstartscherm. Druk op een toets om terug te gaan
  naar tekstmodus; Coldcore bewaart daarvoor alle
  VGA-registers en het lettertype en zet ze terug.
  Lukt grafisch niet (andere videokaart), dan tekent
  Alissa het logo in tekstmodus met blokjes. Kleine
  logo's staan ook naast "Hallo" op het opstartscherm.
  De muis werkt in het grafische bureaublad
  (`grafisch` of `muis`), hier nog niet.
- `grafisch` (of `muis`) — grafisch bureaublad in echte pixels,
  640x480 zoals het iMac-voorbeeld: menubalk bovenaan
  (Geert, Archief, Bewerk, Weergave, Help, datum en
  klok), groot "Hallo" met je naam, kaarten/vensters
  met stoplichtknoppen (rood, geel, groen) voor klok,
  kalender (vandaag blauw gemarkeerd), taken, agenda,
  notities en Coldmania met echte gegevens van deze
  sessie, en een dock onderaan met Kalender, Browser,
  Notities, Taken, Muziek, Spel, Coldmania en Help.
  De PS/2-muis werkt: Coldcore beweegt een pijlcursor
  over het bureaublad en klikken op het dock of een
  kaart opent de app in een groot venster met
  stoplichtknoppen en de echte gegevens van deze
  sessie (Notities, Taken, Kalender/Agenda, Coldmania
  met het echte logo, Browser, Klok, Muziek, Spel en
  Help). De rode stoplichtknop sluit het venster
  weer; klikken op een andere app in het dock
  wisselt. Slepen aan de titelbalk verplaatst het
  venster over het bureaublad. In de Notities-app
  kan je rechtstreeks typen met het AZERTY-
  toetsenbord (Backspace wist, cursorblokje achter
  de tekst); dat is dezelfde notitie als bij
  `notitie <tekst>`, dus `bewaar` neemt hem mee
  op schijf. In de Taken-app klik je op een taak
  om hem af te vinken (of weer open te zetten) en
  typ je onderaan een nieuwe taak met Enter; dat
  is dezelfde takenlijst als bij `taak <tekst>` en
  `klaar <nummer>`, dus `bewaar` neemt ook die mee.
  In de Kalender/Agenda-app zie je de hele maand
  als grid (maandag eerst, weekend zacht, vandaag
  blauw). Met de knoppen < en > blader je door de
  maanden (ook over de jaargrens), met VANDAAG
  spring je terug naar vandaag en klikken op een
  dag kiest die dag (groen); onderaan staat de
  gekozen dag met het aantal afspraken. Typen kan
  ook nog: onderaan typ je een nieuwe afspraak
  met Enter; dat is dezelfde agenda als bij
  `agenda <tekst>`, dus `bewaar` neemt ook die
  mee op schijf.
  In de Boodschappen-app (BOODSCH in het dock)
  klik je op een item om het als gekocht af te
  vinken (of weer open te zetten) en typ je
  onderaan een nieuwe boodschap met Enter; dat
  is dezelfde lijst als bij `koop <tekst>` en
  `gekocht <nummer>`, dus `bewaar` neemt ook
  die mee op schijf.
  In de Bestanden-app (BESTAND in het dock) zie je
  links de mappen en rechts de bestanden in de
  huidige map; klik op een map om erin te gaan
  (zoals `ga <map>`) en klik op een bestand om de
  inhoud onderaan te lezen (zoals `lees <naam>`).
  Dat zijn dezelfde mappen en bestanden als bij
  `map`, `bestand` en `bestanden`, dus `bewaar`
  neemt ze mee op schijf.
  Klik op het logo of GEERT links in de menubalk
  voor de Instellingen-app: klik op een rij om de
  kleur te wisselen (zwart, blauw, groen, cyaan,
  rood, paars, bruin) of muziek, grapjes en stem
  (vrouw/man) om te klappen. Dat zijn dezelfde
  instellingen als in de setup, dus `bewaar` neemt
  ze mee op schijf en na herstart staan ze er nog.
  In de Spel-app speel je raad-het-getal met de
  muis: klik op een cijferknop van 1 tot 10 en
  Alissa zegt hoger of lager; met NIEUW SPEL
  begin je opnieuw. Dat is hetzelfde spel als
  bij het commando `spel`.
  In de Muziek-app klik je op een liedje en
  speelt Alissa het meteen via de PC-speaker:
  Vader Jacob (zoals bij `muziek`), Ode aan
  de vreugde of Alissa's eigen liedje. Het
  venster toont welk liedje speelt of gespeeld
  is. Eerlijk: het is PC-speaker-piepjesmuziek,
  nog geen echte geluidsdriver.
  In de Reken-app (REKEN in het dock) reken je
  met klikbare knoppen: cijfers, + - x / en =,
  met C om alles te wissen. Typen met AZERTY kan
  ook (Enter is =). Hele getallen, zoals bij
  `reken 5+3`; delen door nul weigert Alissa.
  Klik op de Klok-kaart voor de Klok-app: een
  analoge klok die live meeloopt, de digitale
  tijd ernaast en een stopwatch met klikbare
  START/STOP- en RESET-knoppen, zoals bij het
  commando `stopwatch` (in seconden).
  In de Teken-app (TEKEN in het dock, of typ
  `teken`) kies je een kleur in het palet en
  teken je door de muisknop ingedrukt te houden
  en te slepen; snel slepen wordt een vloeiende
  lijn. WIS maakt het tekenvel leeg. Met
  `bewaar` gaat de tekening (en de gekozen
  kleur) mee op schijf, zodat ze na herstart
  weer in de Teken-app staat.
  Klik op Hallo bovenaan (of typ `alissa`) voor
  de Alissa-chat: typ een vraag met Enter of klik
  op een woord (TIJD, DATUM, TAKEN, GRAP) en
  Alissa antwoordt meteen in het venster. Ze kent
  tijd, datum, taken, agenda, boodschappen, je
  notitie, gewicht, calorieen, water, slaap,
  bloeddruk, routine, planten, sport, aquarium,
  herinneringen en grapjes;
  wat ze
  nog niet kent, zegt
  ze eerlijk.
  Typ `grafiek` voor de Gewicht-app: een staaf
  per meting (laatste groen), een rode doellijn
  op 85,0 kg, eerste en laatste datum eronder en
  hoeveel er nog af moet. Onderaan typ je een
  nieuwe meting met Enter, zoals `91,1`.
  Esc (of een toets buiten Notities, Taken,
  Agenda, Boodschappen, Gewicht en de Alissa-chat)
  gaat terug naar tekstmodus. Lukt
  grafisch niet (andere videokaart), dan zegt Alissa
  dat eerlijk en verwijst ze naar `bureaublad`.
- `gewicht 91,1` — je gewicht noteren met de datum van
  vandaag; dezelfde dag opnieuw wegen werkt de meting
  bij. Een oude meting kan ook, met datum erbij:
  `gewicht 94,3 03-09-2026`. De lijst blijft op datum
  gesorteerd, tot 60 metingen.
- `gewichten` — lijst met een balkje per meting, hoeveel
  er al af is sinds de eerste meting en hoeveel nog tot
  het doel van 85,0 kg. `gewicht wis` wist alles.
- `grafiek` — grafische Gewicht-app met staven en
  doellijn (zie bij `grafisch` hierboven).
- `calorie 350 ontbijt` — calorieen noteren met de
  datum van vandaag; je dagbudget is 1.400 kcal.
  Alissa zegt meteen het totaal van vandaag en
  hoeveel er nog over is (of hoeveel je erover zit).
- `calorieen` — lijst van vandaag met totaal, balkje
  en nog over tot 1.400 kcal. `calorie wis` wist
  alles. In de Alissa-chat kent ze ook "calorieen".
- `drink` — een glas water (250 ml) noteren voor
  vandaag. `water 2` noteert twee glazen tegelijk.
- `water` — glazen water van vandaag met balkje en
  hoeveel er nog te gaan is tot het doel van
  8 glazen (2 liter). `water wis` wist alles.
  In de Alissa-chat kent ze ook "water".
- `slaap 23u30 7u00` — je slaap noteren; Alissa rekent
  zelf uit hoe lang je sliep, ook over middernacht
  heen. Korter kan ook: `slaap 7,5` (uren) of
  `slaap 450 min`. Een oude nacht kan met datum
  erbij, bijvoorbeeld `slaap 7,5 13-12-2026`; de
  datum is de ochtend waarop je wakker werd en de
  lijst blijft op datum gesorteerd, tot 60 nachten.
  Dezelfde dag opnieuw noteren werkt de nacht bij.
- `slaap` — je laatste 7 nachten met balkje per
  nacht, het gemiddelde per nacht en hoe de laatste
  nacht tegenover het doel van 8 uur staat.
  `slaap wis` wist alles. In de Alissa-chat kent ze
  ook "slaap", en het dag- en weekoverzicht tonen
  je slaap mee.
- `bloeddruk 131 79 76` — je bloeddruk noteren
  (boven, onder, pols; pols mag weg en `131/79` kan
  ook) met de datum van vandaag. Een oude meting kan
  met datum erbij, bijvoorbeeld
  `bloeddruk 131 79 76 09-12-2026`; meerdere
  metingen op een dag blijven allemaal staan en de
  lijst blijft op datum gesorteerd, tot 60 metingen.
  Alissa noteert alleen en geeft geen medisch oordeel.
- `bloeddruk` (of `druk`) — je laatste 7 metingen met
  het gemiddelde en de laatste meting.
  `bloeddruk wis` wist alles. In de Alissa-chat kent
  ze ook "bloeddruk", en het dag- en weekoverzicht
  tonen je bloeddruk mee.
- `routine` — je dagelijkse routine als checklist
  van vandaag: ochtend (medicatie, gezicht, voeten),
  supplementen bij een maaltijd en avond (gezicht,
  voeten). `routine klaar 1` vinkt een nummer af,
  nog eens hetzelfde nummer zet het weer open en
  `routine wis` zet alles van vandaag weer open.
  Elke nieuwe dag begint de lijst vanzelf opnieuw.
  In de Alissa-chat kent ze ook "routine", en het
  dagoverzicht toont hoeveel er klaar is.
- `plant water` — noteren dat je vandaag je planten
  water gaf. Een oude keer kan met datum erbij,
  bijvoorbeeld `plant water 07-12-2026`; de lijst
  blijft op datum gesorteerd, tot 60 dagen, en
  dezelfde dag twee keer noteren telt als een keer.
  Een datum in de toekomst weigert Alissa netjes.
- `planten` — je laatste 7 plantendagen, hoeveel
  dagen geleden de laatste keer was en wanneer de
  volgende controle is (richtlijn: om de 7 dagen
  kijken of ze water nodig hebben, niet elke plant
  wil evenveel). `planten wis` wist alles. In de
  Alissa-chat kent ze ook "planten", en het
  dagoverzicht toont de laatste keer mee.
- `sport 20 roeien` — 20 minuten sporten noteren
  (zonder soort is het roeien; `roei 20` kan ook).
  Een oude keer kan met datum erbij, bijvoorbeeld
  `sport 20 roeien 13-12-2026`; de lijst blijft op
  datum gesorteerd, tot 60 keren. Een datum in de
  toekomst en meer dan 600 minuten weigert Alissa
  netjes.
- `sport` — je laatste 7 sportkeren, het totaal van
  vandaag en van de laatste 7 dagen, met als doel
  150 minuten beweging per week. `sport wis` wist
  alles. In de Alissa-chat kent ze ook "sport", en
  het dag- en weekoverzicht tonen het mee.
- `aquarium 23,1` — de watertemperatuur van je
  aquarium noteren (richtlijn rond 23,0 graden). Een
  oude meting kan met datum erbij, bijvoorbeeld
  `aquarium 22,8 13-12-2026`; meerdere metingen op
  een dag blijven allemaal staan en de lijst blijft
  op datum gesorteerd, tot 60 metingen. Een datum
  in de toekomst en temperaturen buiten 10,0 tot
  35,0 graden weigert Alissa netjes.
- `aquarium` (of `aqua`) — je laatste 7 metingen met
  balkje, het gemiddelde en hoe de laatste meting
  tegenover de richtlijn van 23,0 graden staat.
  `aquarium wis` wist alles. In de Alissa-chat kent
  ze ook "aquarium", en het dag- en weekoverzicht
  tonen het mee.
- `herinnering morgen planten water` — een herinnering
  klaarzetten voor morgen. `vandaag` en `overmorgen`
  kunnen ook, of een echte datum:
  `herinnering 20-12-2026 tandarts` (`20/12/2026` mag
  ook). De lijst blijft op datum gesorteerd, tot
  12 herinneringen. Een datum die niet bestaat, zoals
  32-12-2026, weigert Alissa netjes.
- `herinnering` (of `herinneringen`) — je lijst met
  nummer, datum en erbij of het vandaag, morgen, over
  zoveel dagen of te laat is. `herinnering klaar 1`
  haalt nummer 1 weg als het gedaan is,
  `herinnering wis 1` wist er een en
  `herinnering wis` wist alles. In de Alissa-chat kent
  ze ook "herinneringen", en het dag- en weekoverzicht
  tonen ze mee.
- `stappen 6500` — het aantal stappen van vandaag
  noteren (`6.500` met punt kan ook). Een oude dag
  kan met datum erbij, bijvoorbeeld
  `stappen 7200 13-12-2026`; dezelfde dag opnieuw
  noteren werkt het dagtotaal bij en de lijst blijft
  op datum gesorteerd, tot 60 dagen. Een datum in
  de toekomst en meer dan 60.000 stappen weigert
  Alissa netjes.
- `stappen` (of `stap`) — je laatste 7 dagen met
  balkje tegen het dagdoel van 8.000 stappen, het
  totaal van vandaag en het gemiddelde van de
  laatste 7 dagen. `stappen wis` wist alles. In de
  Alissa-chat kent ze ook "stappen", en het dag- en
  weekoverzicht tonen het mee.
- `vind melk` (of `zoeken melk`) — zoeken in alles wat
  je genoteerd hebt: notitie, taken, agenda,
  boodschappen, herinneringen, mappen, bestanden
  (naam en inhoud, in alle mappen), calorieen en
  sport. Hoofdletters maken niet uit en een stuk van
  een woord mag ook (`vind mel`). Alissa toont de
  eerste 12 resultaten met erbij waar ze staan. In
  de grafische Alissa-chat kan het ook: typ
  `vind melk` (of `zoek melk`) en ze zegt hoeveel
  resultaten er zijn en wat het eerste is. Let op:
  `zoek` alleen blijft het DNS-commando
  (`zoek coldmania.be`).
- Pijltje omhoog/omlaag aan de prompt — bladeren door
  je laatste 20 commando's van deze sessie; wat je al
  getypt had komt terug als je weer helemaal omlaag
  bladert. Enter voert het getoonde commando uit
  (aanpassen kan eerst ook, met Backspace).
- Tab aan de prompt — een commando aanvullen: typ een
  paar letters en druk op Tab, bijvoorbeeld
  `ges` + Tab wordt `geschiedenis ` (met spatie
  erachter). Passen er meer commando's bij, dan vult
  Alissa aan tot het stuk dat ze gemeen hebben
  (`ge` + Tab toont gewicht, gewichten,
  geschiedenis, geheim en gekocht; `gew` + Tab
  wordt `gewicht`) en
  staat je regel daarna weer klaar aan de prompt.
  Hoofdletters maken niet uit; alleen het eerste
  woord wordt aangevuld. Tab op een lege regel
  geeft een korte uitleg.
- `geschiedenis` (of `historiek`) — je laatste
  commando's als genummerde lijst. `!!` (of `opnieuw`) doet het
  laatste commando opnieuw, `!3` (of `opnieuw 3`)
  nummer 3 uit de lijst en `!vind` (of
  `opnieuw vind`) het laatste commando dat met
  vind begint. De `!` staat op Belgische AZERTY
  naast de è-toets. `geschiedenis wis` maakt de lijst
  leeg. Bewust alleen in het geheugen: `bewaar` zet
  de geschiedenis niet op schijf en een
  slotcode-commando komt er nooit in te staan.
- `snel ochtend = vandaag` — maak je eigen
  snelcommando: daarna doet `ochtend` hetzelfde als
  `vandaag`. Extra tekst erachter mag ook
  (`snel melk = koop`, daarna `melk kaas` wordt
  `koop kaas`). `snel` toont de lijst, `snel wis
  ochtend` wist er een en `snel wis` wist alles.
  Een bestaand commando overschrijven kan niet en
  naar `slot`/`wachtwoord` wijzen ook niet. Tab
  vult snelcommando's mee aan en `bewaar` zet ze
  op schijf, zodat ze na herstart blijven staan.
- `vandaag` (of `dagoverzicht`) — alles van vandaag in
  een oogopslag: datum, gewicht, calorieen, water,
  slaap, bloeddruk, routine, planten, sport,
  stappen, aquarium, herinneringen, taken,
  agenda, boodschappen en je notitie.
- `week` (of `weekoverzicht`) — de laatste 7 dagen
  naast elkaar: calorieen per dag met balkje, gewicht,
  slaap, bloeddruk, sport, stappen en aquarium als er die
  dag iets
  genoteerd was, gemiddelden, gewichtsverschil
  over de week en je herinneringen tot en met
  komende week.
  In de Alissa-chat kent ze ook "week".
- `coldmania` — Coldmania-app: Geerts site als app in het
  OS, met een voorbeeld-tijdlijn (nep-berichten van onder
  meer Sir Memesalot en Grafhumor, geen echte data).
  De echte site openen kan met de browser (zie
  `browser coldmania.be`), maar eerlijk: dat is http
  zonder https, dus de site stuurt door naar https en
  aanmelden lukt nog niet.
- `site` — adres van de site tonen (coldmania.be), met
  dezelfde eerlijke uitleg.
- `internet` (of `netwerk`) — internet les 1 en 2: zoekt
  een netwerkkaart (Realtek RTL8139 of Intel e1000) op de
  PCI-bus, zet ze aan en toont het MAC-adres. Met een
  RTL8139 doet hij daarna echt DHCP: hij stuurt een
  Discover-broadcast, ontvangt een Offer, stuurt een
  Request en wacht op de ACK, en toont dan het verkregen
  IP-adres met subnetmasker, router en DNS-server (in
  QEMU met user networking meestal 10.0.2.15). Lukt DHCP
  niet, dan zegt hij dat eerlijk en is er geen IP. Voor
  de e1000 is er nog geen pakketten-driver. Daarna kan
  je met `dns` namen opzoeken en met `browser` een
  http-site openen. In QEMU test je met:
  `qemu-system-i386 -drive format=raw,file=geert.img -netdev user,id=net0 -device rtl8139,netdev=net0`
  (`make run` doet dit al.)
- `dns coldmania.be` (of `zoek coldmania.be`) — internet
  les 3: namen opzoeken. Zonder IP vraagt hij eerst zelf
  DHCP. Daarna vraagt hij met ARP ("Wie heeft dit
  IP-adres?") het MAC-adres van de DNS-server (of van de
  router als de DNS-server in een ander netwerk zit) en
  stuurt hij een DNS-vraag als UDP-pakket naar poort 53
  van de DNS-server uit DHCP. Het antwoord wordt echt
  verwerkt, inclusief compressie-pointers en meerdere
  A-records; hij toont dan op welk IP-adres de naam woont.
  Zonder naam zoekt hij coldmania.be op. Bestaat de naam
  niet (foutcode 3) of komt er geen antwoord, dan zegt
  hij dat eerlijk. Daarna kan je de site openen met
  `browser <naam>` (alleen http, https nog niet).
- `browser example.com` (of `open example.com`) —
  internet les 4: TCP en een simpele browser in
  Netscape-stijl. Zonder IP vraagt hij eerst zelf DHCP,
  zoekt de naam op via DNS en het MAC-adres via ARP
  (een IP-adres als adres mag ook, dan slaat hij DNS
  over). Daarna zet hij echt een TCP-verbinding op
  (SYN -> SYN-ACK -> ACK, met correcte checksums),
  stuurt een HTTP GET (`GET / HTTP/1.0`), verzamelt het
  antwoord met volgnummers en ACK's, sluit netjes af
  met FIN en toont de pagina als gewone tekst in een
  Netscape-achtig venster met adresbalk, status en
  titel. Een pad en poort mag ook:
  `browser example.com/pad`, `browser 10.0.2.100:8080`.
  Zonder adres opent hij example.com. Eerlijk: alleen
  http. https heeft versleuteling (TLS) nodig en dat
  kan Geert nog niet; sites die naar https doorsturen,
  zoals coldmania.be, tonen dus alleen de
  doorverwijzing en aanmelden lukt nog niet. Geerts
  netscape-g past niet in dit OS (veel te groot,
  gemaakt voor Linux/Windows), dus dit is een eigen
  kleine browser in Netscape-stijl.
- `versleutel hallo geert` — internet les 5:
  versleuteling, eerste stap richting https. Dit is een
  eenvoudige oefen-versleuteling (XOR met een
  sleutelwoord), getoond als hex. Eerlijk: geen echte
  beveiliging, wie het sleutelwoord raadt leest alles.
- `ontsleutel` — maakt de laatste versleuteling ongedaan
  (`ontsleutel <hex>` kan ook met hex van eerder).
- `hash abc` — SHA-256-vingerafdruk van de tekst, wel een
  echte bouwsteen van TLS. Dezelfde tekst geeft altijd
  dezelfde hash, een letter anders geeft een heel andere,
  en de tekst kan je er niet uit terughalen. Zonder tekst
  doet hij de bekende test met `abc`; de zelftest
  controleert tegen de bekende testvector
  (`ba7816bf...20015ad`).
- `https` (of `tls`) — uitleg wat https/TLS doet:
  geheime sleutels afspreken (handshake), certificaat
  controleren en daarna alles versleuteld versturen,
  met hashes als bewaking tegen veranderingen onderweg.
  Sinds les 11 kan de handshake echt over TCP
  (`veilig coldmania.be`), sinds les 12 kan hij een
  X.509-certificaat lezen (`certificaat lees`) en sinds
  les 13 de ECDSA-handtekening controleren (`ecdsa`)
  en sinds les 14 de vertrouwensketen volgen met
  naam en datum (`keten`). Sinds les 15 controleert
  Alissa het certificaat echt in `veilig` (keten,
  naam, datum en CertificateVerify); eerlijk: alleen
  tot haar ene ingebouwde oefen-root, een echte
  root-lijst voor echte sites moet nog. Echte versleuteling met
  ChaCha20 kan hij sinds les 7 wel, bewaking tegen
  knoeien met Poly1305 sinds les 8, de echte
  sleutelafspraak X25519 plus een nagespeelde
  TLS-handshake sinds les 9 (`handshake`) en echte
  handtekeningen met Ed25519 sinds les 10
  (`handtekening`).
- `toevalsgetal` (of `willekeurig`) — internet les 6:
  verse toevalsbytes, getoond als hex en als getal.
  Heeft de processor RDRAND, dan komt het toeval uit de
  hardware. Anders worden timer (PIT), klok (RTC) en de
  processorteller (RDTSC) gemengd met SHA-256; het OS
  zegt er eerlijk bij welke bron gebruikt is en dat de
  tweede bron zwakker is (niet goed genoeg voor echte
  sleutels). TLS begint elke verbinding met verse
  toevalsgetallen, zodat sleutels nooit hetzelfde zijn.
- `sleutel` — Diffie-Hellman als oefening met kleine
  getallen (p=10007, g=5): jij en de site spreken een
  gedeeld geheim af zonder het ooit te versturen, en
  daarvan wordt met SHA-256 een sessiesleutel gemaakt.
  Een meekijker ziet alleen p, g, A en B. Eerlijk: p is
  hier piepklein en zo te kraken; echte TLS gebruikt
  enorme getallen (X25519). De sessiesleutel wordt
  bewaard voor les 7.
- `geheim hallo geert` — internet les 7: echte
  versleuteling met ChaCha20, dezelfde versleuteling
  als in https (TLS). Hij gebruikt de sessiesleutel
  uit les 6 (die spreekt hij eerst zelf af als dat nog
  niet gebeurd is) en een verse nonce per bericht, en
  toont de cijfertekst als hex. De zelftest controleert
  ChaCha20 tegen de bekende testvector (sleutel en
  nonce nul: `76b8e0ad...8b770dc7`). Eerlijk: het
  algoritme is echt, maar de sleutel komt nog uit de
  kleine Diffie-Hellman-oefening. Bewaking tegen
  veranderingen onderweg kan sinds les 8 met `bewaak`.
- `ongeheim` — ontsleutelt het laatste `geheim` weer
  (`ongeheim <hex>` kan ook, met dezelfde sleutel en
  nonce).
- `bewaak hallo geert` — internet les 8: versleutelen
  én bewaken met ChaCha20-Poly1305, zoals in https
  (TLS). Eerst versleutelen, daarna een Poly1305-zegel
  over de cijfertekst; de eenmalige Poly1305-sleutel
  komt uit ChaCha20-blok 0 (RFC 8439). De zelftest
  controleert Poly1305 tegen de bekende testvector
  (`a8061dc1...0c0127a9`). Eerlijk: de sessiesleutel
  komt nog uit de kleine Diffie-Hellman-oefening en
  certificaten controleren kan nog niet.
- `controleer` — klopt het zegel van het laatste
  `bewaak`-bericht nog? Alleen dan wordt het
  ontsleuteld en getoond; anders wordt het geweigerd.
- `knoei` — doe alsof een aanvaller onderweg een bit
  van de cijfertekst omdraait. Daarna meldt
  `controleer` dat er geknoeid is.
- `certificaat` — uitleg wat een certificaat is (een
  digitaal paspoort van een site, ondertekend door een
  vertrouwde uitgever) en hoe de browser dat
  controleert. Eerlijk: site-certificaten helemaal
  controleren kan nog niet; handtekeningen tekenen en
  controleren kan sinds les 10 wel met Ed25519
  (`handtekening`), maar echte certificaten gebruiken
  meestal ECDSA of RSA en staan in X.509-formaat. Dat
  lezen kan sinds les 12 met `certificaat lees` en de
  ECDSA-handtekening controleren sinds les 13 met
  `ecdsa` en de keten tot een vertrouwde root sinds
  les 14 met `keten`. De TLS-handshake
  naspelen kan sinds les 9.
- `certificaat lees` (of `certificaat x509`) — internet
  les 12: een echt X.509-certificaat lezen. Het
  certificaat is ASN.1/DER: dozen in dozen, elk met een
  soort (tag), een lengte en inhoud. Alissa leest een
  ingebouwd oefencertificaat voor coldmania.be (512
  bytes, EC P-256-sleutel, getekend door de oefen-CA
  'Alissa Oefen-CA') en toont naam, extra DNS-namen
  (subjectAltName), uitgever, geldigheid, serienummer,
  handtekening-algoritme (ECDSA met SHA-256), openbare
  sleutel en SHA-256-vingerafdruk. Kapotte of afgeknotte
  data wordt geweigerd (zelftest). Eerlijk: alleen lezen
  bewijst niks; de ECDSA-handtekening controleren kan
  sinds les 13 met `ecdsa` en de vertrouwensketen tot
  een vertrouwde root volgen sinds les 14 met `keten`.
- `ecdsa` (of `p256`, `certificaat controleer`) —
  internet les 13: ECDSA P-256-handtekening echt
  controleren. Rekenen modulo het P-256-priemgetal en
  modulo de orde van de kromme gebeurt met
  Montgomery-vermenigvuldiging; punten optellen en
  verdubbelen in Jacobiaanse coordinaten. De zelftest
  controleert de testvector uit RFC 6979 bijlage A.2.5
  (bericht `sample`, SHA-256) en dat een omgedraaid bit
  in `s` geweigerd wordt. Daarna controleert Alissa de
  handtekening op het oefencertificaat voor
  coldmania.be met de ingebouwde openbare sleutel van
  de oefen-CA 'Alissa Oefen-CA': die klopt. Een stiekem
  veranderde letter in de getekende inhoud wordt
  geweigerd. Eerlijk: de hele keten volgen tot een
  vertrouwde root, met naam en datum, kan sinds
  les 14 met `keten`, en TLS CertificateVerify
  nakijken in `veilig` kan sinds les 15.
- `keten` (of `vertrouwensketen`, `certificaat keten`) —
  internet les 14: de vertrouwensketen controleren.
  Alissa volgt een ingebouwde oefenketen voor
  coldmania.be stap voor stap: site -> tussen-CA
  ('Alissa Tussen-CA') -> vertrouwde root ('Alissa
  Vertrouwde Root'). Ze controleert echt elke
  ECDSA-handtekening met de openbare sleutel van de
  uitgever erboven, dat de uitgever-naam klopt met de
  naam erboven, dat tussen-CA en root echt CA mogen
  zijn (basicConstraints) en de site niet, de
  site-naam in subjectAltName (coldmania.be en
  www.coldmania.be; een sterretje zoals
  `*.voorbeeld.be` past op 1 stuk ervoor) en de
  geldigheid van alle drie tegen de klok van de
  computer. De root is alleen vertrouwd omdat zijn
  SHA-256-vingerafdruk ingebouwd staat, zoals een
  browser een lijst vertrouwde roots heeft; zijn
  zelf-handtekening wordt ook gecontroleerd. Tests
  die moeten mislukken staan erbij: een foute naam
  (voorbeeld.be) wordt geweigerd, verlopen op
  01-01-2029 wordt geweigerd en de tussen-CA
  overslaan (site rechtstreeks met de root-sleutel
  controleren) wordt geweigerd. Eerlijk: dit is een
  oefenketen met 1 ingebouwde root. Sinds les 15
  controleert Alissa deze keten echt in `veilig`,
  met CertificateVerify. Echte sites vragen nog
  een hele root-lijst en controle op ingetrokken
  certificaten.
- `handshake` (of `x25519`) — internet les 9: echte
  sleutelafspraak met X25519 (Curve25519, modulo
  2^255-19, zelftest tegen de testvector uit RFC 7748:
  `c3da5537...8552`) en een hele TLS-handshake
  nagespeeld met Alissa als site coldmania.be:
  ClientHello, ServerHello met oefencertificaat,
  sleutel afspreken met X25519, sessiesleutels afleiden
  met SHA-256 en versleuteld praten met
  ChaCha20-Poly1305. Alissa praat hier licht Vlaams
  ('plezant dat ge er zijt', 'seffens'); de commando's
  zelf blijven dezelfde. De sessiesleutel van de
  handshake staat daarna klaar voor `geheim` en
  `bewaak`. Eerlijk: nog geen echte verbinding met
  coldmania.be; het oefencertificaat in deze oefening
  wordt hier nog niet gecontroleerd (handtekeningen
  controleren kan sinds les 10 wel, X.509 lezen sinds
  les 12 en ECDSA controleren sinds les 13) en de
  berichten gaan nog niet echt over TCP.
- `handtekening` (of `ed25519`) — internet les 10:
  echte digitale handtekeningen met Ed25519
  (RFC 8032, met SHA-512). Alissa maakt een vers
  sleutelpaar, tekent een bericht met haar geheime
  sleutel (`handtekening hallo geert` tekent je eigen
  tekst, zonder tekst een standaardbericht) en
  controleert het daarna met alleen haar openbare
  sleutel: dat klopt. Daarna verandert ze stiekem een
  letter en controleert opnieuw: geweigerd, knoeien
  valt meteen op. Zo controleert een browser ook een
  certificaat: de vertrouwde uitgever tekent de naam
  en de openbare sleutel van de site, en de browser
  controleert die handtekening met de sleutel van de
  uitgever die hij al kent. De zelftest controleert
  Ed25519 tegen test 1 uit RFC 8032 (leeg bericht,
  openbare sleutel `d75a9801...f707511a`, handtekening
  `e5564300...438e7a100b`) en dat een omgedraaid bit
  in de handtekening geweigerd wordt. Eerlijk: het
  algoritme is echt, maar site-certificaten gebruiken
  meestal ECDSA of RSA in X.509-formaat; dat lezen kan
  sinds les 12 (`certificaat lees`) en ECDSA
  controleren sinds les 13 (`ecdsa`). De handshake echt
  over TCP versturen kan sinds les 11 (`veilig`).
- `veilig coldmania.be` — internet les 11 en 15: de
  TLS-handshake echt over TCP, met certificaat-
  controle. ClientHello met een
  X25519 key share, ServerHello terug, sleutels
  afleiden met HKDF (HMAC-SHA256) zoals TLS 1.3:
  eerst handshake-sleutels, daarna
  applicatie-sleutels, elk met eigen sleutel en IV.
  Het Finished-bericht van de server wordt
  gecontroleerd, ons Finished gaat versleuteld terug,
  en daarna gaat het HTTP-verzoek versleuteld over de
  lijn en komt het antwoord versleuteld terug
  (ChaCha20-Poly1305 op elk TLS-record, volgnummer in
  de nonce, record-kop als openlijke data). De pagina
  verschijnt in het Netscape-achtige venster met
  `https://` in de adresbalk. Zonder adres probeert
  hij coldmania.be op poort 443; een pad en poort mag
  ook (`veilig example.com/pad`). Sinds les 15
  controleert Alissa in `veilig` het certificaat
  echt: de keten uit het Certificate-bericht
  (site -> tussen-CA -> root) tot haar ingebouwde
  vertrouwde root van les 14, elke ECDSA-
  handtekening en uitgever-naam, CA-rechten, de
  gevraagde naam in subjectAltName, de geldigheid
  (datum) van elk certificaat en daarna
  CertificateVerify: de handtekening van de server
  over de handshake, met de sleutel uit het
  certificaat. Klopt iets niet, dan weigert ze met
  een duidelijke melding en een TLS-alert
  (bad_certificate) en praat ze niet verder; een
  server zonder certificaat wordt ook geweigerd.
  Handshake-berichten mogen over records verdeeld
  of samen in een record zitten. Eerlijk: alleen
  ECDSA P-256-ketens tot die ene ingebouwde
  oefen-root. Echte sites vragen een hele
  root-lijst, RSA/Ed25519, controle op ingetrokken
  certificaten en grotere records; dat moet nog,
  dus de echte coldmania.be opent nog niet.
  Getest in QEMU tegen een lokale test-peer die
  dezelfde TLS 1.3-achtige handshake doet met de
  oefenketen van les 14 (leaf + tussen-CA + root)
  en CertificateVerify, verdeeld over twee
  versleutelde records midden in het certificaat:
  goed scenario opent de pagina in het
  Netscape-venster, foute naam (`veilig
  voorbeeld.be` met het coldmania-certificaat)
  wordt geweigerd, en een geknoeide
  CertificateVerify wordt geweigerd; de peer zag
  beide keren de alert en controleerde ons
  Finished en het versleutelde GET-verzoek.
  Regressie: `help` en `hallo`.
- `agenda` — afspraken tonen; `agenda tandarts om 10 uur`
  zet een afspraak in je agenda (tijdens de sessie)
- `koop melk` — iets op de boodschappenlijst zetten
- `boodschappen` — je boodschappenlijst tonen
- `gekocht 1` — boodschap afvinken
- `map documenten` — nieuwe map maken; `mappen` toont je
  mappen (met `*` bij de map waar je nu bent)
- `ga documenten` — naar een map gaan; `ga terug` brengt je
  terug naar de startmap; `waar` toont in welke map je bent
- `bestand brief Hallo Geert!` — bestand bewaren in de
  huidige map (bestaat het al, dan wordt het bijgewerkt)
- `bestanden` — bestanden in de huidige map tonen
- `lees brief` — inhoud van een bestand tonen
- `wis bestand brief` — bestand verwijderen (`wis` alleen
  maakt nog steeds het scherm leeg)

  Mappen en bestanden staan in het geheugen en worden met
  `bewaar` ook op schijf gezet (zie hieronder).
- `slot 1234` — scherm vergrendelen met een zelfgekozen
  code; daarna moet je de code intypen om te ontgrendelen.
  `slot` alleen vergrendelt opnieuw, `slot wis` haalt het
  slot weg. Dit is speelgoed-beveiliging tijdens de sessie,
  geen echte beveiliging; de code wordt bewust niet op
  schijf bewaard en is na herstart weg.
- `bewaar` — instellingen, notitie, taken, agenda,
  boodschappen, mappen, bestanden, je gewichten,
  je calorieen, je waterdagen, je slaapdagen, je
  bloeddrukmetingen, je routine van vandaag, je
  plantendagen, je sport, je aquariummetingen, je
  herinneringen, je stappendagen en je tekening uit de
  Teken-app op schijf zetten
  (ATA PIO, vaste plek in de schijfimage). Bij het
  opstarten leest Alissa alles vanzelf terug en slaat ze
  de setup over; ook `herstart` bewaart eerst automatisch.
  Eerlijk: dit werkt met de QEMU-schijfimage (IDE/ATA).
  Op een echte usb-stick schrijven kan nog niet, daarvoor
  is later een usb-driver nodig. Opnieuw bouwen (`make`)
  maakt een nieuwe, lege image. De slotcode wordt bewust
  niet op schijf bewaard.
- `herstart` — eerst bewaren, dan opnieuw opstarten
- `wis` — scherm leegmaken
- `hallo` — zeg hallo tegen de assistent
- `grap` — de assistent vertelt een grap

Backspace werkt om te corrigeren. Cijfers typ je met Shift op de
bovenste rij (AZERTY) of met het numeriek toetsenbord.

## Volgende stappen

- [x] Shift-toets, hoofdletters en cijfers op het toetsenbord
- [x] Een echte shell met commando's (`help`, `over`, `wis`, ...)
- [x] Internet les 1: netwerkkaart herkennen (RTL8139/e1000, MAC)
- [x] Internet les 2: pakketten sturen/ontvangen + DHCP (IP-adres)
- [x] Internet les 3: ARP en DNS (namen opzoeken)
- [x] Internet les 4: TCP en een simpele browser
  (Netscape-stijl, alleen http)
- [x] Internet les 5: versleuteling-oefening + SHA-256
- [x] Internet les 6: toevalsgetallen + sleutel
  afspreken (Diffie-Hellman-oefening)
- [x] Internet les 7: echte versleuteling met ChaCha20
- [x] Internet les 8: bewaking met Poly1305 +
  certificaten-uitleg
- [x] Internet les 9: X25519 + TLS-handshake naspelen
- [x] Internet les 10: handtekeningen met Ed25519
- [x] Internet les 11: TLS-handshake echt over TCP (`veilig`)
- [x] Internet les 12: X.509-certificaat lezen (`certificaat lees`)
- [x] Internet les 13: ECDSA P-256-handtekening controleren (`ecdsa`)
- [x] Internet les 14: vertrouwensketen controleren (`keten`)
- [x] Internet les 15: certificaatcontrole in `veilig`
  (keten, naam, datum, CertificateVerify)
- [ ] Echte root-lijst en RSA, zodat coldmania.be
  echt open kan
- [x] Grafisch scherm eerste stap: Coldmania-logo in
  echte pixels (`logo`, 640x480 framebuffer)
- [x] Grafisch bureaublad eerste stap: vensters en dock
  in echte pixels (`grafisch`, 640x480)
- [x] Muisdriver: PS/2-cursor in het grafische
  bureaublad (`grafisch` of `muis`)
- [x] Apps openen met muisklik: klik op dock/kaart
  opent app-venster, rode knop sluit, dock wisselt
- [x] Vensters slepen aan de titelbalk en typen in
  de grafische Notities-app (AZERTY, Backspace wist)
- [x] Taken-app grafisch bedienen: klik vinkt af,
  typ + Enter zet een nieuwe taak in de lijst
- [x] Agenda-app grafisch bedienen: typ een afspraak
  + Enter in Kalender/Agenda, zelfde agenda als tekst
- [x] Boodschappen-app grafisch bedienen: klik vinkt
  gekocht af, typ + Enter zet een nieuwe boodschap
- [x] Bestanden-app grafisch bedienen: klik op een map
  om te openen en op een bestand om te lezen
- [x] Instellingen-app grafisch bedienen: klik GEERT
  in de menubalk, klik een rij om te wijzigen
- [x] Spel-app grafisch bedienen: klik een getal
  van 1 tot 10, Alissa zegt hoger of lager
- [x] Muziek-app grafisch bedienen: klik een
  liedje en Alissa speelt het (PC-speaker)
- [x] Rekenmachine-app grafisch bedienen: klik
  cijfers en + - x / = in het dock (REKEN)
- [x] Klok-app grafisch bedienen: analoge klok
  die live meeloopt + stopwatch START/STOP/RESET
- [x] Teken-app grafisch bedienen: kleur kiezen,
  slepen met muisknop ingedrukt, WIS maakt leeg,
  `bewaar` neemt de tekening mee op schijf
- [x] Kalender-app grafisch bedienen: < en > om
  door maanden te bladeren, VANDAAG springt terug,
  klik een dag om die te kiezen (groen)
- [x] Alissa-chat grafisch: klik op Hallo (of typ
  `alissa`), typ een vraag of klik een woord en
  Alissa antwoordt (tijd, datum, taken, grap...)
- [x] Gewicht bijhouden: `gewicht 91,1` noteert met
  datum, `gewichten` toont lijst met balkjes en nog
  te gaan tot doel 85,0 kg, `bewaar` zet ze op schijf
- [x] Gewicht-app grafisch: `grafiek` toont staven per
  meting met rode doellijn op 85,0 kg, typ onderaan
  een nieuwe meting; oude metingen invoeren kan met
  `gewicht 94,3 03-09-2026`, lijst blijft gesorteerd
- [x] Calorieen bijhouden: `calorie 350 ontbijt`
  noteert met datum, `calorieen` toont totaal van
  vandaag en nog over tot budget 1.400 kcal,
  `bewaar` zet ze op schijf
- [x] Dagoverzicht: `vandaag` (of `dagoverzicht`) toont
  datum, laatste gewicht, calorieen van vandaag, open
  taken, agenda, boodschappen en je notitie in een
  oogopslag; Alissa kent in de chat ook "vandaag"
- [x] Weekoverzicht: `week` (of `weekoverzicht`) toont
  de laatste 7 dagen met calorieen per dag, gewicht
  per meting, gemiddelde en gewichtsverschil;
  Alissa kent in de chat ook "week"
- [x] Water bijhouden (nieuwe reeks les 1 van 20):
  `drink` noteert een glas (250 ml), `water 2` twee
  glazen, `water` toont vandaag met balkje en nog
  te gaan tot doel 8 glazen (2 liter), dagoverzicht
  toont het mee en `bewaar` zet het op schijf
- [x] Slaap bijhouden (nieuwe reeks les 2 van 20):
  `slaap 23u30 7u00` rekent de duur zelf uit (ook
  over middernacht), `slaap 7,5` of `slaap 450 min`
  kan ook, oude nachten met datum erbij, `slaap`
  toont de laatste 7 nachten met gemiddelde en
  doel 8 uur, dag- en weekoverzicht tonen het mee
  en `bewaar` zet het op schijf
- [x] Bloeddruk bijhouden (nieuwe reeks les 3 van 20):
  `bloeddruk 131 79 76` noteert boven/onder en pols
  met datum (`131/79` kan ook, oude metingen met
  datum erbij), `bloeddruk` toont de laatste 7
  metingen met gemiddelde, dag- en weekoverzicht
  tonen het mee en `bewaar` zet het op schijf
- [x] Routine afvinken (nieuwe reeks les 4 van 20):
  `routine` toont de checklist van vandaag
  (ochtend, supplementen, avond), `routine klaar 1`
  vinkt af en nog eens zet weer open, elke nieuwe
  dag begint opnieuw, dagoverzicht toont het mee
  en `bewaar` zet het op schijf
- [x] Planten water geven (nieuwe reeks les 5 van 20):
  `plant water` noteert vandaag (oude keer met
  datum erbij kan ook), `planten` toont de laatste
  keren en hoeveel dagen geleden, met richtlijn om
  de 7 dagen controleren, dagoverzicht toont het
  mee en `bewaar` zet het op schijf
- [x] Sport bijhouden (nieuwe reeks les 6 van 20):
  `sport 20 roeien` noteert minuten (oude keer met
  datum erbij kan ook, `roei 20` kan ook), `sport`
  toont de laatste keren en het totaal van de
  laatste 7 dagen tegen het weekdoel van 150
  minuten, dag- en weekoverzicht tonen het mee en
  `bewaar` zet het op schijf
- [x] Aquarium bijhouden (nieuwe reeks les 7 van 20):
  `aquarium 23,1` noteert de watertemperatuur
  (oude meting met datum erbij kan ook), `aquarium`
  toont de laatste metingen en het gemiddelde
  tegen de richtlijn van rond 23,0 graden, dag- en
  weekoverzicht tonen het mee en `bewaar` zet het
  op schijf
- [x] Herinneringen met datum (nieuwe reeks les 8 van 20):
  `herinnering morgen planten water` of met echte
  datum (`herinnering 20-12-2026 tandarts`),
  `herinneringen` toont de gesorteerde lijst met
  vandaag/morgen/te laat, `herinnering klaar 1`
  haalt er een weg, dag- en weekoverzicht tonen
  ze mee en `bewaar` zet ze op schijf
- [x] Stappen bijhouden (nieuwe reeks les 9 van 20):
  `stappen 6500` noteert het dagtotaal (oude dag
  met datum erbij kan ook, dezelfde dag werkt bij),
  `stappen` toont de laatste dagen met balkje
  tegen het dagdoel van 8.000 en het weekgemiddelde,
  dag- en weekoverzicht tonen het mee en `bewaar`
  zet het op schijf
- [x] Zoeken in alles (nieuwe reeks les 10 van 20):
  `vind melk` (of `zoeken melk`) zoekt in notitie,
  taken, agenda, boodschappen, herinneringen,
  mappen, bestanden (naam en inhoud), calorieen en
  sport, zonder hoofdlettergevoeligheid en ook op
  een stuk van een woord; de eerste 12 resultaten
  worden getoond. In de Alissa-chat kent ze ook
  "vind melk" en "zoek melk"
- [x] Commando-geschiedenis (nieuwe reeks les 11
  van 20): pijltje omhoog/omlaag bladert door de
  laatste 20 commando's aan de prompt (concept
  komt terug bij omlaag), `geschiedenis` toont de
  genummerde lijst, `!!`/`!3`/`!vind` herhalen een
  commando en `geschiedenis wis` maakt leeg;
  alleen in het geheugen, slotcode nooit erin en
  `bewaar` zet het niet op schijf
- [x] Tab-aanvulling (nieuwe reeks les 12 van 20):
  typ een paar letters van een commando en druk op
  Tab; een enkel passend commando wordt helemaal
  aangevuld met een spatie erachter, bij meer
  mogelijkheden vult Alissa aan tot het gemeen-
  schappelijke stuk en toont nog eens Tab de
  mogelijkheden, waarna je regel weer aan de
  prompt staat; hoofdletters maken niet uit en
  alleen het eerste woord wordt aangevuld
- [x] Eigen snelcommando's (nieuwe reeks les 13
  van 20): `snel ochtend = vandaag` maakt een
  eigen commando (extra tekst erachter mag ook),
  `snel` toont de lijst, `snel wis <naam>` wist
  er een, bestaande commando's overschrijven kan
  niet, Tab vult ze mee aan en `bewaar` zet ze
  op schijf
- [x] Aandelen en dividend (nieuwe reeks les 14
  van 20): `aandeel proximus 5862 0,30` noteert
  een positie (koers erbij kan ook, dan rekent
  Alissa de waarde uit; dezelfde naam opnieuw
  werkt bij), `aandelen` toont de lijst met
  bruto en netto dividend per jaar (netto na
  30% Belgische dividendbelasting) en het
  gemiddelde per maand, `aandeel wis <naam>`
  wist er een, Alissa kent in de chat ook
  "dividend", `vind` zoekt erin en `bewaar`
  zet het op schijf. Alissa koopt of verkoopt
  niets en verwacht dividend is geen garantie
- [x] Mooier grafisch bureaublad + maandkosten
  (nieuwe reeks les 15 van 20): het grafische
  bureaublad (`grafisch`) ziet er veel meer uit
  als een iMac: kleurrijke achtergrond met gloed,
  lichte menubalk met het echte Coldmania-logo
  (dik zwart hexagram met klavertjevier), datum
  in een pill, groot Hallo met schaduw, kaarten
  en app-vensters met ronde hoeken, zachte
  schaduw, kleurverloop in de titelbalk en
  stoplichtknoppen met glans, en een frosted
  dock met ronde iconen met glans en stipjes
  eronder. Alle klikzones en apps werken zoals
  voorheen. Daarnaast maandkosten: `kost internet 49,99` noteert
  een vaste kost per maand (jaarkost kan ook,
  `kost verzekering 600 jaar`, Alissa rekent om
  naar per maand; dezelfde naam opnieuw werkt
  bij), `kosten` toont de lijst met het totaal
  per maand en per jaar en de grootste kost, en
  als er aandelen genoteerd staan hoeveel van je
  maandkosten je verwachte netto dividend per
  maand dekt, `kost wis <naam>` wist er een,
  Alissa kent in de chat ook "kosten", `vind`
  zoekt erin en `bewaar` zet het op schijf.
  Alissa betaalt niets en verwacht dividend is
  geen garantie
- [x] Programma's starten / Launchpad (nieuwe
  reeks les 16 van 20): klik PROGRAMMA'S in de
  menubalk van het grafische bureaublad (of typ
  `programma's`) en alle 16 programma's staan als
  grote kleurrijke iconen in beeld, zoals op een
  iMac, met het echte Coldmania-logo erbij.
  Klikken start het programma in zijn eigen
  venster; Esc of buiten klikken gaat terug naar
  het bureaublad. In tekst toont `programma` de
  lijst en start `start reken` een programma
  meteen (bijnamen zoals `start chat` en
  `start grafiek` kunnen ook). Dit is de eerste
  stap richting programma's draaien: eerst de
  ingebouwde programma's netjes starten, later
  losse programma's van schijf
- [x] Mission Control / programma's draaien
  (nieuwe reeks les 17 van 20): programma's
  blijven draaien als je hun venster minimaliseert
  met de gele stoplichtknop; de rode knop stopt
  een programma echt. In het dock staat een helder
  groen stipje onder draaiende programma's en in
  het Launchpad een groene stip op hun icoon.
  Klik MISSIE in de menubalk (of typ `missie`) en
  alle draaiende programma's staan als kleine
  vensters naast elkaar, zoals Mission Control op
  een iMac; klikken wisselt ernaartoe, Esc of
  buiten klikken gaat terug naar het bureaublad.
  In tekst toont `draait` de lijst van draaiende
  programma's en stopt `stop reken` er een
  (`stop alles` stopt ze allemaal). Zo leert Geert
  programma's draaien en beheren; losse
  programma's van schijf komen later
- [x] Spotlight + eigen programma's draaien
  (nieuwe reeks les 18 van 20): klik ZOEK in de
  menubalk van het grafische bureaublad (of typ
  `spotlight`) en er komt een zoekvenster zoals op
  een iMac over het bureaublad, met donkere
  achtergrond, frosted venster, zoekpil en
  resultaten met iconen. Typ een stukje van een
  naam (AZERTY), pijltje omhoog/omlaag kiest,
  Enter of klikken start, Esc of buiten klikken
  sluit. Spotlight vindt de ingebouwde programma's
  (met DRAAIT-badge als ze al draaien) en je eigen
  programma's. Eigen programma maken kan in tekst:
  `maak programma ochtend zeg Goeiemorgen; vandaag`
  bewaart de commando's (puntkomma ertussen) als
  bestand `ochtend.programma` in de huidige map;
  `draai ochtend` (of `start ochtend`, of kiezen
  in Spotlight) voert ze regel voor regel uit en
  toont elke regel, `eigenprogrammas` toont de
  lijst en `bewaar` zet ze mee op schijf, zodat ze
  na herstart terugkomen. Veiligheid: geen slot,
  herstart, grafisch, netwerk of interactief
  commando in een eigen programma, en maximaal
  2 diep opnieuw draaien. Eerlijk: eigen
  programma's zijn reeksen commando's die Alissa
  uitvoert, nog geen losse machinecode zoals echte
  programma's op een iMac
- [x] Activiteitenmonitor (nieuwe reeks les 19
  van 20): klik MONITOR in de menubalk van het
  grafische bureaublad (of typ `monitor`,
  `activiteit` of `taakbeheer`) en er komt een
  frosted venster zoals op een iMac over het
  bureaublad, met het echte Coldmania-logo,
  samenvattingskaarten (draait nu, eigen
  programma's, laatst gestart) en een rij per
  draaiend programma met icoon, hoe vaak het deze
  sessie gestart is en knoppen WISSEL en STOP.
  Klik een rij om naar dat programma te wisselen,
  STOP stopt er een (de monitor blijft open) en
  STOP ALLES stopt ze allemaal; Esc of buiten
  klikken gaat terug naar het bureaublad. Onderaan
  staan je eigen programma's. Eerlijk: alleen
  echte gegevens van Geert, geen verzonnen CPU-
  of geheugencijfers
- [x] Programmawinkel (nieuwe reeks les 20 van
  20): klik WINKEL in de menubalk van het
  grafische bureaublad (of typ `winkel`) en er
  komt een mooie winkel zoals op een iMac over
  het bureaublad, met het echte Coldmania-logo
  en een kaart per programma: ochtend, avond,
  gezondheid, planten, geld en focus. INSTALLEER
  zet een echt eigen programma neer (bestand met
  .programma erachter, zoals les 18), DRAAI voert
  het uit in tekst en VERWIJDER haalt het weer
  weg; Esc of buiten klikken gaat terug naar het
  bureaublad. Spotlight vindt geinstalleerde
  programma's ook en `bewaar` zet ze op schijf,
  zodat ze na herstart terugkomen. In tekst kan
  het ook: `winkel lijst` toont de catalogus,
  `installeer ochtend` installeert, `draai
  ochtend` draait en `verwijder ochtend` haalt
  het weg. Een eigen programma met dezelfde
  naam maar andere regels blijft staan.
  Eerlijk: dit zijn programma's van commando's
  die Alissa uitvoert, nog geen losse machinecode
  uit een echte App Store. Hiermee is de nieuwe
  reeks van 20 lessen voltooid
- [x] Mijn programma's / bibliotheek (nieuwe
  reeks les 1 van 10): klik MIJN APPS in de
  menubalk van het grafische bureaublad (of typ
  `bibliotheek` of `mijnapps`) en al je eigen en
  geinstalleerde programma's staan als kleurrijke
  kaarten bij elkaar in een frosted venster met
  het echte Coldmania-logo en een regenboogstrip,
  met erboven hoeveel er van jou zijn, hoeveel uit
  de winkel en hoeveel er nu draaien. Per kaart
  zie je of het programma zelf gemaakt is of uit
  de Programmawinkel komt; DRAAI voert het uit in
  tekst en WIS haalt het weg. Is er nog niks, dan
  wijst Alissa je met een knop naar de winkel.
  `bibliotheek lijst` toont de lijst in tekst en
  `bewaar` zet alles op schijf. Eerlijk: nog
  steeds reeksen commando's die Alissa uitvoert,
  geen losse machinecode
- [x] Alissa Studio + variabelen en herhalen
  (nieuwe reeks les 2 van 10): klik STUDIO in de
  menubalk (of typ `studio`, of klik een kaart in
  Mijn programma's) en je programma staat regel
  voor regel in een donker codevenster in een
  frosted venster met het echte Coldmania-logo en
  regenboogstrip, zoals op een iMac. Links kies je
  een programma, DRAAI voert het uit in tekst,
  VOORBEELD maakt het programma `groet` en TERUG
  gaat naar Mijn programma's. Nieuw in programma's:
  variabelen met `zet naam = Geert` en daarna
  `zeg Hallo $naam` (`variabelen` toont ze, `zet
  wis naam` wist er een, maximaal 8, alleen deze
  sessie) en herhalen met `herhaal 3 zeg Hoera`
  (1 tot 10 keer, geen verboden commando of
  opnieuw herhaal erin). `studio voorbeeld` maakt
  groet ook in tekst en `bewaar` zet het op schijf,
  zodat het na herstart terugkomt. Eerlijk: nog
  steeds reeksen commando's die Alissa uitvoert,
  geen losse machinecode
- [x] Groot venster + meer ruimte voor programma's
  (nieuwe reeks les 3 van 10): klik de groene
  stoplichtknop links boven in een
  programma-venster en het wordt groot, bijna het
  hele bureaublad zoals op een iMac; nog eens
  klikken zet het terug op de oude plek en maat.
  In tekst start `groot reken` een programma meteen
  groot en `groot` legt het uit. Rood sluit nog
  altijd echt en geel minimaliseert (blijft
  draaien). Coldcore kreeg ook meer ruimte: de
  bootloader laadt nu tot 448 KiB kernel (was
  384 KiB), de stapel staat hoger in het geheugen
  en onnodige unwind-tabellen worden niet meer
  meegebouwd, zodat er plaats blijft voor grotere
  programma's in de volgende lessen. Eerlijk: de
  programma's zelf zijn nog steeds ingebouwd of
  reeksen commando's die Alissa uitvoert, geen
  losse machinecode
- [x] Bedieningspaneel (nieuwe reeks les 4 van 10):
  klik op de datum/klok rechts boven in de
  menubalk van het grafische bureaublad (of typ
  `centrum`) en er schuift een frosted paneel
  rechts over het bureaublad, zoals op een iMac,
  met het echte Coldmania-logo en een
  regenboogstrip. Kleur, muziek, grapjes en stem
  zijn schakelaars: klikken klapt ze om (kleur
  gaat naar de volgende). Dat zijn dezelfde
  instellingen als in de setup, dus `bewaar`
  neemt ze mee op schijf en na herstart staan ze
  er nog. Bovenaan zie je hoeveel programma's er
  draaien en hoeveel eigen programma's je hebt.
  Onderaan start je met een klik meteen Reken,
  Taken, Kalender of Alissa. Esc of buiten het
  paneel klikken sluit het weer. In tekst toont
  `centrum lijst` je keuzes. Eerlijk: de
  programma's zelf zijn nog steeds ingebouwd of
  reeksen commando's die Alissa uitvoert, geen
  losse machinecode
- [x] Achtergrond kiezen + woord meegeven aan je
  programma (nieuwe reeks les 5 van 10): het
  grafische bureaublad heeft nu vier achtergronden
  zoals op een iMac: oceaan, zonsondergang, bos en
  metal (zwart met rode gloed, past bij het echte
  Coldmania-logo). Kiezen kan met de nieuwe
  ACHTERGROND-rij in het Bedieningspaneel (klik de
  klok rechts boven) of in tekst met bijvoorbeeld
  `achtergrond zonsondergang`; `achtergrond` toont
  de lijst en `achtergrond volgende` wisselt.
  `bewaar` zet de keuze op schijf, zodat hij na
  herstart blijft staan. Eigen programma's kunnen
  de achtergrond ook zetten en krijgen nu een
  meegegeven woord: `draai groet Alissa` vult $1
  in het programma, bijvoorbeeld
  `maak programma groet zeg Hallo $1`. Eerlijk:
  de programma's zelf zijn nog steeds ingebouwd of
  reeksen commando's die Alissa uitvoert, geen
  losse machinecode
- [x] Programma's leren kiezen met als/anders
  (nieuwe reeks les 6 van 10): een eigen programma
  kan nu zelf kiezen, zoals echte programma's.
  `maak programma keuze als $1 = ja zeg Goed zo;
  anders zeg Jammer` en daarna `draai keuze ja`
  zegt Goed zo, `draai keuze nee` zegt Jammer.
  Hoofdletters tellen niet, los in tekst kan
  `als ja = ja zeg Goed` ook, en `anders` zonder
  als-regel ervoor legt Alissa netjes uit. Geen
  verboden commando en geen opnieuw als/anders/
  herhaal erin. Alissa Studio toont het groter:
  VARIABELEN, HERHAAL EN ALS in de kop en
  ALS $1 = JA ZEG GOED - ANDERS ZEG JAMMER
  onderaan, met het echte Coldmania-logo.
  `help`, Tab-aanvulling en Alissa-chat kennen
  als/anders en `bewaar` zet het programma op
  schijf. Eerlijk: de programma's zelf zijn nog
  steeds ingebouwd of reeksen commando's die
  Alissa uitvoert, geen losse machinecode
- [x] Programma's leren rekenen en groter/kleiner
  kiezen (nieuwe reeks les 7 van 10): een eigen
  programma kan nu zelf rekenen, zoals echte
  programma's. `zet score = 5 + 3` rekent Alissa
  meteen uit (score = 8) en `zet score = $score + 1`
  telt er een bij, dus een teller kan ook. Hele
  getallen met + - * x /; delen door nul en te
  grote getallen weigert ze netjes, tekst blijft
  gewoon tekst (`zet naam = Geert`). Kiezen kan
  nu ook met groter/kleiner: `als $score > 5 zeg
  Goed; anders zeg Jammer`, ook <, >= en <= of
  groter/kleiner dan; met woorden in plaats van
  getallen legt Alissa het netjes uit. De toets
  naast de W op AZERTY België typt nu ook echt
  < en met shift >. Alissa Studio toont het
  groter: VARIABELEN, HERHAAL, ALS EN REKENEN in
  de kop en ZET SCORE = 5 + 3 - ALS $SCORE > 5
  ZEG GOED onderaan, met het echte
  Coldmania-logo. `help`, grafische Help en
  Alissa-chat kennen rekenen/groter en `bewaar`
  zet het programma op schijf. Eerlijk: de
  programma's zelf zijn nog steeds ingebouwd of
  reeksen commando's die Alissa uitvoert, geen
  losse machinecode
- [x] Programma's leren iets vragen (nieuwe reeks
  les 8 van 10): een eigen programma kan nu iets
  vragen en met het antwoord verder werken, zoals
  echte programma's. `maak programma groet2 vraag
  naam Hoe heet je?; zeg Hallo $naam` en daarna
  `draai groet2`: Alissa stelt de vraag, jij typt
  het antwoord en $naam is dat antwoord. Los in
  tekst kan het ook (`vraag naam Hoe heet je?`).
  Leeg antwoord onthoudt niks, een | of ; in het
  antwoord weigert ze netjes. Alissa Studio toont
  het groter: VARIABELEN, HERHAAL, ALS, REKENEN EN
  VRAAG in de kop en VRAAG NAAM HOE HEET JE? - ZEG
  HALLO $NAAM onderaan, met het echte
  Coldmania-logo. `help`, Tab-aanvulling en
  Alissa-chat kennen vraag en `bewaar` zet het
  programma op schijf. Eerlijk: de programma's
  zelf zijn nog steeds ingebouwd of reeksen
  commando's die Alissa uitvoert, geen losse
  machinecode
- [x] Programma's leren doorgaan met zolang +
  kleurrijke Studio-regels (nieuwe reeks les 9
  van 10): een eigen programma kan nu doorgaan
  zolang iets klopt, zoals echte programma's.
  `maak programma tel zet sc = 0; zolang
  $sc < 3 zet sc = $sc + 1; zeg Klaar: $sc`
  en daarna `draai tel`: sc wordt
  1, 2 en 3. Los in tekst kan het ook
  (`zolang $score < 3 zet score = $score + 1`).
  Ook =, >, >= en <= kunnen, of groter/kleiner
  dan; met woorden in plaats van getallen legt
  Alissa het netjes uit. Maximaal 10 keer,
  daarna stopt Alissa en zegt ze dat, zodat een
  programma nooit eindeloos blijft draaien.
  Geen verboden commando en geen opnieuw
  zolang/herhaal/als/anders erin. In Alissa
  Studio heeft elke soort regel nu een eigen
  kleur, zoals in echte codeprogramma's: zet
  blauw, zeg groen, herhaal oranje, als/anders
  paars, vraag roze en zolang geel, met het
  echte Coldmania-logo. `help`, Tab-aanvulling,
  grafische Help en Alissa-chat kennen zolang
  en `bewaar` zet het programma op schijf.
  Eerlijk: de programma's zelf zijn nog steeds
  ingebouwd of reeksen commando's die Alissa
  uitvoert, geen losse machinecode
- [x] Programma's draaien elkaar (nieuwe reeks
  les 10 van 10, reeks voltooid): een eigen
  programma kan nu een ander programma draaien,
  zoals echte programma's. `maak programma groet
  zeg Hallo $1`, daarna `maak programma feest
  zeg Start; draai groet Alissa; zeg Klaar` en
  `draai feest`: groet draait erin mee, met het
  woord als $1. Tot 3 programma's in elkaar;
  een kring (jezelf opnieuw draaien, ook via
  een ander programma) stopt Alissa netjes,
  zodat niks eindeloos blijft draaien. In
  Alissa Studio is een draai-regel nu cyaan,
  met DRAAI in de kop en PROGRAMMA'S DRAAIEN
  ELKAAR onderaan, met het echte
  Coldmania-logo. `help`, grafische Help en
  Alissa-chat kennen elkaar draaien en
  `bewaar` zet de programma's op schijf.
  Eerlijk: de programma's zelf zijn nog steeds
  ingebouwd of reeksen commando's die Alissa
  uitvoert, geen losse machinecode
- [x] Snelkoppelingen op het bureaublad (nieuwe
  reeks les 1 van 10): met `vast ochtend` zet je
  een eigen programma linksboven op het grafische
  bureaublad, als kleurrijk icoon met een wit
  prikkertje, zoals op een iMac. Klikken draait
  het meteen. Maximaal vier; `vast` toont de
  lijst, `vast wis ochtend` haalt er een weg en
  `bewaar` zet de snelkoppelingen mee op schijf,
  zodat ze na herstart terugkomen. Een
  snelkoppeling naar een gewist programma
  verdwijnt netjes uit beeld. `help`, grafische
  Help en Alissa-chat kennen vast/snelkoppeling.
  Eerlijk: de programma's zelf zijn nog steeds
  ingebouwd of reeksen commando's die Alissa
  uitvoert, geen losse machinecode
- [x] Eigen programma's in Launchpad (nieuwe
  reeks les 2 van 10): onder de 16 ingebouwde
  programma's staat nu een frosted paneel
  MIJN PROGRAMMA'S met je eigen programma's als
  kleurrijke iconen en het echte Coldmania-logo.
  Klikken draait ze meteen. Meer dan zes? De
  rest staat in MIJN APPS
- [x] Dock-vergroting (les 3 van 10): het dock-
  icoon onder je muis wordt groter, met een
  naamlabel erboven, zoals op een iMac. Ook
  zichtbaar is de meldingenpil rechtsboven en
  je snelkoppeling linksboven
- [x] Icoonkleur kiezen (les 4 van 10):
  `icoon ochtend rood` geeft een eigen programma
  een vaste kleur (rood, oranje, geel, groen,
  blauw, paars, roze of zwart) in Launchpad,
  Mijn programma's en bij de snelkoppeling.
  `icoon` toont de lijst, `icoon wis ochtend`
  zet terug naar standaard en `bewaar` zet de
  kleuren op schijf
- [x] Zoeken in Launchpad (les 5 van 10): typ
  in Launchpad om ingebouwde en eigen
  programma's te filteren, bijvoorbeeld `och`.
  Enter start of draait de eerste die past,
  Backspace wist een letter en Esc gaat terug
- [x] Venster plakken (les 6 van 10): rechtsboven
  in een programma-venster staan knoppen
  < O > om het links, in het midden of rechts
  te plakken. Pijltjes links/rechts/omlaag
  kunnen ook, pijltje omhoog maakt groot
- [x] Opstartprogramma (les 7 van 10):
  `opstart ochtend` laat dat eigen programma
  meteen na het opstarten draaien, ook na
  `bewaar` en herstart. `opstart` toont het en
  `opstart wis` zet het uit
- [x] Meldingencentrum (les 8 van 10):
  `meldingen` opent een frosted paneel met het
  echte logo en de laatste meldingen, zoals
  "Programma ochtend is klaar". Op het
  bureaublad staat een meldingenpil rechtsboven
  om te klikken. `meldingen lijst` en
  `meldingen wis` kunnen in tekst
- [x] Recente programma's (les 9 van 10):
  `recent` toont de laatst gebruikte ingebouwde
  en eigen programma's, `recent 1` start de
  laatste meteen. Alissa-chat kent recent/laatst
- [x] Categorieen in Launchpad (les 10 van 10,
  reeks voltooid): klik ALLES, MIJN, DRAAIT of
  RECENT bovenin Launchpad om te filteren, of
  gebruik pijltjes links/rechts. Zoeken met
  typen werkt samen met de categorie. `help`,
  Tab-aanvulling en Alissa-chat kennen icoon,
  opstart, meldingen, recent en Launchpad.
  Eerlijk: eigen programma's zijn nog steeds
  reeksen commando's die Alissa uitvoert, geen
  losse machinecode en geen Windows- of
  Mac-programma's
- [x] Thema licht/donker/metal (les 1 van 20):
  `thema donker` of `thema metal` verandert het
  hele grafische bureaublad: menubalk, kaarten,
  vensters en dock. `thema volgende` klapt om en
  `bewaar` zet je keuze op schijf. Het echte
  zwarte Coldmania-logo blijft op een licht
  tegeltje staan, zodat het zichtbaar blijft
- [x] Accentkleur kiezen (les 2 van 20):
  `accent rood` (ook blauw, oranje, groen,
  paars of roze) kleurt knoppen, titels en
  gekozen tabs in het hele bureaublad.
  `accent volgende` klapt om, `bewaar` bewaart
- [x] Extra achtergronden (les 3 van 20):
  naast oceaan, zonsondergang, bos en metal
  zijn er nu `achtergrond regenboog` met
  kleurbanden en `achtergrond nacht` met
  sterren en maangloed. Kiezen kan ook in het
  Bedieningspaneel en de Werkplek
- [x] Widget rechtsboven (les 4 van 20):
  `widget taken` zet een kleine pil rechtsboven
  op het bureaublad (ook programmas, gewicht,
  klok of uit). Klikken op de widget opent de
  Werkplek. `bewaar` zet je keuze op schijf
- [x] Werkplek (les 5 van 20): `werkplek` of
  klik de widget voor een frosted paneel met
  het echte logo en vier tabs: OVERZICHT met
  aantallen en je uiterlijk-keuzes,
  PROGRAMMA'S om eigen programma's te draaien,
  UITERLIJK om thema/accent/achtergrond/widget
  om te klappen en LOGBOEK met wat er draaide
- [x] Programma-info (les 6 van 20):
  `info ochtend` of `info reken` toont alles
  over een programma: regels, tekens, groep,
  favoriet, snelkoppeling, opstart, snelstart
  en backup, of draait/startaantal bij een
  ingebouwd programma
- [x] Programma hernoemen (les 7 van 20):
  `hernoem ochtend morgen` hernoemt een eigen
  programma en neemt snelkoppeling, icoonkleur,
  opstart, favoriet, groep, snelstart en recent
  mee. `bewaar` zet het op schijf
- [x] Programma kopieren (les 8 van 20):
  `kopieerprogramma ochtend ochtend2` maakt een
  echte kopie met dezelfde regels, om veilig
  mee te experimenteren
- [x] Backup en herstel (les 9 van 20):
  `backupprogramma ochtend` bewaart een kopie
  als ochtend.backup en `herstelprogramma
  ochtend` zet die terug, met controle dat de
  regels mogen in een eigen programma
- [x] Programma testen (les 10 van 20):
  `testprogramma ochtend` controleert elke
  regel: verboden commando's en onbekende
  commando's worden gemeld met regelnummer,
  anders zegt Alissa dat alles in orde is
- [x] Favorieten (les 11 van 20):
  `favoriet ochtend` of `favoriet reken` zet
  een gele ster bij een programma in Launchpad
  (nieuwe tab FAVORIET) en bij de
  snelkoppeling. `favorieten` toont de lijst,
  `favoriet wis ochtend` haalt weg, `bewaar`
  zet ze op schijf
- [x] Groepen (les 12 van 20):
  `groep ochtend routine` zet een eigen
  programma in een groep. `groep` toont alles,
  `groep ochtendroutine` de leden en
  `groep wis ochtend` haalt er een uit.
  `bewaar` zet groepen op schijf
- [x] Zoeken in programma-regels (les 13 van
  20): `vindprogramma melk` zoekt in namen en
  regels van al je eigen programma's en toont
  wat erin staat
- [x] Programma-statistieken (les 14 van 20):
  `programmastats` telt ingebouwde, eigen en
  machineprogramma's, regels samen, draaiende,
  favorieten, groepen, recent en logboek, plus
  je thema, accent, achtergrond en widget
- [x] Snelstart (les 15 van 20):
  `snelstart 1 ochtend` zet een programma onder
  toets 1 (tot en met 4). In het grafische
  bureaublad start die cijfertoets het meteen,
  eigen of ingebouwd. `snelstart 1` draait het
  ook in tekst en `bewaar` bewaart de keuzes
- [x] Later draaien (les 16 van 20):
  `later 10 ochtend` laat het programma over
  10 seconden vanzelf draaien zodra je in het
  grafische bureaublad blijft; ga je later pas
  naar grafisch, dan draait het meteen bij
  binnenkomst. `later lijst` en `later wis`
  kunnen ook. Alleen deze sessie
- [x] Logboek (les 17 van 20): `logboek`
  toont met tijd welke programma's gedraaid
  hebben en hoeveel commando's ze deden, ook
  in de Werkplek-tab LOGBOEK. `logboek wis`
  maakt leeg. Alleen deze sessie
- [x] Rechten bekijken (les 18 van 20):
  `rechten ochtend` legt eerlijk uit wat een
  programma doet: dingen noteren, gegevens
  lezen, een ander programma draaien, verboden
  regels erin en geen internet of netwerk
- [x] Bytecode-machineprogramma (les 19 van
  20): `maakcode tel` maakt een klein
  machineprogramma (tel.code) dat Coldcore
  zelf uitvoert met registers A en B, een
  programmapositie en sprongen naar labels:
  laad, laadb, tel, min, maal, deel, zeg $A,
  als $A > 5 spring g, spring en stop.
  `draaicode tel` draait het, `code` toont de
  lijst en `bewaar` zet het op schijf. Eerlijk:
  dit is bytecode die Coldcore uitvoert, een
  echte stap richting programma's draaien, maar
  nog geen Windows- of Mac-machinecode
- [x] Exporteren en importeren (les 20 van 20,
  reeks voltooid): `exporteer ochtend` zet je
  programma als tekstbestand ochtend.txt klaar
  (lezen met `lees ochtend.txt`) en
  `importeer ochtend` maakt er weer een echt
  programma van, met controle van de regels.
  `help`, Tab-aanvulling, grafische Help en
  Alissa-chat kennen thema, accent, widget,
  werkplek, favoriet, code en logboek
- [x] Hoeken kiezen (les 1 van 20): `hoeken
  scherp`, `hoeken rond` of `hoeken extra`
  verandert alle vensters, kaarten en het dock
- [x] Schaduw kiezen (les 2 van 20):
  `schaduw uit/normaal/sterk` onder kaarten
- [x] Docklabels (les 3 van 20):
  `docklabels uit` verbergt de namen in het dock
- [x] Dockstipjes (les 4 van 20):
  `dockstipjes uit` verbergt de stipjes
- [x] Menubalk kiezen (les 5 van 20):
  `menubalk thema/accent/donker/licht`
- [x] Eigen begroeting (les 6 van 20):
  `begroeting Hoi` zet je eigen woord groot op
  het bureaublad, `begroeting standaard` terug
- [x] Klokseconden (les 7 van 20):
  `klokseconden aan` toont seconden rechtsboven
- [x] Letterstijl (les 8 van 20):
  `letterstijl vet` maakt grafische letters vet
- [x] Cursor kiezen (les 9 van 20):
  `cursor pijl/hand/kruis` in het bureaublad
- [x] Dockvergroting (les 10 van 20):
  `vergroting uit` stopt het groter worden onder
  de muis. Hoeken, schaduw, cursor en vergroting
  klappen ook om in Werkplek, tab UITERLIJK, en
  `bewaar` zet alle uiterlijk-keuzes op schijf
- [x] Registers C en D (les 11 van 20):
  `laadc 2` en `laadd 4` in bytecode, te tonen
  met `zeg $C $D` en te vergelijken met `als`
- [x] Bytecode-geheugen (les 12 van 20):
  `bewaarreg 0` bewaart A in vakje 0 tot 7,
  `haalreg 0` haalt het terug
- [x] Bytecode-stapel (les 13 van 20):
  `duw` zet A op de stapel, `pak` haalt het
  er weer af (maximaal 8, leeg pakken is fout)
- [x] Deelprogramma's (les 14 van 20):
  `roep sub` springt naar een label en `terug`
  komt terug waar je was
- [x] Getal vragen in bytecode (les 15 van 20):
  `vraaggetal` vraagt een getal en zet het in A
- [x] Dobbelsteen in bytecode (les 16 van 20):
  `dobbel` zet 1 tot 6 in A, `dobbel 20` tot 20
- [x] Wachten in bytecode (les 17 van 20):
  `wacht 1` pauzeert 1 seconde (maximaal 5)
- [x] Debugcode (les 18 van 20):
  `debugcode tel` toont elke stap met pc en
  registers A, B, C en D
- [x] Codebeheer (les 19 van 20):
  `codeinfo tel`, `kopieercode tel tel2` en
  `wiscode tel2` voor machineprogramma's
- [x] Startvolgorde (les 20 van 20, reeks
  voltooid): `startvolgorde ochtend feest`
  draait tot 3 eigen programma's meteen na
  opstarten, in die volgorde. `bewaar` zet het
  op schijf. Eerlijk: bytecode blijft code die
  Coldcore zelf uitvoert, nog geen Windows- of
  Mac-machinecode. Kernelruimte is verhoogd
  naar 480 KiB zodat Coldcore kan blijven groeien
- [ ] Interrupts (IDT) in plaats van polling
- [ ] Timer (PIT) en klok op het scherm
- [ ] Geheugenbeheer
- [x] Bestanden bewaren op schijf en teruglezen na
  herstart (`bewaar`, ATA PIO in de QEMU-image)
- [ ] Usb-driver, zodat Geert ook op een echte
  usb-stick kan bewaren
- [x] Vensterrand (les 1 van 30): `vensterrand
  uit/dun/dik/accent` rond alle vensters en kaarten
- [x] Titellocatie (les 2 van 30): `titellocatie
  midden/links/rechts` in de titelbalk
- [x] Stoplicht rechts (les 3 van 30): `stoplicht
  links/rechts` voor de rood/geel/groen-knoppen
- [x] Icoonvorm (les 4 van 30): `icoonvorm
  rond/zacht/vierkant` in dock en snelkoppelingen
- [x] Patroon (les 5 van 30): `patroon
  uit/stippen/strepen/raster` over de achtergrond
- [x] Begroetingkleur (les 6 van 30):
  `begroetingkleur wit/accent/geel/roze`
- [x] Klokformaat (les 7 van 30): `klokformaat
  24/12` in de menubalk, met AM/PM bij 12 uur
- [x] Datumstijl (les 8 van 30): `datumstijl
  kort/lang/cijfers` in de menubalk
- [x] Dockgrootte (les 9 van 30): `dockgrootte
  normaal/klein/groot` voor de dock-iconen
- [x] Kaartenstijl (les 10 van 30): `kaartenstijl
  normaal/glas/metal` voor kaarten en vensters
- [x] Meldingenstijl (les 11 van 30):
  `meldingenstijl pil/balk/compact` rechtsboven
- [x] Widgetstijl (les 12 van 30): `widgetstijl
  pil/kaart/compact` voor de widget rechtsboven
- [x] Vastlabels (les 13 van 30): `vastlabels
  aan/uit` onder snelkoppelingen linksboven
- [x] Menulabels (les 14 van 30): `menulabels
  aan/uit` voor de namen in de menubalk;
  klikzones blijven werken
- [x] Werkplekstart (les 15 van 30):
  `werkplekstart overzicht/programmas/uiterlijk/
  logboek` kiest de eerste Werkplek-tab.
  `bewaar` zet alle 15 uiterlijk-keuzes op schijf
- [x] Verhoog en verlaag (les 16 van 30):
  bytecode `verhoog` en `verlaag` doen A + 1
  en A - 1
- [x] Wissel (les 17 van 30): bytecode `wissel`
  ruilt registers A en B om
- [x] Rest (les 18 van 30): bytecode `rest 3`
  zet de rest van A gedeeld door 3 in A;
  delen door nul is netjes fout
- [x] Macht (les 19 van 30): bytecode `macht 2`
  doet A tot de macht 2 (0 tot 10, begrensd)
- [x] Kleinste en grootste (les 20 van 30):
  bytecode `kleinste 5` en `grootste 5`
  vergelijken A met een getal
- [x] Positief en omkeer (les 21 van 30):
  bytecode `positief` maakt A positief,
  `omkeer` draait het teken om
- [x] Toon (les 22 van 30): bytecode `toon 880`
  piept via de PC-speaker (100 tot 2000 Hz)
- [x] Tekst vragen (les 23 van 30): bytecode
  `vraagtekst` vraagt een tekst, te tonen met
  `zeg $tekst`
- [x] Lengte (les 24 van 30): bytecode `lengte`
  zet het aantal tekens van de gevraagde
  tekst in A
- [x] Schrijf bestand (les 25 van 30): bytecode
  `schrijf brief Hallo` zet brief.txt klaar
  als bestand, te lezen met `lees brief.txt`
- [x] Versie (les 26 van 30): `versieprogramma
  ochtend 2` zet de versie, zonder getal toont
  Alissa hem; `info ochtend` toont hem ook en
  `bewaar` zet hem op schijf
- [x] Beschrijving (les 27 van 30):
  `beschrijfprogramma ochtend Mijn routine`
  bewaart een beschrijving bij je programma,
  ook zichtbaar in `info ochtend`
- [x] Vergelijken (les 28 van 30):
  `vergelijkprogramma ochtend feest` toont
  regels, tekens en versie van allebei en of
  ze hetzelfde zijn
- [x] Samenvoegen (les 29 van 30):
  `samenvoegprogramma ochtend feest samen`
  maakt een nieuw programma uit twee andere
  (samen maximaal 63 tekens)
- [x] Willekeurig programma (les 30 van 30,
  reeks voltooid): `willekeurigprogramma`
  laat Alissa zelf een eigen programma kiezen
  en draaien. `help`, Tab-aanvulling,
  grafische Help en Alissa-chat kennen de
  nieuwe commando's. Eerlijk: bytecode blijft
  code die Coldcore zelf uitvoert en eigen
  programma's blijven reeksen commando's die
  Alissa uitvoert, nog geen Windows- of
  Mac-machinecode. Kernelruimte is verhoogd
  naar 504 KiB zodat Coldcore kan blijven
  groeien
- [x] Kaarttitel (les 1 van 40): `kaarttitel
  uit` verbergt de titels op kaarten en
  vensters, `kaarttitel aan` zet ze terug
- [x] Titelbalkstijl (les 2 van 40):
  `titelbalkstijl normaal/accent/donker/licht`
  voor de titelbalk van kaarten en vensters
- [x] Stoplichtgrootte (les 3 van 40):
  `stoplichtgrootte normaal/klein/groot` voor
  de rood/geel/groen-knoppen
- [x] Dockrand (les 4 van 40): `dockrand
  uit/dun/dik/accent` rond het dock
- [x] Dockglans (les 5 van 40): `dockglans
  uit` haalt de glans van dock- en
  snelkoppeling-iconen
- [x] Menulogo (les 6 van 40): `menulogo uit`
  verbergt het Coldmania-logo links in de
  menubalk; het echte logo blijft op de
  Coldmania-kaart en in het dock staan
- [x] Klokpil (les 7 van 40): `klokpil uit`
  haalt de witte pil achter datum en klok weg
- [x] Begroetingschaduw (les 8 van 40):
  `begroetingschaduw uit` haalt de schaduw
  onder de grote begroeting weg
- [x] Alissapil (les 9 van 40): `alissapil
  uit` verbergt de pil "klik hier om met
  Alissa te praten" onder de begroeting
- [x] Kaarttitelkleur (les 10 van 40):
  `kaarttitelkleur tekst/accent/wit/zwart`
- [x] Docklabelkleur (les 11 van 40):
  `docklabelkleur tekst/accent/wit`
- [x] Snelkoppelinggrootte (les 12 van 40):
  `snelkoppelinggrootte normaal/klein/groot`
  voor de vastgezette iconen linksboven
- [x] Prikkertje (les 13 van 40): `prikkertje
  uit` verbergt het witte prikkertje op
  snelkoppelingen
- [x] Favorietster (les 14 van 40):
  `favorietster uit` verbergt de gele ster op
  favoriete snelkoppelingen
- [x] Meldingenkleur (les 15 van 40):
  `meldingenkleur rood/accent/oranje/groen`
- [x] Widgetkleur (les 16 van 40):
  `widgetkleur accent/rood/groen/paars` voor
  het bolletje in de widget rechtsboven
- [x] Patroonkleur (les 17 van 40):
  `patroonkleur zacht/wit/accent/geel` voor
  stippen, strepen of raster op de achtergrond
- [x] Patroongrootte (les 18 van 40):
  `patroongrootte normaal/klein/groot`
- [x] Cursorgrootte (les 19 van 40):
  `cursorgrootte groot` maakt de muiscursor
  dikker in het grafische bureaublad
- [x] Dockhoverlabel (les 20 van 40):
  `dockhoverlabel uit` verbergt de naam boven
  het vergrote dock-icoon onder je muis.
  `bewaar` zet alle 20 uiterlijk-keuzes op
  schijf (nu 45 uiterlijk-keuzes samen)
- [x] Verdubbel (les 21 van 40): bytecode
  `verdubbel` doet A x 2
- [x] Halveer (les 22 van 40): bytecode
  `halveer` doet A gedeeld door 2
- [x] Kwadraat (les 23 van 40): bytecode
  `kwadraat` doet A x A (begrensd)
- [x] Wortel (les 24 van 40): bytecode
  `wortel` zet de hele wortel van A in A;
  negatief is netjes fout
- [x] Gemiddelde (les 25 van 40): bytecode
  `gemiddelde 8` zet het gemiddelde van A
  en 8 in A
- [x] Verschil (les 26 van 40): bytecode
  `verschil 2` zet het verschil tussen A en
  2 in A, altijd positief
- [x] Rekenen met B (les 27 van 40): bytecode
  `telb`, `minb`, `maalb` en `deelb` rekenen
  met register B; delen door nul is fout
- [x] Registers kopieren (les 28 van 40):
  bytecode `naarb`, `naarc`, `naard` kopieren
  A naar B, C of D; `vanb`, `vanc`, `vand`
  kopieren terug naar A
- [x] Springen op teken (les 29 van 40):
  bytecode `alsnul label`, `alspositief
  label` en `alsnegatief label` springen als
  A nul, positief of negatief is
- [x] Klok in bytecode (les 30 van 40):
  bytecode `klokuur`, `klokminuut` en
  `klokseconde` zetten de klok in A
- [x] Telprogramma (les 31 van 40):
  `telprogramma ochtend` toont regels, tekens
  en versie van een eigen programma
- [x] Langste programma (les 32 van 40):
  `langsteprogramma` toont je langste eigen
  programma met tekens en regels
- [x] Kortste programma (les 33 van 40):
  `kortsteprogramma` toont je kortste eigen
  programma
- [x] Alfabetisch (les 34 van 40):
  `alfabetischprogramma` toont je eigen
  programma's gesorteerd op naam
- [x] Vindcode (les 35 van 40): `vindcode
  verdubbel` zoekt in je machineprogramma's
- [x] Telcode (les 36 van 40): `telcode`
  telt je machineprogramma's en instructies
- [x] Langstecode (les 37 van 40):
  `langstecode` toont je langste
  machineprogramma
- [x] Alles draaien (les 38 van 40):
  `draaialleprogrammas` draait al je eigen
  programma's achter elkaar
- [x] Alles wissen (les 39 van 40):
  `wisalleprogrammas` vraagt eerst
  bevestiging; alleen `wisalleprogrammas ja`
  wist echt al je eigen programma's
- [x] Programmarapport (les 40 van 40, reeks
  voltooid): `programmarapport` toont eigen
  programma's, machineprogramma's,
  favorieten, groepen, snelkoppelingen,
  uiterlijk-keuzes, thema en accent in een
  overzicht. `help`, Tab-aanvulling,
  grafische Help en Alissa-chat kennen de
  nieuwe commando's. Eerlijk: bytecode blijft
  code die Coldcore zelf uitvoert en eigen
  programma's blijven reeksen commando's die
  Alissa uitvoert, nog geen Windows- of
  Mac-machinecode
- [x] Menunaam (les 1 van 50): `menunaam uit`
  haalt "MIJN APPS" uit de menubalk
- [x] Menustreep (les 2 van 50): `menustreep
  accent` zet een streep onder de menubalk
- [x] Klokkleur (les 3 van 50): `klokkleur
  accent` kleurt datum en klok in de menubalk
- [x] Begroetinggrootte (les 4 van 50):
  `begroetinggrootte groot` maakt "HALLO"
  groter of kleiner
- [x] Alissapilkleur (les 5 van 50):
  `alissapilkleur rood` kleurt de Alissa-pil
- [x] Kalenderkleur (les 6 van 50):
  `kalenderkleur groen` kleurt de kalenderkaart
- [x] Klokkaartkleur (les 7 van 50):
  `klokkaartkleur paars` kleurt de klokkaart
- [x] Coldmaniatekstkleur (les 8 van 50):
  `coldmaniatekstkleur rood` kleurt de
  Coldmania-tekst; het echte logo blijft zwart
- [x] Dockachtergrond (les 9 van 50):
  `dockachtergrond donker` kleurt het dock
- [x] Dockschaduw (les 10 van 50):
  `dockschaduw uit` haalt de dockschaduw weg
- [x] Kaartschaduwkleur (les 11 van 50):
  `kaartschaduwkleur blauw` kleurt kaartschaduwen
- [x] Stoplichtglans (les 12 van 50):
  `stoplichtglans uit` haalt glans van knoppen
- [x] Stoplichtafstand (les 13 van 50):
  `stoplichtafstand groot` spreidt de knoppen
- [x] Titelgrootte (les 14 van 50):
  `titelgrootte klein` maakt kaarttitels kleiner
- [x] Vastschaduw (les 15 van 50):
  `vastschaduw uit` haalt snelkoppelingschaduw weg
- [x] Vastletter (les 16 van 50): `vastletter
  uit` verbergt de letter op snelkoppelingen
- [x] Meldingenrand (les 17 van 50):
  `meldingenrand accent` geeft meldingen een rand
- [x] Widgetrand (les 18 van 50): `widgetrand
  dik` geeft de widget een dikke rand
- [x] Widgetlabel (les 19 van 50):
  `widgetlabel uit` verbergt het widgetlabel
- [x] Patroondikte (les 20 van 50):
  `patroondikte dik` maakt het patroon dikker
- [x] Cursorkleur (les 21 van 50):
  `cursorkleur rood` kleurt de muiscursor
- [x] Hovergrootte (les 22 van 50):
  `hovergrootte groot` vergroot dockhover meer
- [x] Dockletter (les 23 van 50): `dockletter
  uit` verbergt letters op dockiconen; het
  echte Coldmania-logo blijft staan
- [x] Vastlabelkleur (les 24 van 50):
  `vastlabelkleur geel` kleurt snelkoppelinglabels
- [x] Onderbalkstijl (les 25 van 50):
  `onderbalkstijl accent` kleurt de onderbalk.
  Samen 70 uiterlijk-keuzes; `bewaar` zet alles
  op schijf
- [x] Driedubbel (les 26 van 50): bytecode
  `driedubbel` doet A x 3
- [x] Derde (les 27 van 50): bytecode `derde`
  doet A / 3
- [x] Honderdvoud (les 28 van 50): bytecode
  `honderdvoud` doet A x 100, begrensd
- [x] Procent (les 29 van 50): bytecode
  `procent 10` zet A op 10 procent van A
- [x] Afrondtien (les 30 van 50): bytecode
  `afrondtien` rondt A af op tientallen
- [x] Even/oneven springen (les 31 van 50):
  bytecode `alseven label` en `alsoneven label`
- [x] Vergelijkb (les 32 van 50): bytecode
  `vergelijkb` zet A - B in A
- [x] Somregisters (les 33 van 50): bytecode
  `somregisters` zet A+B+C+D in A
- [x] Maxregisters (les 34 van 50): bytecode
  `maxregisters` zet de grootste in A
- [x] Minregisters (les 35 van 50): bytecode
  `minregisters` zet de kleinste in A
- [x] Wisselcd (les 36 van 50): bytecode
  `wisselcd` ruilt registers C en D om
- [x] Draairegisters (les 37 van 50): bytecode
  `draairegisters` schuift A/B/C/D door
- [x] Nulregisters (les 38 van 50): bytecode
  `nulregisters` zet A, B, C en D op 0
- [x] Laadalle (les 39 van 50): bytecode
  `laadalle 3` zet alle registers op 3
- [x] Somtot (les 40 van 50): bytecode
  `somtot 5` zet 1+2+3+4+5 = 15 in A
- [x] Kortstecode (les 41 van 50):
  `kortstecode` toont je kortste machineprogramma
- [x] Alfabetischcode (les 42 van 50):
  `alfabetischcode` sorteert machineprogramma's
- [x] Draaiallecode (les 43 van 50):
  `draaiallecode` draait alle machineprogramma's
- [x] Wisallecode (les 44 van 50):
  `wisallecode` vraagt bevestiging; alleen
  `wisallecode ja` wist alle machineprogramma's
- [x] Telalleprogrammas (les 45 van 50):
  `telalleprogrammas` telt programma's, regels
  en tekens samen
- [x] Gemiddeldeprogramma (les 46 van 50):
  `gemiddeldeprogramma` toont het gemiddelde
- [x] Meesteinstructies (les 47 van 50):
  `meesteinstructies` toont het grootste
  machineprogramma in instructies
- [x] Minsteinstructies (les 48 van 50):
  `minsteinstructies` toont het kleinste
- [x] Vindnaamprogramma (les 49 van 50):
  `vindnaamprogramma och` zoekt op naamdeel
- [x] Totaalrapport (les 50 van 50, reeks
  voltooid): `totaalrapport` telt eigen en
  machineprogramma's, instructies, uiterlijk,
  favorieten, groepen en snelkoppelingen samen.
  Coldcore draait nu vanaf 1 MiB, zodat kernel
  en geheugen niet in VGA-geheugen komen.
  `help`, Tab-aanvulling, grafische Help en
  Alissa-chat kennen de nieuwe commando's.
  Eerlijk: bytecode blijft code die Coldcore
  zelf uitvoert en eigen programma's blijven
  reeksen commando's die Alissa uitvoert, nog
  geen Windows- of Mac-machinecode

## 500-lessenreeks

Geert vroeg alle 500 lessen in één keer te proberen.
Ze worden in batches van 50 gebouwd, getest in QEMU
en gepusht, zodat voortgang bewaard blijft.
`lessen500` toont hoeveel er af zijn en
`les500 7` doet les 7. Eerlijk: bytecode blijft code
die Coldcore zelf uitvoert en eigen programma's
blijven reeksen commando's die Alissa uitvoert, nog
geen Windows- of Mac-machinecode. Het echte
Coldmania-logo blijft dik zwart unicursal hexagram
met gevuld klavertjevier.

### Batch 1: lessen 1-50, uiterlijk-presets

Coldcore mag nu 576 KiB groot zijn en de opslag
staat op LBA 4096 (64 sectoren), met de oude plek
als terugval bij het laden. Een preset zet in één
keer thema, accent, achtergrond, widget en de 70
uiterlijk-keuzes. `preset lijst` toont ze,
`preset volgende` bladert, `preset willekeurig`
kiest er een en `bewaar` zet alles op schijf.

- [x] Les 1: preset oceaanrust (`preset oceaanrust`)
- [x] Les 2: preset oceaanvuur (`preset oceaanvuur`)
- [x] Les 3: preset oceaanlicht (`preset oceaanlicht`)
- [x] Les 4: preset oceaandroom (`preset oceaandroom`)
- [x] Les 5: preset oceaankracht (`preset oceaankracht`)
- [x] Les 6: preset metalrust (`preset metalrust`)
- [x] Les 7: preset metalvuur (`preset metalvuur`)
- [x] Les 8: preset metallicht (`preset metallicht`)
- [x] Les 9: preset metaldroom (`preset metaldroom`)
- [x] Les 10: preset metalkracht (`preset metalkracht`)
- [x] Les 11: preset bosrust (`preset bosrust`)
- [x] Les 12: preset bosvuur (`preset bosvuur`)
- [x] Les 13: preset boslicht (`preset boslicht`)
- [x] Les 14: preset bosdroom (`preset bosdroom`)
- [x] Les 15: preset boskracht (`preset boskracht`)
- [x] Les 16: preset nachtrust (`preset nachtrust`)
- [x] Les 17: preset nachtvuur (`preset nachtvuur`)
- [x] Les 18: preset nachtlicht (`preset nachtlicht`)
- [x] Les 19: preset nachtdroom (`preset nachtdroom`)
- [x] Les 20: preset nachtkracht (`preset nachtkracht`)
- [x] Les 21: preset zonrust (`preset zonrust`)
- [x] Les 22: preset zonvuur (`preset zonvuur`)
- [x] Les 23: preset zonlicht (`preset zonlicht`)
- [x] Les 24: preset zondroom (`preset zondroom`)
- [x] Les 25: preset zonkracht (`preset zonkracht`)
- [x] Les 26: preset regenboogrust (`preset regenboogrust`)
- [x] Les 27: preset regenboogvuur (`preset regenboogvuur`)
- [x] Les 28: preset regenbooglicht (`preset regenbooglicht`)
- [x] Les 29: preset regenboogdroom (`preset regenboogdroom`)
- [x] Les 30: preset regenboogkracht (`preset regenboogkracht`)
- [x] Les 31: preset winterrust (`preset winterrust`)
- [x] Les 32: preset wintervuur (`preset wintervuur`)
- [x] Les 33: preset winterlicht (`preset winterlicht`)
- [x] Les 34: preset winterdroom (`preset winterdroom`)
- [x] Les 35: preset winterkracht (`preset winterkracht`)
- [x] Les 36: preset lenterust (`preset lenterust`)
- [x] Les 37: preset lentevuur (`preset lentevuur`)
- [x] Les 38: preset lentelicht (`preset lentelicht`)
- [x] Les 39: preset lentedroom (`preset lentedroom`)
- [x] Les 40: preset lentekracht (`preset lentekracht`)
- [x] Les 41: preset zomerrust (`preset zomerrust`)
- [x] Les 42: preset zomervuur (`preset zomervuur`)
- [x] Les 43: preset zomerlicht (`preset zomerlicht`)
- [x] Les 44: preset zomerdroom (`preset zomerdroom`)
- [x] Les 45: preset zomerkracht (`preset zomerkracht`)
- [x] Les 46: preset herfstrust (`preset herfstrust`)
- [x] Les 47: preset herfstvuur (`preset herfstvuur`)
- [x] Les 48: preset herfstlicht (`preset herfstlicht`)
- [x] Les 49: preset herfstdroom (`preset herfstdroom`)
- [x] Les 50: preset herfstkracht (`preset herfstkracht`)

### Batch 2: lessen 51-100, bytecode-bewerkingen

50 nieuwe bytecode-bewerkingen op register A,
die Coldcore zelf uitvoert. Uitkomsten boven
een miljoen zijn een nette fout.

- [x] Les 51: bytecode `tel2`
- [x] Les 52: bytecode `tel5`
- [x] Les 53: bytecode `tel10`
- [x] Les 54: bytecode `tel100`
- [x] Les 55: bytecode `min2`
- [x] Les 56: bytecode `min5`
- [x] Les 57: bytecode `min10`
- [x] Les 58: bytecode `min100`
- [x] Les 59: bytecode `maal4`
- [x] Les 60: bytecode `maal5`
- [x] Les 61: bytecode `maal10`
- [x] Les 62: bytecode `maal100`
- [x] Les 63: bytecode `deel4`
- [x] Les 64: bytecode `deel5`
- [x] Les 65: bytecode `deel10`
- [x] Les 66: bytecode `deel100`
- [x] Les 67: bytecode `rest2`
- [x] Les 68: bytecode `rest5`
- [x] Les 69: bytecode `rest10`
- [x] Les 70: bytecode `rest100`
- [x] Les 71: bytecode `kwadraatplus1`
- [x] Les 72: bytecode `kwadraatmin1`
- [x] Les 73: bytecode `verdubbelplus1`
- [x] Les 74: bytecode `verdubbelmin1`
- [x] Les 75: bytecode `driedubbelplus1`
- [x] Les 76: bytecode `driedubbelmin1`
- [x] Les 77: bytecode `helftplus1`
- [x] Les 78: bytecode `derdeplus1`
- [x] Les 79: bytecode `afrondvijf`
- [x] Les 80: bytecode `afrondhonderd`
- [x] Les 81: bytecode `tiental`
- [x] Les 82: bytecode `honderdtal`
- [x] Les 83: bytecode `duizendtal`
- [x] Les 84: bytecode `eenheden`
- [x] Les 85: bytecode `tientallen`
- [x] Les 86: bytecode `honderdtallen`
- [x] Les 87: bytecode `begrens100`
- [x] Les 88: bytecode `begrens1000`
- [x] Les 89: bytecode `minstens0`
- [x] Les 90: bytecode `minstens10`
- [x] Les 91: bytecode `hoogstens10`
- [x] Les 92: bytecode `hoogstens100`
- [x] Les 93: bytecode `macht3`
- [x] Les 94: bytecode `macht4`
- [x] Les 95: bytecode `wortelplus1`
- [x] Les 96: bytecode `omkeerplus1`
- [x] Les 97: bytecode `positiefplus1`
- [x] Les 98: bytecode `telkwadraat`
- [x] Les 99: bytecode `minkwadraat`
- [x] Les 100: bytecode `somcijfers`

### Batch 3: lessen 101-150, bytecode tekst/registers/geheugen/stapel

Tekst komt uit `vraagtekst` en staat in `$tekst`;
tellen zet de uitkomst in register A.

- [x] Les 101: bytecode `hoofdtekst`
- [x] Les 102: bytecode `kleinetekst`
- [x] Les 103: bytecode `omkeertekst`
- [x] Les 104: bytecode `herhaaltekst`
- [x] Les 105: bytecode `wistekst`
- [x] Les 106: bytecode `eersteletter`
- [x] Les 107: bytecode `laatsteletter`
- [x] Les 108: bytecode `telklinkers`
- [x] Les 109: bytecode `telmedeklinkers`
- [x] Les 110: bytecode `telspaties`
- [x] Les 111: bytecode `telcijfers`
- [x] Les 112: bytecode `telwoorden`
- [x] Les 113: bytecode `langstewoord`
- [x] Les 114: bytecode `bevatklinker`
- [x] Les 115: bytecode `begintklinker`
- [x] Les 116: bytecode `eindigtklinker`
- [x] Les 117: bytecode `palindroom`
- [x] Les 118: bytecode `uniekeletters`
- [x] Les 119: bytecode `duwalle`
- [x] Les 120: bytecode `wisstapel`
- [x] Les 121: bytecode `wisselac`
- [x] Les 122: bytecode `wisselad`
- [x] Les 123: bytecode `wisselbc`
- [x] Les 124: bytecode `wisselbd`
- [x] Les 125: bytecode `kopieerab`
- [x] Les 126: bytecode `kopieerac`
- [x] Les 127: bytecode `kopieerad`
- [x] Les 128: bytecode `kopieerba`
- [x] Les 129: bytecode `verhoogb`
- [x] Les 130: bytecode `verhoogc`
- [x] Les 131: bytecode `verhoogd`
- [x] Les 132: bytecode `verlaagb`
- [x] Les 133: bytecode `verlaagc`
- [x] Les 134: bytecode `verlaagd`
- [x] Les 135: bytecode `nulb`
- [x] Les 136: bytecode `nulc`
- [x] Les 137: bytecode `nuld`
- [x] Les 138: bytecode `maxab`
- [x] Les 139: bytecode `minab`
- [x] Les 140: bytecode `somcd`
- [x] Les 141: bytecode `verschilcd`
- [x] Les 142: bytecode `productab`
- [x] Les 143: bytecode `productcd`
- [x] Les 144: bytecode `bewaaralle`
- [x] Les 145: bytecode `haalalle`
- [x] Les 146: bytecode `wisgeheugen`
- [x] Les 147: bytecode `somgeheugen`
- [x] Les 148: bytecode `maxgeheugen`
- [x] Les 149: bytecode `telgeheugen`
- [x] Les 150: bytecode `stapelhoogte`

### Batch 4: lessen 151-200, programma-rapporten

Elk rapport telt of zoekt echt in je eigen en
machineprogramma's in de huidige map.

- [x] Les 151: rapport `programmasmetzeg`
- [x] Les 152: rapport `programmasmetvandaag`
- [x] Les 153: rapport `programmasmetdraai`
- [x] Les 154: rapport `programmasmetals`
- [x] Les 155: rapport `programmasmetvraag`
- [x] Les 156: rapport `programmasmetzet`
- [x] Les 157: rapport `programmasmetherhaal`
- [x] Les 158: rapport `programmasmetzolang`
- [x] Les 159: rapport `programmaszonderzeg`
- [x] Les 160: rapport `programmasmetversie`
- [x] Les 161: rapport `programmasmetbeschrijving`
- [x] Les 162: rapport `programmasmetgroep`
- [x] Les 163: rapport `programmasmetfavoriet`
- [x] Les 164: rapport `programmaszonderfavoriet`
- [x] Les 165: rapport `langstenaamprogramma`
- [x] Les 166: rapport `kortstenaamprogramma`
- [x] Les 167: rapport `gemiddeldenaamlengte`
- [x] Les 168: rapport `totaalregelsprogrammas`
- [x] Les 169: rapport `totaaltekensprogrammas`
- [x] Les 170: rapport `gemiddelderegels`
- [x] Les 171: rapport `gemiddeldetekens`
- [x] Les 172: rapport `meestewoordenprogramma`
- [x] Les 173: rapport `minstewoordenprogramma`
- [x] Les 174: rapport `programmasmetcijfer`
- [x] Les 175: rapport `programmasmetklinker`
- [x] Les 176: rapport `programmasmetmedeklinker`
- [x] Les 177: rapport `alfabetischeerste`
- [x] Les 178: rapport `alfabetischlaatste`
- [x] Les 179: rapport `codemetspring`
- [x] Les 180: rapport `codemetals`
- [x] Les 181: rapport `codemetzeg`
- [x] Les 182: rapport `codemetvraagtekst`
- [x] Les 183: rapport `codemetvraaggetal`
- [x] Les 184: rapport `codemetduw`
- [x] Les 185: rapport `codemetroep`
- [x] Les 186: rapport `codemettoon`
- [x] Les 187: rapport `codemetwacht`
- [x] Les 188: rapport `codemetsomcijfers`
- [x] Les 189: rapport `codemethoofdtekst`
- [x] Les 190: rapport `totaalcodeinstructies`
- [x] Les 191: rapport `gemiddeldecodeinstructies`
- [x] Les 192: rapport `langstecodenaam`
- [x] Les 193: rapport `kortstecodenaam`
- [x] Les 194: rapport `codemetlabel`
- [x] Les 195: rapport `programmasencodesamen`
- [x] Les 196: rapport `verhoudingprogrammacode`
- [x] Les 197: rapport `leegsteprogramma`
- [x] Les 198: rapport `volsteprogramma`
- [x] Les 199: rapport `nieuwsteprogramma`
- [x] Les 200: rapport `oudsteprogramma`

### Batch 5: lessen 201-250, Alissa leert computers

`leer lijst` toont alle onderwerpen, `leer kernel`
legt er een uit met een commando om te proberen.

- [x] Les 201: Alissa leert `kernel` (probeer: `kernel`)
- [x] Les 202: Alissa leert `processor` (probeer: `monitor`)
- [x] Les 203: Alissa leert `geheugen` (probeer: `bewaar`)
- [x] Les 204: Alissa leert `schijf` (probeer: `bewaar`)
- [x] Les 205: Alissa leert `bestand` (probeer: `bestanden`)
- [x] Les 206: Alissa leert `map` (probeer: `mappen`)
- [x] Les 207: Alissa leert `programma` (probeer: `eigenprogrammas`)
- [x] Les 208: Alissa leert `bytecode` (probeer: `maakcode tel`)
- [x] Les 209: Alissa leert `register` (probeer: `draaicode tel`)
- [x] Les 210: Alissa leert `stapel` (probeer: `maakcode sta`)
- [x] Les 211: Alissa leert `compiler` (probeer: `over`)
- [x] Les 212: Alissa leert `bootloader` (probeer: `herstart`)
- [x] Les 213: Alissa leert `bios` (probeer: `over`)
- [x] Les 214: Alissa leert `uefi` (probeer: `over`)
- [x] Les 215: Alissa leert `usb` (probeer: `over`)
- [x] Les 216: Alissa leert `netwerk` (probeer: `netwerk`)
- [x] Les 217: Alissa leert `ipadres` (probeer: `netwerk`)
- [x] Les 218: Alissa leert `dns` (probeer: `dns coldmania.be`)
- [x] Les 219: Alissa leert `tcp` (probeer: `netwerk`)
- [x] Les 220: Alissa leert `http` (probeer: `browser`)
- [x] Les 221: Alissa leert `https` (probeer: `veilig`)
- [x] Les 222: Alissa leert `tls` (probeer: `veilig`)
- [x] Les 223: Alissa leert `certificaat` (probeer: `certificaat`)
- [x] Les 224: Alissa leert `wachtwoord` (probeer: `slot`)
- [x] Les 225: Alissa leert `versleuteling` (probeer: `versleutel`)
- [x] Les 226: Alissa leert `muis` (probeer: `grafisch`)
- [x] Les 227: Alissa leert `toetsenbord` (probeer: `help`)
- [x] Les 228: Alissa leert `scherm` (probeer: `grafisch`)
- [x] Les 229: Alissa leert `pixel` (probeer: `logo`)
- [x] Les 230: Alissa leert `framebuffer` (probeer: `grafisch`)
- [x] Les 231: Alissa leert `geluid` (probeer: `muziek`)
- [x] Les 232: Alissa leert `speaker` (probeer: `muziek`)
- [x] Les 233: Alissa leert `batterij` (probeer: `over`)
- [x] Les 234: Alissa leert `wifi` (probeer: `netwerk`)
- [x] Les 235: Alissa leert `ethernet` (probeer: `netwerk`)
- [x] Les 236: Alissa leert `router` (probeer: `netwerk`)
- [x] Les 237: Alissa leert `server` (probeer: `coldmania`)
- [x] Les 238: Alissa leert `cloud` (probeer: `coldmania`)
- [x] Les 239: Alissa leert `backup` (probeer: `backupprogramma`)
- [x] Les 240: Alissa leert `update` (probeer: `lessen500`)
- [x] Les 241: Alissa leert `virus` (probeer: `rechtenprogramma`)
- [x] Les 242: Alissa leert `firewall` (probeer: `veilig`)
- [x] Les 243: Alissa leert `account` (probeer: `coldmania`)
- [x] Les 244: Alissa leert `sessie` (probeer: `coldmania`)
- [x] Les 245: Alissa leert `cookie` (probeer: `browser`)
- [x] Les 246: Alissa leert `browser` (probeer: `browser`)
- [x] Les 247: Alissa leert `website` (probeer: `site`)
- [x] Les 248: Alissa leert `html` (probeer: `site`)
- [x] Les 249: Alissa leert `css` (probeer: `preset lijst`)
- [x] Les 250: Alissa leert `javascript` (probeer: `coldmania`)

### Batch 6: lessen 251-300, rekenhulpen

Budget 1400 kcal, doel 85 kg, 8 glazen water,
8000 stappen, 150 roeiminuten per week.
Schattingen staan er eerlijk bij.

- [x] Les 251: rekenhulp `bmi 91 180` (gewicht kg en lengte cm)
- [x] Les 252: rekenhulp `gewichtdoelverschil 91` (gewicht in kg)
- [x] Les 253: rekenhulp `caloriebudgetrest 900` (al gegeten kcal)
- [x] Les 254: rekenhulp `calorienpercent 700` (al gegeten kcal)
- [x] Les 255: rekenhulp `waterglazenrest 5` (al gedronken glazen)
- [x] Les 256: rekenhulp `waterliters 8` (glazen water)
- [x] Les 257: rekenhulp `stappenpercent 6000` (stappen vandaag)
- [x] Les 258: rekenhulp `stappenrest 6000` (stappen vandaag)
- [x] Les 259: rekenhulp `slaapuren 420` (slaap in minuten)
- [x] Les 260: rekenhulp `slaaptekort 360` (slaap in minuten)
- [x] Les 261: rekenhulp `roeiminutenrest 90` (geroeide minuten)
- [x] Les 262: rekenhulp `roeipercent 75` (geroeide minuten)
- [x] Les 263: rekenhulp `hartslagmax 40` (leeftijd in jaren)
- [x] Les 264: rekenhulp `eiwitdoel 91` (gewicht in kg)
- [x] Les 265: rekenhulp `koolhydratenbudget 1400` (kcal per dag)
- [x] Les 266: rekenhulp `vetbudget 1400` (kcal per dag)
- [x] Les 267: rekenhulp `suikerklontjes 40` (gram suiker)
- [x] Les 268: rekenhulp `biercalorieen 2` (glazen bier)
- [x] Les 269: rekenhulp `wandelcalorieen 30` (wandelminuten)
- [x] Les 270: rekenhulp `roeicalorieen 30` (roeiminuten)
- [x] Les 271: rekenhulp `fietscalorieen 30` (fietsminuten)
- [x] Les 272: rekenhulp `trapcalorieen 10` (trapminuten)
- [x] Les 273: rekenhulp `huishoudcalorieen 60` (huishoudminuten)
- [x] Les 274: rekenhulp `gewichtperweek 91 6` (gewicht kg en weken)
- [x] Les 275: rekenhulp `dagendoel 500` (gram verlies per week)
- [x] Les 276: rekenhulp `maandkostenjaar 50` (euro per maand)
- [x] Les 277: rekenhulp `jaarkostenmaand 600` (euro per jaar)
- [x] Les 278: rekenhulp `dividendnetto 1000` (bruto dividend euro)
- [x] Les 279: rekenhulp `dividendmaand 1274` (netto dividend per jaar)
- [x] Les 280: rekenhulp `spaarpermaand 1200 12` (doel euro en maanden)
- [x] Les 281: rekenhulp `spaarperweek 520 52` (doel euro en weken)
- [x] Les 282: rekenhulp `rentejaar 1000 3` (bedrag en procent)
- [x] Les 283: rekenhulp `kortingprijs 100 20` (prijs en procent korting)
- [x] Les 284: rekenhulp `btwprijs 100` (prijs zonder btw)
- [x] Les 285: rekenhulp `btwexcl 121` (prijs met btw)
- [x] Les 286: rekenhulp `fooi 50 10` (bedrag en procent)
- [x] Les 287: rekenhulp `delenrekening 60 4` (bedrag en personen)
- [x] Les 288: rekenhulp `kmperuur 30 60` (km en minuten)
- [x] Les 289: rekenhulp `minutenperkm 30 5` (minuten en km)
- [x] Les 290: rekenhulp `literverbruik 40 500` (liters en km)
- [x] Les 291: rekenhulp `stroomverbruik 100 10` (watt en uren)
- [x] Les 292: rekenhulp `gradenfahrenheit 20` (graden Celsius)
- [x] Les 293: rekenhulp `gradencelsius 68` (graden Fahrenheit)
- [x] Les 294: rekenhulp `kilonaarpond 91` (kilo)
- [x] Les 295: rekenhulp `pondnaarkilo 200` (pond)
- [x] Les 296: rekenhulp `cmnaarinch 180` (centimeter)
- [x] Les 297: rekenhulp `inchnaarcm 70` (inch)
- [x] Les 298: rekenhulp `minutennaarseconden 5` (minuten)
- [x] Les 299: rekenhulp `urennaardagen 72` (uren)
- [x] Les 300: rekenhulp `wekennaardagen 6` (weken)

### Batch 7: lessen 301-350, bestanden-rapporten

Over alle mappen heen, alleen lezen.

- [x] Les 301: `aantalmappen`
- [x] Les 302: `aantalbestandenalle`
- [x] Les 303: `bestandenpermap`
- [x] Les 304: `volstemap`
- [x] Les 305: `leegstemap`
- [x] Les 306: `grootstebestand`
- [x] Les 307: `kleinstebestand`
- [x] Les 308: `totaaltekensbestanden`
- [x] Les 309: `gemiddeldebestandsgrootte`
- [x] Les 310: `langstebestandsnaam`
- [x] Les 311: `kortstebestandsnaam`
- [x] Les 312: `zoekinbestanden`
- [x] Les 313: `bestandenmetcijfer`
- [x] Les 314: `bestandenmetklinker`
- [x] Les 315: `alfabetischeerstebestand`
- [x] Les 316: `alfabetischlaatstebestand`
- [x] Les 317: `programmasalle`
- [x] Les 318: `codealle`
- [x] Les 319: `tekstbestanden`
- [x] Les 320: `vrijeplekbestanden`
- [x] Les 321: `vrijeplekmappen`
- [x] Les 322: `huidigemappad`
- [x] Les 323: `mapmetmeestetekens`
- [x] Les 324: `mapmetminstetekens`
- [x] Les 325: `bestandeninstart`
- [x] Les 326: `bestandenbuitenstart`
- [x] Les 327: `dubbelenamen`
- [x] Les 328: `uniekebestandsnamen`
- [x] Les 329: `bestandenzonderinhoud`
- [x] Les 330: `bestandenmetinhoud`
- [x] Les 331: `langstewoordbestanden`
- [x] Les 332: `totaalwoordenbestanden`
- [x] Les 333: `gemiddeldwoordenperbestand`
- [x] Les 334: `bestandenmetpunt`
- [x] Les 335: `bestandenmeta`
- [x] Les 336: `bestandenmete`
- [x] Les 337: `bestandenmeti`
- [x] Les 338: `bestandenmeto`
- [x] Les 339: `bestandenmetu`
- [x] Les 340: `programmaspermap`
- [x] Les 341: `codepermap`
- [x] Les 342: `tekenspermap`
- [x] Les 343: `gemiddeldbestandenpermap`
- [x] Les 344: `grootsteprogrammaalle`
- [x] Les 345: `grootstecodealle`
- [x] Les 346: `kleinsteprogrammaalle`
- [x] Les 347: `kleinstecodealle`
- [x] Les 348: `naamlijstalle`
- [x] Les 349: `maplijst`
- [x] Les 350: `zoekbestandalle`

### Batch 8: lessen 351-400, kleur-presets

Nu 100 presets in totaal. `preset lijst` toont ze,
`preset roodmetal` zet er een aan, `grafisch` toont het.
Het echte logo blijft dik zwart met gevuld klavertjevier.

- [x] Les 351: kleur-preset `roodmetal`
- [x] Les 352: kleur-preset `roodlicht`
- [x] Les 353: kleur-preset `rooddonker`
- [x] Les 354: kleur-preset `roodzacht`
- [x] Les 355: kleur-preset `roodfel`
- [x] Les 356: kleur-preset `blauwmetal`
- [x] Les 357: kleur-preset `blauwlicht`
- [x] Les 358: kleur-preset `blauwdonker`
- [x] Les 359: kleur-preset `blauwzacht`
- [x] Les 360: kleur-preset `blauwfel`
- [x] Les 361: kleur-preset `groenmetal`
- [x] Les 362: kleur-preset `groenlicht`
- [x] Les 363: kleur-preset `groendonker`
- [x] Les 364: kleur-preset `groenzacht`
- [x] Les 365: kleur-preset `groenfel`
- [x] Les 366: kleur-preset `paarsmetal`
- [x] Les 367: kleur-preset `paarslicht`
- [x] Les 368: kleur-preset `paarsdonker`
- [x] Les 369: kleur-preset `paarszacht`
- [x] Les 370: kleur-preset `paarsfel`
- [x] Les 371: kleur-preset `oranjemetal`
- [x] Les 372: kleur-preset `oranjelicht`
- [x] Les 373: kleur-preset `oranjedonker`
- [x] Les 374: kleur-preset `oranjezacht`
- [x] Les 375: kleur-preset `oranjefel`
- [x] Les 376: kleur-preset `rozemetal`
- [x] Les 377: kleur-preset `rozelicht`
- [x] Les 378: kleur-preset `rozedonker`
- [x] Les 379: kleur-preset `rozezacht`
- [x] Les 380: kleur-preset `rozefel`
- [x] Les 381: kleur-preset `turkooismetal`
- [x] Les 382: kleur-preset `turkooislicht`
- [x] Les 383: kleur-preset `turkooisdonker`
- [x] Les 384: kleur-preset `turkooiszacht`
- [x] Les 385: kleur-preset `turkooisfel`
- [x] Les 386: kleur-preset `goudmetal`
- [x] Les 387: kleur-preset `goudlicht`
- [x] Les 388: kleur-preset `gouddonker`
- [x] Les 389: kleur-preset `goudzacht`
- [x] Les 390: kleur-preset `goudfel`
- [x] Les 391: kleur-preset `zilvermetal`
- [x] Les 392: kleur-preset `zilverlicht`
- [x] Les 393: kleur-preset `zilverdonker`
- [x] Les 394: kleur-preset `zilverzacht`
- [x] Les 395: kleur-preset `zilverfel`
- [x] Les 396: kleur-preset `zwartmetal`
- [x] Les 397: kleur-preset `zwartlicht`
- [x] Les 398: kleur-preset `zwartdonker`
- [x] Les 399: kleur-preset `zwartzacht`
- [x] Les 400: kleur-preset `zwartfel`

### Batch 9: lessen 401-450, veiligheid en internet

`veiligcheck lijst` toont alle lessen.
`veiligcheck wachtwoordsterkte <woord>` rekent alleen;
het wachtwoord wordt nooit bewaard of getoond.

- [x] Les 401: veiligheid `wachtwoordsterkte`
- [x] Les 402: veiligheid `tweestaps`
- [x] Les 403: veiligheid `phishing`
- [x] Les 404: veiligheid `spam`
- [x] Les 405: veiligheid `nepwebsite`
- [x] Les 406: veiligheid `httpsslot`
- [x] Les 407: veiligheid `certificaatcontrole`
- [x] Les 408: veiligheid `updates`
- [x] Les 409: veiligheid `backupregel`
- [x] Les 410: veiligheid `openbaarwifi`
- [x] Les 411: veiligheid `vpn`
- [x] Les 412: veiligheid `cookies`
- [x] Les 413: veiligheid `tracking`
- [x] Les 414: veiligheid `privacy`
- [x] Les 415: veiligheid `deelgegevens`
- [x] Les 416: veiligheid `fotodelen`
- [x] Les 417: veiligheid `locatiedelen`
- [x] Les 418: veiligheid `wachtwoordhergebruik`
- [x] Les 419: veiligheid `wachtwoordmanager`
- [x] Les 420: veiligheid `pincode`
- [x] Les 421: veiligheid `slotcode`
- [x] Les 422: veiligheid `schermvergrendeling`
- [x] Les 423: veiligheid `antivirus`
- [x] Les 424: veiligheid `firewallregel`
- [x] Les 425: veiligheid `bijlage`
- [x] Les 426: veiligheid `linkcontroleren`
- [x] Les 427: veiligheid `afzendercontroleren`
- [x] Les 428: veiligheid `bankmail`
- [x] Les 429: veiligheid `pakketmail`
- [x] Les 430: veiligheid `prijsvraag`
- [x] Les 431: veiligheid `temooi`
- [x] Les 432: veiligheid `urgentie`
- [x] Les 433: veiligheid `geheimhouding`
- [x] Les 434: veiligheid `vreemdeapp`
- [x] Les 435: veiligheid `appmachtigingen`
- [x] Les 436: veiligheid `microfoon`
- [x] Les 437: veiligheid `camera`
- [x] Les 438: veiligheid `contacten`
- [x] Les 439: veiligheid `bestandenmachtiging`
- [x] Les 440: veiligheid `versleuteldechat`
- [x] Les 441: veiligheid `e2e`
- [x] Les 442: veiligheid `metadata`
- [x] Les 443: veiligheid `ipverbergen`
- [x] Les 444: veiligheid `dnsveilig`
- [x] Les 445: veiligheid `browserupdate`
- [x] Les 446: veiligheid `extensies`
- [x] Les 447: veiligheid `downloadbron`
- [x] Les 448: veiligheid `usbvreemd`
- [x] Les 449: veiligheid `qr`
- [x] Les 450: veiligheid `socialengineering`

### Batch 10: lessen 451-500, Alissa kent Geert en Coldmania

`alissakent lijst` toont alle onderwerpen.
Eerlijk over wat nog niet kan: Windows/Mac-programma's
en coldmania.be echt openen komen later.

- [x] Les 451: Alissa kent `wiebenje`
- [x] Les 452: Alissa kent `wieisgeert`
- [x] Les 453: Alissa kent `coldmania`
- [x] Les 454: Alissa kent `sirmemesalot`
- [x] Les 455: Alissa kent `grafhumor`
- [x] Les 456: Alissa kent `tijdlijn`
- [x] Les 457: Alissa kent `leden`
- [x] Les 458: Alissa kent `berichten`
- [x] Les 459: Alissa kent `meldingen`
- [x] Les 460: Alissa kent `dividendtracker`
- [x] Les 461: Alissa kent `kalender`
- [x] Les 462: Alissa kent `kleurkiezen`
- [x] Les 463: Alissa kent `profielfoto`
- [x] Les 464: Alissa kent `eigenaar`
- [x] Les 465: Alissa kent `moderator`
- [x] Les 466: Alissa kent `logo`
- [x] Les 467: Alissa kent `thelema`
- [x] Les 468: Alissa kent `klavertjevier`
- [x] Les 469: Alissa kent `metal`
- [x] Les 470: Alissa kent `azerty`
- [x] Les 471: Alissa kent `vlaams`
- [x] Les 472: Alissa kent `vrouwenstem`
- [x] Les 473: Alissa kent `kleinzusje`
- [x] Les 474: Alissa kent `muse`
- [x] Les 475: Alissa kent `jarvis`
- [x] Les 476: Alissa kent `programmadraaien`
- [x] Les 477: Alissa kent `bytecode`
- [x] Les 478: Alissa kent `eigenprogramma`
- [x] Les 479: Alissa kent `machinecode`
- [x] Les 480: Alissa kent `windowsprogramma`
- [x] Les 481: Alissa kent `macprogramma`
- [x] Les 482: Alissa kent `internetingeert`
- [x] Les 483: Alissa kent `coldmaniaopenen`
- [x] Les 484: Alissa kent `downloadusb`
- [x] Les 485: Alissa kent `installeren`
- [x] Les 486: Alissa kent `bewaren`
- [x] Les 487: Alissa kent `herstart`
- [x] Les 488: Alissa kent `slotcode`
- [x] Les 489: Alissa kent `gewichtdoel`
- [x] Les 490: Alissa kent `caloriebudget`
- [x] Les 491: Alissa kent `water`
- [x] Les 492: Alissa kent `stappen`
- [x] Les 493: Alissa kent `roeien`
- [x] Les 494: Alissa kent `aquarium`
- [x] Les 495: Alissa kent `planten`
- [x] Les 496: Alissa kent `taken`
- [x] Les 497: Alissa kent `agenda`
- [x] Les 498: Alissa kent `boodschappen`
- [x] Les 499: Alissa kent `notities`
- [x] Les 500: Alissa kent `aandelen`

## 500-lessenreeks klaar

Alle 500 lessen zijn gebouwd, getest in QEMU
(AZERTY Belgie) en per batch van 50 gepusht.

## Nog eens 500 lessen (501-1000)

Voortbouwen op de eerste 500, in batches van 50.

### Batch 1 (lessen 501-550): 50 nieuwe uiterlijk-presets

- [x] Les 501: Preset `bergrust`
- [x] Les 502: Preset `bergvuur`
- [x] Les 503: Preset `berglicht`
- [x] Les 504: Preset `bergdroom`
- [x] Les 505: Preset `bergkracht`
- [x] Les 506: Preset `rivierrust`
- [x] Les 507: Preset `riviervuur`
- [x] Les 508: Preset `rivierlicht`
- [x] Les 509: Preset `rivierdroom`
- [x] Les 510: Preset `rivierkracht`
- [x] Les 511: Preset `woestijnrust`
- [x] Les 512: Preset `woestijnvuur`
- [x] Les 513: Preset `woestijnlicht`
- [x] Les 514: Preset `woestijndroom`
- [x] Les 515: Preset `woestijnkracht`
- [x] Les 516: Preset `junglerust`
- [x] Les 517: Preset `junglevuur`
- [x] Les 518: Preset `junglelicht`
- [x] Les 519: Preset `jungledroom`
- [x] Les 520: Preset `junglekracht`
- [x] Les 521: Preset `poolrust`
- [x] Les 522: Preset `poolvuur`
- [x] Les 523: Preset `poollicht`
- [x] Les 524: Preset `pooldroom`
- [x] Les 525: Preset `poolkracht`
- [x] Les 526: Preset `vulkaanrust`
- [x] Les 527: Preset `vulkaanvuur`
- [x] Les 528: Preset `vulkaanlicht`
- [x] Les 529: Preset `vulkaandroom`
- [x] Les 530: Preset `vulkaankracht`
- [x] Les 531: Preset `eilandrust`
- [x] Les 532: Preset `eilandvuur`
- [x] Les 533: Preset `eilandlicht`
- [x] Les 534: Preset `eilanddroom`
- [x] Les 535: Preset `eilandkracht`
- [x] Les 536: Preset `stadrust`
- [x] Les 537: Preset `stadvuur`
- [x] Les 538: Preset `stadlicht`
- [x] Les 539: Preset `staddroom`
- [x] Les 540: Preset `stadkracht`
- [x] Les 541: Preset `dorprust`
- [x] Les 542: Preset `dorpvuur`
- [x] Les 543: Preset `dorplicht`
- [x] Les 544: Preset `dorpdroom`
- [x] Les 545: Preset `dorpkracht`
- [x] Les 546: Preset `ruimterust`
- [x] Les 547: Preset `ruimtevuur`
- [x] Les 548: Preset `ruimtelicht`
- [x] Les 549: Preset `ruimtedroom`
- [x] Les 550: Preset `ruimtekracht`

### Open-source stukken en ideeën (bronnen en licenties)

Geert kopieert geen heel ander besturingssysteem en geen
gesloten Windows- of macOS-code. Waar een echt stuk
nuttig is, bouwen we het zelf in Coldcore na, op basis
van openbare specificaties en vrij te gebruiken
algoritmes, met bronvermelding hier en in de code:

- PCI-configuratie, ATA-schijf, PS/2-toetsenbord/muis
  en VGA-framebuffer: nagebouwd naar de openbare
  hardware-specificaties (PCI-SIG, ATA/ATAPI, IBM PS/2,
  VGA), eigen code in `kernel/kernel.c`.
- SHA-256 (FIPS 180-4), ChaCha20-Poly1305 (RFC 8439),
  X25519 (RFC 7748), Ed25519 (RFC 8032), DNS (RFC 1035),
  TCP (RFC 793) en TLS 1.3 (RFC 8446): algoritmes en
  testvectoren uit de IETF/NIST-publicaties, eigen
  implementatie in Coldcore.
- Nieuwe lessen voegen alleen stukken toe waarvan de
  licentie dat toelaat (publiek domein, BSD/MIT-achtig
  of een openbare specificatie), altijd aangepast aan
  Coldcore en hier gedocumenteerd.

### Batch 2 (lessen 551-600): 50 bytecode-bewerkingen met CRC-32, FNV-1a en xorshift

- [x] Les 551: Bytecode `tel3` op register A
- [x] Les 552: Bytecode `tel7` op register A
- [x] Les 553: Bytecode `tel25` op register A
- [x] Les 554: Bytecode `tel250` op register A
- [x] Les 555: Bytecode `min3` op register A
- [x] Les 556: Bytecode `min7` op register A
- [x] Les 557: Bytecode `min25` op register A
- [x] Les 558: Bytecode `min250` op register A
- [x] Les 559: Bytecode `maal3` op register A
- [x] Les 560: Bytecode `maal6` op register A
- [x] Les 561: Bytecode `maal7` op register A
- [x] Les 562: Bytecode `maal25` op register A
- [x] Les 563: Bytecode `deel3` op register A
- [x] Les 564: Bytecode `deel6` op register A
- [x] Les 565: Bytecode `deel7` op register A
- [x] Les 566: Bytecode `deel25` op register A
- [x] Les 567: Bytecode `rest3` op register A
- [x] Les 568: Bytecode `rest7` op register A
- [x] Les 569: Bytecode `rest25` op register A
- [x] Les 570: Bytecode `rest250` op register A
- [x] Les 571: Bytecode `kwadraatplus2` op register A
- [x] Les 572: Bytecode `kwadraatmin2` op register A
- [x] Les 573: Bytecode `verdubbelplus2` op register A
- [x] Les 574: Bytecode `verdubbelmin2` op register A
- [x] Les 575: Bytecode `driedubbelplus2` op register A
- [x] Les 576: Bytecode `driedubbelmin2` op register A
- [x] Les 577: Bytecode `helftmin1` op register A
- [x] Les 578: Bytecode `derdemin1` op register A
- [x] Les 579: Bytecode `afrondvijfentwintig` op register A
- [x] Les 580: Bytecode `vijftal` op register A
- [x] Les 581: Bytecode `tienduizendtallen` op register A
- [x] Les 582: Bytecode `honderdduizendtallen` op register A
- [x] Les 583: Bytecode `begrens10` op register A
- [x] Les 584: Bytecode `begrens500` op register A
- [x] Les 585: Bytecode `begrens10000` op register A
- [x] Les 586: Bytecode `minstens100` op register A
- [x] Les 587: Bytecode `hoogstens1000` op register A
- [x] Les 588: Bytecode `macht5` op register A
- [x] Les 589: Bytecode `macht6` op register A
- [x] Les 590: Bytecode `wortelmin1` op register A
- [x] Les 591: Bytecode `omkeermin1` op register A
- [x] Les 592: Bytecode `positiefmin1` op register A
- [x] Les 593: Bytecode `productcijfers` op register A
- [x] Les 594: Bytecode `aantalcijfers` op register A
- [x] Les 595: Bytecode `omkeercijfers` op register A
- [x] Les 596: Bytecode `crc32byte` op register A
- [x] Les 597: Bytecode `fnv1abyte` op register A
- [x] Les 598: Bytecode `xorshift` op register A
- [x] Les 599: Bytecode `lcgvolgende` op register A
- [x] Les 600: Bytecode `checksumbyte` op register A

Bronnen batch 2: CRC-32 (IEEE 802.3), FNV-1a (publiek domein),
xorshift32 (Marsaglia, publiek domein); eigen implementatie.

### Batch 3 (lessen 601-650): 50 bytecode tekst/register met Base64 en UTF-8

- [x] Les 601: Bytecode `telpunten`
- [x] Les 602: Bytecode `telletters`
- [x] Les 603: Bytecode `telhoofdletters`
- [x] Les 604: Bytecode `telkleineletters`
- [x] Les 605: Bytecode `teluitroep`
- [x] Les 606: Bytecode `telvraagtekens`
- [x] Les 607: Bytecode `telkommas`
- [x] Les 608: Bytecode `telstreepjes`
- [x] Les 609: Bytecode `kortstewoord`
- [x] Les 610: Bytecode `gemiddeldewoordlengte`
- [x] Les 611: Bytecode `eerstewoordlengte`
- [x] Les 612: Bytecode `laatstewoordlengte`
- [x] Les 613: Bytecode `bevatcijfer`
- [x] Les 614: Bytecode `bevatspatie`
- [x] Les 615: Bytecode `begintcijfer`
- [x] Les 616: Bytecode `eindigtcijfer`
- [x] Les 617: Bytecode `sorteerletters`
- [x] Les 618: Bytecode `uniekecijfers`
- [x] Les 619: Bytecode `dubbeleletters`
- [x] Les 620: Bytecode `spatiesweg`
- [x] Les 621: Bytecode `cijfersweg`
- [x] Les 622: Bytecode `lettersweg`
- [x] Les 623: Bytecode `puntenweg`
- [x] Les 624: Bytecode `driedubbeltekst`
- [x] Les 625: Bytecode `somac`
- [x] Les 626: Bytecode `somad`
- [x] Les 627: Bytecode `sombc`
- [x] Les 628: Bytecode `sombd`
- [x] Les 629: Bytecode `verschilac`
- [x] Les 630: Bytecode `verschilad`
- [x] Les 631: Bytecode `productac`
- [x] Les 632: Bytecode `productad`
- [x] Les 633: Bytecode `maxac`
- [x] Les 634: Bytecode `minac`
- [x] Les 635: Bytecode `gemiddeldeab`
- [x] Les 636: Bytecode `verhoogalle`
- [x] Les 637: Bytecode `verlaagalle`
- [x] Les 638: Bytecode `nulalle`
- [x] Les 639: Bytecode `verdubbelalle`
- [x] Les 640: Bytecode `geheugengemiddelde`
- [x] Les 641: Bytecode `geheugenmin`
- [x] Les 642: Bytecode `geheugennullen`
- [x] Les 643: Bytecode `hextekst`
- [x] Les 644: Bytecode `base64tekst`
- [x] Les 645: Bytecode `utf8geldig`
- [x] Les 646: Bytecode `crc32tekst`
- [x] Les 647: Bytecode `fnvtekst`
- [x] Les 648: Bytecode `sombytes`
- [x] Les 649: Bytecode `xorbytes`
- [x] Les 650: Bytecode `gemiddeldebyte`

Bronnen batch 3: Base64 (RFC 4648), UTF-8 (RFC 3629),
CRC-32/FNV-1a als batch 2; eigen implementatie.

### Batch 4 (lessen 651-700): 50 programma-rapporten deel 2

- [x] Les 651: Rapport `progmetanders`: programma's met 'anders'
- [x] Les 652: Rapport `progmetgroet`: programma's met 'groet'
- [x] Les 653: Rapport `progmetprogramma`: programma's met 'programma'
- [x] Les 654: Rapport `progmetcode`: programma's met 'code'
- [x] Les 655: Rapport `progmetmelk`: programma's met 'melk'
- [x] Les 656: Rapport `progmetwater`: programma's met 'water'
- [x] Les 657: Rapport `progmetgewicht`: programma's met 'gewicht'
- [x] Les 658: Rapport `progmetcalorie`: programma's met 'calorie'
- [x] Les 659: Rapport `progmettaak`: programma's met 'taak'
- [x] Les 660: Rapport `progmetagenda`: programma's met 'agenda'
- [x] Les 661: Rapport `progmetkoop`: programma's met 'koop'
- [x] Les 662: Rapport `progmetnotitie`: programma's met 'notitie'
- [x] Les 663: Rapport `progmetroutine`: programma's met 'routine'
- [x] Les 664: Rapport `progmetplant`: programma's met 'plant'
- [x] Les 665: Rapport `progmetsport`: programma's met 'sport'
- [x] Les 666: Rapport `progmetaquarium`: programma's met 'aquarium'
- [x] Les 667: Rapport `progmetstappen`: programma's met 'stappen'
- [x] Les 668: Rapport `progmetslaap`: programma's met 'slaap'
- [x] Les 669: Rapport `progmetbloeddruk`: programma's met 'bloeddruk'
- [x] Les 670: Rapport `progmetdividend`: programma's met 'dividend'
- [x] Les 671: Rapport `progmetkosten`: programma's met 'kosten'
- [x] Les 672: Rapport `progmetinternet`: programma's met 'internet'
- [x] Les 673: Rapport `progmetbrowser`: programma's met 'browser'
- [x] Les 674: Rapport `progmetveilig`: programma's met 'veilig'
- [x] Les 675: Rapport `progmetpreset`: programma's met 'preset'
- [x] Les 676: Rapport `progmetthema`: programma's met 'thema'
- [x] Les 677: Rapport `progmetachtergrond`: programma's met 'achtergrond'
- [x] Les 678: Rapport `progmetwidget`: programma's met 'widget'
- [x] Les 679: Rapport `progmethelp`: programma's met 'help'
- [x] Les 680: Rapport `progmethallo`: programma's met 'hallo'
- [x] Les 681: Rapport `progmetmuziek`: programma's met 'muziek'
- [x] Les 682: Rapport `progmetspel`: programma's met 'spel'
- [x] Les 683: Rapport `progmetkalender`: programma's met 'kalender'
- [x] Les 684: Rapport `progmetklok`: programma's met 'klok'
- [x] Les 685: Rapport `progmetreken`: programma's met 'reken'
- [x] Les 686: Rapport `progmetteken`: programma's met 'teken'
- [x] Les 687: Rapport `progmetbestand`: programma's met 'bestand'
- [x] Les 688: Rapport `progmetmap`: programma's met 'map'
- [x] Les 689: Rapport `progmetzoek`: programma's met 'zoek'
- [x] Les 690: Rapport `progmetvind`: programma's met 'vind'
- [x] Les 691: Rapport `progmetles`: programma's met 'les'
- [x] Les 692: Rapport `progmetleer`: programma's met 'leer'
- [x] Les 693: Rapport `progmetalissa`: programma's met 'alissa'
- [x] Les 694: Rapport `progmetcoldmania`: programma's met 'coldmania'
- [x] Les 695: Rapport `progmetgeert`: programma's met 'geert'
- [x] Les 696: Rapport `progmetmorgen`: programma's met 'morgen'
- [x] Les 697: Rapport `progmetvandaag`: programma's met 'vandaag'
- [x] Les 698: Rapport `progmetweek`: programma's met 'week'
- [x] Les 699: Rapport `progmetmaand`: programma's met 'maand'
- [x] Les 700: Rapport `progmetjaar`: programma's met 'jaar'

Extra driver-stappen batch 4: `apparaten` (PCI-lijst),
`usb` (USB-controller herkennen), `geluid` (geluidskaart
herkennen, pc-speaker eerlijk), `serieel` (COM1 16550).
Bronnen: openbare PCI- en 16550-specificaties, eigen code.

### Batch 5 (lessen 701-750): Alissa leert computers deel 2

- [x] Les 701: Alissa leert `algoritme`
- [x] Les 702: Alissa leert `variabele`
- [x] Les 703: Alissa leert `functie`
- [x] Les 704: Alissa leert `lus`
- [x] Les 705: Alissa leert `voorwaarde`
- [x] Les 706: Alissa leert `lijst`
- [x] Les 707: Alissa leert `string`
- [x] Les 708: Alissa leert `geheelgetal`
- [x] Les 709: Alissa leert `boolean`
- [x] Les 710: Alissa leert `debuggen`
- [x] Les 711: Alissa leert `testen`
- [x] Les 712: Alissa leert `versiebeheer`
- [x] Les 713: Alissa leert `git`
- [x] Les 714: Alissa leert `github`
- [x] Les 715: Alissa leert `openbron`
- [x] Les 716: Alissa leert `licentie`
- [x] Les 717: Alissa leert `api`
- [x] Les 718: Alissa leert `database`
- [x] Les 719: Alissa leert `json`
- [x] Les 720: Alissa leert `client`
- [x] Les 721: Alissa leert `protocol`
- [x] Les 722: Alissa leert `poort`
- [x] Les 723: Alissa leert `pakket`
- [x] Les 724: Alissa leert `switch`
- [x] Les 725: Alissa leert `modem`
- [x] Les 726: Alissa leert `glasvezel`
- [x] Les 727: Alissa leert `bluetooth`
- [x] Les 728: Alissa leert `nfc`
- [x] Les 729: Alissa leert `cache`
- [x] Les 730: Alissa leert `ssd`
- [x] Les 731: Alissa leert `hdd`
- [x] Les 732: Alissa leert `nvme`
- [x] Les 733: Alissa leert `moederbord`
- [x] Les 734: Alissa leert `grafischekaart`
- [x] Les 735: Alissa leert `voeding`
- [x] Les 736: Alissa leert `koeling`
- [x] Les 737: Alissa leert `ventilator`
- [x] Les 738: Alissa leert `virtualisatie`
- [x] Les 739: Alissa leert `container`
- [x] Les 740: Alissa leert `besturingssysteem`
- [x] Les 741: Alissa leert `interrupt`
- [x] Les 742: Alissa leert `stuurprogramma`
- [x] Les 743: Alissa leert `firmware`
- [x] Les 744: Alissa leert `kernelpanic`
- [x] Les 745: Alissa leert `terminal`
- [x] Les 746: Alissa leert `shell`
- [x] Les 747: Alissa leert `script`
- [x] Les 748: Alissa leert `logbestand`
- [x] Les 749: Alissa leert `foutmelding`
- [x] Les 750: Alissa leert `herstelmodus`

### Batch 6 (lessen 751-800): 50 rekenhulpen deel 2

- [x] Les 751: Rekenhulp `omtrekcirkel` (straal in cm)
- [x] Les 752: Rekenhulp `oppervlaktecirkel` (straal in cm)
- [x] Les 753: Rekenhulp `oppervlakterechthoek` (lengte en breedte cm)
- [x] Les 754: Rekenhulp `omtrekrechthoek` (lengte en breedte cm)
- [x] Les 755: Rekenhulp `inhoudkubus` (zijde in cm)
- [x] Les 756: Rekenhulp `procentvan` (bedrag en procent)
- [x] Les 757: Rekenhulp `promillevan` (bedrag en promille)
- [x] Les 758: Rekenhulp `breukprocent` (deel en geheel)
- [x] Les 759: Rekenhulp `gemiddelde2` (twee getallen)
- [x] Les 760: Rekenhulp `som1tot` (tel van 1 tot dit getal)
- [x] Les 761: Rekenhulp `kwadraatgetal` (getal)
- [x] Les 762: Rekenhulp `derdemacht` (getal)
- [x] Les 763: Rekenhulp `vierkantswortel` (getal)
- [x] Les 764: Rekenhulp `kubiekwortel` (getal)
- [x] Les 765: Rekenhulp `faculteit` (getal tot 12)
- [x] Les 766: Rekenhulp `priemgetal` (getal)
- [x] Les 767: Rekenhulp `evengetal` (getal)
- [x] Les 768: Rekenhulp `onevengetal` (getal)
- [x] Les 769: Rekenhulp `deelbaardoor` (getal en deler)
- [x] Les 770: Rekenhulp `ggddeler` (twee getallen)
- [x] Les 771: Rekenhulp `kgv` (twee getallen)
- [x] Les 772: Rekenhulp `waterperkg` (gewicht in kg)
- [x] Les 773: Rekenhulp `eiwitpermaaltijd` (gram eiwit per dag)
- [x] Les 774: Rekenhulp `calorieenpermaaltijd` (kcal per dag)
- [x] Les 775: Rekenhulp `maandhuurjaar` (huur per maand)
- [x] Les 776: Rekenhulp `weekkostenmaand` (kosten per week)
- [x] Les 777: Rekenhulp `dagkostenmaand` (kosten per dag)
- [x] Les 778: Rekenhulp `uurloonmaand` (uurloon en uren)
- [x] Les 779: Rekenhulp `weekloon` (uurloon en uren)
- [x] Les 780: Rekenhulp `jaarloon` (maandloon)
- [x] Les 781: Rekenhulp `belasting30` (bedrag)
- [x] Les 782: Rekenhulp `netto70` (bruto bedrag)
- [x] Les 783: Rekenhulp `secondenminuten` (seconden)
- [x] Les 784: Rekenhulp `minutenuren` (minuten)
- [x] Les 785: Rekenhulp `urenminuten` (uren)
- [x] Les 786: Rekenhulp `dagenuren` (dagen)
- [x] Les 787: Rekenhulp `wekenuren` (weken)
- [x] Les 788: Rekenhulp `maandendagen` (maanden)
- [x] Les 789: Rekenhulp `jarendagen` (jaren)
- [x] Les 790: Rekenhulp `kmnaarmijl` (kilometer)
- [x] Les 791: Rekenhulp `mijlnaarkm` (mijl)
- [x] Les 792: Rekenhulp `meternaarcm` (meter)
- [x] Les 793: Rekenhulp `cmnaarmm` (centimeter)
- [x] Les 794: Rekenhulp `liternaarmilliliter` (liter)
- [x] Les 795: Rekenhulp `kgnaargram` (kilo)
- [x] Les 796: Rekenhulp `gramnaarkg` (gram)
- [x] Les 797: Rekenhulp `tonnaarkg` (ton)
- [x] Les 798: Rekenhulp `gradenkelvin` (graden Celsius)
- [x] Les 799: Rekenhulp `kelvinnaarcelsius` (kelvin)
- [x] Les 800: Rekenhulp `snelheidms` (km per uur)

### Batch 7 (lessen 801-850): 50 bestanden-rapporten deel 2

- [x] Les 801: Rapport `naammetb`
- [x] Les 802: Rapport `naammetc`
- [x] Les 803: Rapport `naammetd`
- [x] Les 804: Rapport `naammetf`
- [x] Les 805: Rapport `naammetg`
- [x] Les 806: Rapport `naammeth`
- [x] Les 807: Rapport `naammetj`
- [x] Les 808: Rapport `naammetk`
- [x] Les 809: Rapport `naammetl`
- [x] Les 810: Rapport `naammetm`
- [x] Les 811: Rapport `naammetn`
- [x] Les 812: Rapport `naammetp`
- [x] Les 813: Rapport `naammetq`
- [x] Les 814: Rapport `naammetr`
- [x] Les 815: Rapport `naammets`
- [x] Les 816: Rapport `naammett`
- [x] Les 817: Rapport `naammetv`
- [x] Les 818: Rapport `naammetw`
- [x] Les 819: Rapport `naammetx`
- [x] Les 820: Rapport `naammetz`
- [x] Les 821: Rapport `naammet1`
- [x] Les 822: Rapport `naammet2`
- [x] Les 823: Rapport `naammet3`
- [x] Les 824: Rapport `naammet9`
- [x] Les 825: Rapport `naammet0`
- [x] Les 826: Rapport `inhoudmetzeg`
- [x] Les 827: Rapport `inhoudmetdraai`
- [x] Les 828: Rapport `inhoudmetals`
- [x] Les 829: Rapport `inhoudmetvraag`
- [x] Les 830: Rapport `inhoudmetzet`
- [x] Les 831: Rapport `inhoudmetherhaal`
- [x] Les 832: Rapport `inhoudmetzolang`
- [x] Les 833: Rapport `inhoudmetmelk`
- [x] Les 834: Rapport `inhoudmetwater`
- [x] Les 835: Rapport `inhoudmettaak`
- [x] Les 836: Rapport `inhoudmetagenda`
- [x] Les 837: Rapport `inhoudmetkoop`
- [x] Les 838: Rapport `inhoudmetnotitie`
- [x] Les 839: Rapport `inhoudmetgewicht`
- [x] Les 840: Rapport `inhoudmetcalorie`
- [x] Les 841: Rapport `inhoudmetroutine`
- [x] Les 842: Rapport `inhoudmetplant`
- [x] Les 843: Rapport `inhoudmetsport`
- [x] Les 844: Rapport `inhoudmethelp`
- [x] Les 845: Rapport `inhoudmethallo`
- [x] Les 846: Rapport `inhoudmetmuziek`
- [x] Les 847: Rapport `inhoudmetspel`
- [x] Les 848: Rapport `inhoudmetklok`
- [x] Les 849: Rapport `inhoudmetreken`
- [x] Les 850: Rapport `inhoudmetteken`

Extra bestandstools batch 7: `formaat` en `hexdump`
(met CRC-32, IEEE 802.3) over echte bestanden.

### Batch 8 (lessen 851-900): 50 kleur-presets deel 2

- [x] Les 851: Kleur-preset `geelmetal`
- [x] Les 852: Kleur-preset `geellicht`
- [x] Les 853: Kleur-preset `geeldonker`
- [x] Les 854: Kleur-preset `geelzacht`
- [x] Les 855: Kleur-preset `geelfel`
- [x] Les 856: Kleur-preset `bruinmetal`
- [x] Les 857: Kleur-preset `bruinlicht`
- [x] Les 858: Kleur-preset `bruindonker`
- [x] Les 859: Kleur-preset `bruinzacht`
- [x] Les 860: Kleur-preset `bruinfel`
- [x] Les 861: Kleur-preset `grijsmetal`
- [x] Les 862: Kleur-preset `grijslicht`
- [x] Les 863: Kleur-preset `grijsdonker`
- [x] Les 864: Kleur-preset `grijszacht`
- [x] Les 865: Kleur-preset `grijsfel`
- [x] Les 866: Kleur-preset `witmetal`
- [x] Les 867: Kleur-preset `witlicht`
- [x] Les 868: Kleur-preset `witdonker`
- [x] Les 869: Kleur-preset `witzacht`
- [x] Les 870: Kleur-preset `witfel`
- [x] Les 871: Kleur-preset `kopermetal`
- [x] Les 872: Kleur-preset `koperlicht`
- [x] Les 873: Kleur-preset `koperdonker`
- [x] Les 874: Kleur-preset `koperzacht`
- [x] Les 875: Kleur-preset `koperfel`
- [x] Les 876: Kleur-preset `bronsmetal`
- [x] Les 877: Kleur-preset `bronslicht`
- [x] Les 878: Kleur-preset `bronsdonker`
- [x] Les 879: Kleur-preset `bronszacht`
- [x] Les 880: Kleur-preset `bronsfel`
- [x] Les 881: Kleur-preset `mintmetal`
- [x] Les 882: Kleur-preset `mintlicht`
- [x] Les 883: Kleur-preset `mintdonker`
- [x] Les 884: Kleur-preset `mintzacht`
- [x] Les 885: Kleur-preset `mintfel`
- [x] Les 886: Kleur-preset `lavendelmetal`
- [x] Les 887: Kleur-preset `lavendellicht`
- [x] Les 888: Kleur-preset `lavendeldonker`
- [x] Les 889: Kleur-preset `lavendelzacht`
- [x] Les 890: Kleur-preset `lavendelfel`
- [x] Les 891: Kleur-preset `koraalmetal`
- [x] Les 892: Kleur-preset `koraallicht`
- [x] Les 893: Kleur-preset `koraaldonker`
- [x] Les 894: Kleur-preset `koraalzacht`
- [x] Les 895: Kleur-preset `koraalfel`
- [x] Les 896: Kleur-preset `ijsmetal`
- [x] Les 897: Kleur-preset `ijslicht`
- [x] Les 898: Kleur-preset `ijsdonker`
- [x] Les 899: Kleur-preset `ijszacht`
- [x] Les 900: Kleur-preset `ijsfel`

### Batch 9 (lessen 901-950): 50 veiligheid-lessen deel 2

- [x] Les 901: Veiligheid `wachtwoordzin`
- [x] Les 902: Veiligheid `herstelcodes`
- [x] Les 903: Veiligheid `inlogmeldingen`
- [x] Les 904: Veiligheid `sessiescontroleren`
- [x] Les 905: Veiligheid `apparatenlijst`
- [x] Les 906: Veiligheid `onbekendapparaat`
- [x] Les 907: Veiligheid `simkaart`
- [x] Les 908: Veiligheid `nummerovername`
- [x] Les 909: Veiligheid `telefoondiefstal`
- [x] Les 910: Veiligheid `schermtijd`
- [x] Les 911: Veiligheid `appupdates`
- [x] Les 912: Veiligheid `automatischeupdates`
- [x] Les 913: Veiligheid `reservekopietelefoon`
- [x] Les 914: Veiligheid `versleuteldebackup`
- [x] Les 915: Veiligheid `clouddelen`
- [x] Les 916: Veiligheid `linkdelen`
- [x] Les 917: Veiligheid `documentdelen`
- [x] Les 918: Veiligheid `schermdelen`
- [x] Les 919: Veiligheid `webcamafdekken`
- [x] Les 920: Veiligheid `microfoonlampje`
- [x] Les 921: Veiligheid `locatiegeschiedenis`
- [x] Les 922: Veiligheid `advertentieprofiel`
- [x] Les 923: Veiligheid `privemodus`
- [x] Les 924: Veiligheid `zoekgeschiedenis`
- [x] Les 925: Veiligheid `wachtwoordlek`
- [x] Les 926: Veiligheid `datadiefstal`
- [x] Les 927: Veiligheid `identiteitsdiefstal`
- [x] Les 928: Veiligheid `kopieidentiteit`
- [x] Les 929: Veiligheid `bankapp`
- [x] Les 930: Veiligheid `betaalverzoek`
- [x] Les 931: Veiligheid `tikkiefraude`
- [x] Les 932: Veiligheid `marktplaatsfraude`
- [x] Les 933: Veiligheid `verzendfraude`
- [x] Les 934: Veiligheid `liefdesfraude`
- [x] Les 935: Veiligheid `investeringsfraude`
- [x] Les 936: Veiligheid `nepadvertentie`
- [x] Les 937: Veiligheid `deepfake`
- [x] Les 938: Veiligheid `stemnabootsing`
- [x] Les 939: Veiligheid `wifinaam`
- [x] Les 940: Veiligheid `routerswachtwoord`
- [x] Les 941: Veiligheid `routerupdate`
- [x] Les 942: Veiligheid `gastnetwerk`
- [x] Les 943: Veiligheid `smarttv`
- [x] Les 944: Veiligheid `slimmebel`
- [x] Les 945: Veiligheid `robotstofzuiger`
- [x] Les 946: Veiligheid `gezondheidsapp`
- [x] Les 947: Veiligheid `bloeddrukdelen`
- [x] Les 948: Veiligheid `kindveilig`
- [x] Les 949: Veiligheid `pestenonline`
- [x] Les 950: Veiligheid `digitaleerfenis`

Extra controles batch 9: `ipcheck` (IPv4, RFC 791),
`maccheck`, `poortcheck` met bekende poorten.

### Batch 10 (lessen 951-1000): Alissa kent Geert deel 2

- [x] Les 951: Alissa kent `lessen1000`
- [x] Les 952: Alissa kent `presets200`
- [x] Les 953: Alissa kent `bytecodegroei`
- [x] Les 954: Alissa kent `alissaleert`
- [x] Les 955: Alissa kent `rekenhulpen`
- [x] Les 956: Alissa kent `bestandenrapporten`
- [x] Les 957: Alissa kent `veiligheid2`
- [x] Les 958: Alissa kent `opensource`
- [x] Les 959: Alissa kent `licentie`
- [x] Les 960: Alissa kent `mitlicentie`
- [x] Les 961: Alissa kent `bsdlicentie`
- [x] Les 962: Alissa kent `gpl`
- [x] Les 963: Alissa kent `publiekdomein`
- [x] Les 964: Alissa kent `rfc`
- [x] Les 965: Alissa kent `specificatie`
- [x] Les 966: Alissa kent `drivers`
- [x] Les 967: Alissa kent `usbcontroller`
- [x] Les 968: Alissa kent `geluidskaart`
- [x] Les 969: Alissa kent `serieel`
- [x] Les 970: Alissa kent `apparatenlijst`
- [x] Les 971: Alissa kent `formaat`
- [x] Les 972: Alissa kent `hexdump`
- [x] Les 973: Alissa kent `crc32`
- [x] Les 974: Alissa kent `base64`
- [x] Les 975: Alissa kent `utf8`
- [x] Les 976: Alissa kent `werkplek`
- [x] Les 977: Alissa kent `launchpad`
- [x] Les 978: Alissa kent `dock`
- [x] Les 979: Alissa kent `menubalk`
- [x] Les 980: Alissa kent `widget`
- [x] Les 981: Alissa kent `thema`
- [x] Les 982: Alissa kent `accent`
- [x] Les 983: Alissa kent `achtergrond`
- [x] Les 984: Alissa kent `cursor`
- [x] Les 985: Alissa kent `patroon`
- [x] Les 986: Alissa kent `begroeting`
- [x] Les 987: Alissa kent `snelkoppeling`
- [x] Les 988: Alissa kent `favoriet`
- [x] Les 989: Alissa kent `groep`
- [x] Les 990: Alissa kent `snelstart`
- [x] Les 991: Alissa kent `opstart`
- [x] Les 992: Alissa kent `startvolgorde`
- [x] Les 993: Alissa kent `meldingencentrum`
- [x] Les 994: Alissa kent `recenteprogrammas`
- [x] Les 995: Alissa kent `studio`
- [x] Les 996: Alissa kent `bibliotheek`
- [x] Les 997: Alissa kent `winkel`
- [x] Les 998: Alissa kent `monitor`
- [x] Les 999: Alissa kent `missie`
- [x] Les 1000: Alissa kent `spotlight`

## Nog eens 500 lessen klaar (501-1000)

Alle 500 nieuwe lessen zijn gebouwd, getest in QEMU
(AZERTY Belgie) en per batch van 50 gepusht.
Samen met de eerste reeks: 1000 lessen.
`lessen1000` toont het overzicht, `les1000 507`
doet een les meteen.

Open-source stukken in deze reeks, zelf nagebouwd
in Coldcore naar openbare bronnen: CRC-32
(IEEE 802.3), FNV-1a en xorshift32 (publiek domein),
Base64 (RFC 4648), UTF-8 (RFC 3629), IPv4-controle
(RFC 791), PCI-apparatenlijst en USB/geluid
herkennen (PCI-specificatie), serieel COM1
(16550 UART). Geen gesloten Windows/macOS-code,
geen heel ander OS gekopieerd.

Eerlijk over wat nog niet kan: een usb-stick echt
lezen, geluid zonder geluidskaart (pc-speaker
piept wel), Windows/Mac-programma's draaien en
coldmania.be echt openen komen later. Download
op de site blijft wachten tot Geert echt helemaal
klaar is.
