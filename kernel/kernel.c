/* Geert - met Coldcore als kernel
 *
 * Coldcore is het hart van Geert: het praat met de computer
 * zelf (scherm, toetsenbord, klok, netwerkkaart, geheugen).
 *
 * Opstartscherm zoals een iMac: groot "Hallo" in het midden,
 * daaronder "Geert". Daarna praat je met Alissa, je assistent (AZERTY België).
 * Commando's: help, over, tijd, datum, reken, kleur, naam, spel,
 *             notitie, taak, taken, klaar, weer, muziek, herstart,
 *             kalender, timer, tekening, dobbelsteen, munt,
 *             klok, stopwatch, steen-papier-schaar, compliment,
 *             bureaublad, agenda, koop, boodschappen, gekocht,
 *             map, mappen, ga, waar, bestand, bestanden, lees,
 *             coldmania, site, internet, netwerk, dns, zoek,
 *             browser, open, versleutel, ontsleutel, hash, https,
 *             toevalsgetal, willekeurig, sleutel,
 *             geheim, ongeheim, bewaak, controleer,
 *             knoei, certificaat, certificaat lees,
 *             handshake, x25519,
 *             handtekening, ed25519, ecdsa, keten, veilig,
 *             kernel, coldcore, logo, grafisch, muis, bewaar,
 *             slot, wachtwoord, instellingen, over mij,
 *             alissa, chat, gewicht, gewichten, grafiek,
 *             calorie, calorieen, kcal, vandaag, dagoverzicht,
 *             week, weekoverzicht, water, drink, slaap,
 *             bloeddruk, druk, routine, plant, planten,
 *             sport, roei, aquarium, aqua,
 *             herinnering, herinneringen, stappen, stap,
 *             vind, zoeken, geschiedenis, historiek,
 *             snel, alias, aandeel, aandelen,
 *             dividend, dividenden, kost, kosten,
 *             abonnement, abonnementen, wis, hallo, grap,
 *             spotlight, zoekprogramma, maak, draai,
 *             eigenprogrammas, mijnprogrammas, zeg,
 *             monitor, activiteit, taakbeheer,
 *             winkel, appstore, programmawinkel,
 *             installeer, verwijder, bibliotheek, mijnapps,
 *             studio, zet, variabelen, herhaal,
 *             groot, venster, centrum,
 *             bedieningspaneel, achtergrond,
 *             als, anders, vraag, zolang,
 *             draai in een programma (elkaar draaien),
 *             vast, snelkoppeling, icoon, opstart,
 *             meldingen, recent, thema, accent, widget,
             werkplek, info, hernoem, kopieerprogramma,
             backupprogramma, herstelprogramma,
             testprogramma, favoriet, groep,
             vindprogramma, programmastats, snelstart,
             later, logboek, rechten, maakcode,
 *             draaicode, code, exporteer, importeer,
 *             hoeken, schaduw, docklabels, dockstipjes,
 *             menubalk, begroeting, klokseconden,
 *             letterstijl, cursor, vergroting,
 *             debugcode, codeinfo, kopieercode,
 *             wiscode, startvolgorde,
 *             vensterrand, titellocatie, stoplicht,
 *             icoonvorm, patroon, begroetingkleur,
 *             klokformaat, datumstijl, dockgrootte,
 *             kaartenstijl, meldingenstijl, widgetstijl,
 *             vastlabels, menulabels, werkplekstart,
 *             versieprogramma, beschrijfprogramma,
 *             vergelijkprogramma, samenvoegprogramma,
 *             willekeurigprogramma, kaarttitel,
 *             titelbalkstijl, stoplichtgrootte, dockrand,
 *             dockglans, menulogo, klokpil,
 *             begroetingschaduw, alissapil,
 *             kaarttitelkleur, docklabelkleur,
 *             snelkoppelinggrootte, prikkertje,
 *             favorietster, meldingenkleur, widgetkleur,
 *             patroonkleur, patroongrootte, cursorgrootte,
 *             dockhoverlabel, telprogramma,
 *             langsteprogramma, kortsteprogramma,
 *             alfabetischprogramma, vindcode, telcode,
 *             langstecode, draaialleprogrammas,
 *             wisalleprogrammas, programmarapport
 * Aan de prompt: pijltje omhoog/omlaag bladert door
 * de geschiedenis en Tab vult een commando aan.
 */

typedef unsigned char  u8;
typedef unsigned short u16;

#define VGA_WIDTH  80
#define VGA_HEIGHT 25
static volatile u16 *const vga = (volatile u16 *)0xb8000;

/* Kleuren van het scherm (aanpasbaar met het commando 'kleur') */
static u8 attr_bg   = 0x00;  /* zwarte achtergrond, zoals macOS donker */
static u8 attr_text = 0x0f;  /* wit op zwart */
static u8 attr_soft = 0x07;  /* lichtgrijs op zwart */

static int cursor_x, cursor_y;
static void kopieer_tekst(char *doel, const char *bron, int max);

/* Naam van de gebruiker, onthouden tijdens de sessie */
static char gebruikersnaam[32] = "Geert";

/* Instellingen uit de setup-assistent (eerste opstart) */
static char kleur_naam[16] = "zwart";
static int opslag_bewaar(void);  /* les 10: bewaren op schijf */
static int opslag_geladen = 0;
static int wil_muziek = 1;
static int wil_grapjes = 1;
static int vrouwenstem = 1;  /* Geert koos een vrouwenstem */

static inline u8 inb(u16 port)
{
    u8 value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static inline void outb(u16 port, u8 value)
{
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

static void put_at(int x, int y, char c, u8 attr)
{
    if (x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT)
        return;
    vga[y * VGA_WIDTH + x] = (u16)((attr << 8) | (u8)c);
}

static void clear_screen(void)
{
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
        vga[i] = (u16)((attr_bg << 8) | ' ');
    cursor_x = 0;
    cursor_y = 0;
}

static int str_len(const char *s)
{
    int n = 0;
    while (s[n])
        n++;
    return n;
}

static void print_centered(int y, const char *s, u8 attr)
{
    int x = (VGA_WIDTH - str_len(s)) / 2;
    for (int i = 0; s[i]; i++)
        put_at(x + i, y, s[i], attr);
}

static void put_char(char c)
{
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x--;
            put_at(cursor_x, cursor_y, ' ', attr_text);
        }
    } else {
        put_at(cursor_x, cursor_y, c, attr_text);
        cursor_x++;
        if (cursor_x >= VGA_WIDTH) {
            cursor_x = 0;
            cursor_y++;
        }
    }
    if (cursor_y >= VGA_HEIGHT) {
        /* Scroll alles een regel omhoog */
        for (int y = 1; y < VGA_HEIGHT; y++)
            for (int x = 0; x < VGA_WIDTH; x++)
                vga[(y - 1) * VGA_WIDTH + x] = vga[y * VGA_WIDTH + x];
        for (int x = 0; x < VGA_WIDTH; x++)
            put_at(x, VGA_HEIGHT - 1, ' ', attr_text);
        cursor_y = VGA_HEIGHT - 1;
    }
}

static void print(const char *s)
{
    while (*s)
        put_char(*s++);
}

static void print_number(int n)
{
    char buf[12];
    int i = 0;
    if (n == 0) {
        put_char('0');
        return;
    }
    if (n < 0) {
        put_char('-');
        n = -n;
    }
    while (n > 0) {
        buf[i++] = (char)('0' + n % 10);
        n /= 10;
    }
    while (i > 0)
        put_char(buf[--i]);
}

static void print_number2(int n)
{
    put_char('0' + (n / 10) % 10);
    put_char('0' + n % 10);
}

/* Grote letters (5x7) voor H, A, L, O - elk bit is een blokje.
 * Geschaald x2 in de breedte en hoogte op het scherm. */
static const u8 font_hallo[5][7] = {
    /* H */ {0x11,0x11,0x11,0x1f,0x11,0x11,0x11},
    /* a */ {0x00,0x00,0x0e,0x11,0x1f,0x11,0x11},
    /* l */ {0x0c,0x04,0x04,0x04,0x04,0x04,0x0e},
    /* l */ {0x0c,0x04,0x04,0x04,0x04,0x04,0x0e},
    /* o */ {0x00,0x00,0x0e,0x11,0x11,0x11,0x0e},
};

static void draw_hallo(void)
{
    const int scale_x = 2, scale_y = 2;
    const int letter_w = 5 * scale_x + 2;       /* + spatie */
    const int total_w = letter_w * 5 - 2;
    const int start_x = (VGA_WIDTH - total_w) / 2;
    const int start_y = 2;

    for (int letter = 0; letter < 5; letter++) {
        for (int row = 0; row < 7; row++) {
            for (int col = 0; col < 5; col++) {
                if (font_hallo[letter][row] & (1 << (4 - col))) {
                    for (int dy = 0; dy < scale_y; dy++)
                        for (int dx = 0; dx < scale_x; dx++)
                            put_at(start_x + letter * letter_w + col * scale_x + dx,
                                   start_y + row * scale_y + dy,
                                   0xdb, attr_text); /* vol blokje */
                }
            }
        }
    }
}

/* AZERTY (België) toetsenbord, scancode set 1, zonder shift.
 * 0 = geen teken. */
static const char azerty_be[128] = {
    0,  27, '&','e','"','\'','(','-','e','!','c','a',')','=', '\b','\t',
    'a','z','e','r','t','y','u','i','o','p','^','$','\n', 0,  'q','s',
    'd','f','g','h','j','k','l','m','u','`', 0,  '*','w','x','c','v',
    'b','n',',',';',':','=', 0,  0,  0,  ' ',
    [0x56]='<',   /* toets naast W op AZERTY België (les 7) */
};

/* Met shift: cijfers op de bovenste rij en hoofdletters (AZERTY België) */
static const char azerty_be_shift[128] = {
    [0x02]='1', [0x03]='2', [0x04]='3', [0x05]='4', [0x06]='5',
    [0x07]='6', [0x08]='7', [0x09]='8', [0x0a]='9', [0x0b]='0',
    [0x0d]='+',
    [0x10]='A', [0x11]='Z', [0x12]='E', [0x13]='R', [0x14]='T',
    [0x15]='Y', [0x16]='U', [0x17]='I', [0x18]='O', [0x19]='P',
    [0x1e]='Q', [0x1f]='S', [0x20]='D', [0x21]='F', [0x22]='G',
    [0x23]='H', [0x24]='J', [0x25]='K', [0x26]='L', [0x27]='M',
    [0x2c]='W', [0x2d]='X', [0x2e]='C', [0x2f]='V', [0x30]='B',
    [0x31]='N', [0x32]='?', [0x33]='.', [0x34]='/', [0x35]='+',
    [0x56]='>',   /* shift + toets naast W (les 7) */
};

/* Speciale toetsen (pijltjes) krijgen een eigen code,
 * zodat lees_regel_met_geschiedenis ze herkent. */
#define TOETS_OMHOOG 1
#define TOETS_OMLAAG 2

static char keyboard_read(void)
{
    static int shift = 0;
    static int uitgebreid = 0;  /* vorige byte was 0xe0 */
    for (;;) {
        u8 status = inb(0x64);
        if (status & 1) {
            u8 scancode = inb(0x60);
            if (status & 0x20)
                continue;               /* muisbyte, geen toets */
            if (scancode == 0x2a || scancode == 0x36) {
                shift = 1;              /* shift ingedrukt */
                continue;
            }
            if (scancode == 0xaa || scancode == 0xb6) {
                shift = 0;              /* shift losgelaten */
                continue;
            }
            if (scancode == 0xe0) {
                uitgebreid = 1;         /* pijltje enz. volgt */
                continue;
            }
            if (uitgebreid) {
                uitgebreid = 0;
                if (scancode & 0x80)
                    continue;           /* pijltje losgelaten */
                if (scancode == 0x48)
                    return TOETS_OMHOOG;
                if (scancode == 0x50)
                    return TOETS_OMLAAG;
                if (scancode == 0x1c)
                    return '\n';       /* Enter op numeriek bord */
                continue;               /* andere speciale toets */
            }
            if (scancode & 0x80)
                continue;               /* toets losgelaten */
            /* Numeriek toetsenbord */
            switch (scancode) {
            case 0x47: return '7';
            case 0x48: return '8';
            case 0x49: return '9';
            case 0x4a: return '-';
            case 0x4b: return '4';
            case 0x4c: return '5';
            case 0x4d: return '6';
            case 0x4e: return '+';
            case 0x4f: return '1';
            case 0x50: return '2';
            case 0x51: return '3';
            case 0x52: return '0';
            case 0x53: return '.';
            case 0x37: return '*';
            }
            if (scancode < 128) {
                if (shift && azerty_be_shift[scancode])
                    return azerty_be_shift[scancode];
                if (azerty_be[scancode])
                    return azerty_be[scancode];
            }
        }
    }
}

/* Lees een regel van het toetsenbord, met echo en backspace */
static void lees_regel(char *buf, int max)
{
    int lengte = 0;
    for (;;) {
        char c = keyboard_read();
        if (c == '\n') {
            put_char('\n');
            break;
        } else if (c == '\b') {
            if (lengte > 0) {
                lengte--;
                put_char('\b');
            }
        } else if (c >= ' ' && c < 127 && lengte < max - 1) {
            buf[lengte++] = c;
            put_char(c);
        }
    }
    buf[lengte] = '\0';
}

static char klein(char c)
{
    if (c >= 'A' && c <= 'Z')
        return (char)(c - 'A' + 'a');
    return c;
}

/* Vergelijk zonder hoofdlettergevoeligheid */
static int str_equal_ci(const char *a, const char *b)
{
    int i = 0;
    while (a[i] && b[i]) {
        if (klein(a[i]) != klein(b[i])) return 0;
        i++;
    }
    return a[i] == b[i];
}

/* --- Commando-geschiedenis (nieuwe reeks, les 11) ---
 * Alissa onthoudt de laatste 20 commando's van deze
 * sessie. Met pijltje omhoog/omlaag blader je erdoor
 * aan de prompt, 'geschiedenis' toont de lijst en
 * '!!' doet het laatste commando opnieuw ('!3' nummer
 * 3, '!vind' het laatste dat met vind begint).
 * Bewust alleen in het geheugen: bewaar zet de
 * geschiedenis niet op schijf, en een slotcode-
 * commando komt er nooit in te staan. */
#define MAX_GESCHIEDENIS 20
#define GESCHIEDENIS_LENGTE 96
static char geschiedenis_lijst[MAX_GESCHIEDENIS]
                              [GESCHIEDENIS_LENGTE];
static int aantal_geschiedenis = 0;

static int geschiedenis_is_geheim(const char *cmd)
{
    char woord[16];
    int i = 0;
    while (*cmd == ' ')
        cmd++;
    while (cmd[i] && cmd[i] != ' ' && i < 15) {
        woord[i] = cmd[i];
        i++;
    }
    woord[i] = '\0';
    /* Slotcode nooit, en 'geschiedenis' zelf ook niet,
     * anders staat de lijst vol met zichzelf. */
    return str_equal_ci(woord, "slot") ||
           str_equal_ci(woord, "wachtwoord") ||
           str_equal_ci(woord, "geschiedenis") ||
           str_equal_ci(woord, "historiek");
}

static void geschiedenis_voeg_toe(const char *cmd)
{
    while (*cmd == ' ')
        cmd++;
    if (!*cmd || geschiedenis_is_geheim(cmd))
        return;
    if (aantal_geschiedenis > 0) {
        const char *laatste =
            geschiedenis_lijst[aantal_geschiedenis - 1];
        int i = 0;
        while (laatste[i] && cmd[i] && laatste[i] == cmd[i])
            i++;
        if (!laatste[i] && !cmd[i])
            return;             /* zelfde als vorige */
    }
    if (aantal_geschiedenis >= MAX_GESCHIEDENIS) {
        for (int i = 1; i < MAX_GESCHIEDENIS; i++)
            kopieer_tekst(geschiedenis_lijst[i - 1],
                          geschiedenis_lijst[i],
                          GESCHIEDENIS_LENGTE);
        aantal_geschiedenis = MAX_GESCHIEDENIS - 1;
    }
    kopieer_tekst(geschiedenis_lijst[aantal_geschiedenis],
                  cmd, GESCHIEDENIS_LENGTE);
    aantal_geschiedenis++;
}

static void geschiedenis_toon(const char *arg)
{
    if (str_equal_ci(arg, "wis")) {
        aantal_geschiedenis = 0;
        print("Geschiedenis gewist. Ik begin opnieuw, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    if (!aantal_geschiedenis) {
        print("Nog geen geschiedenis, ");
        print(gebruikersnaam);
        print(". Typ eerst een commando.\n");
        print("Daarna: pijltje omhoog = vorig commando.\n");
        return;
    }
    print("Je laatste commando's, ");
    print(gebruikersnaam);
    print(":\n");
    for (int i = 0; i < aantal_geschiedenis; i++) {
        print("  ");
        print_number(i + 1);
        print(". ");
        print(geschiedenis_lijst[i]);
        put_char('\n');
    }
    print("Pijltje omhoog/omlaag bladert aan de prompt.\n");
    print("!! = laatste opnieuw, !");
    print_number(aantal_geschiedenis);
    print(" = nummer, geschiedenis wis = leeg.\n");
}

/* '!!', '!3' of '!vind' herhalen. Geeft 1 als gevonden
 * (uit gevuld), -1 als het een herhaling is die niet
 * bestaat, 0 als het geen herhaling is. */
static int geschiedenis_herhaling(const char *cmd,
                                  char *uit, int max)
{
    while (*cmd == ' ')
        cmd++;
    /* 'opnieuw', 'opnieuw 3' en 'opnieuw vind' mogen
     * ook, voor wie de !-toets niet vindt. */
    if (cmd[0] != '!') {
        const char *woord = "opnieuw";
        int i = 0;
        while (woord[i] && klein(cmd[i]) == woord[i])
            i++;
        if (woord[i] || (cmd[i] && cmd[i] != ' '))
            return 0;
        cmd += i;
        while (*cmd == ' ')
            cmd++;
        if (!aantal_geschiedenis)
            return -1;
        if (!*cmd) {
            kopieer_tekst(uit,
                geschiedenis_lijst[aantal_geschiedenis - 1],
                max);
            return 1;
        }
        /* Maak er intern '!...' van en ga verder */
        char samen[GESCHIEDENIS_LENGTE];
        samen[0] = '!';
        kopieer_tekst(samen + 1, cmd, sizeof(samen) - 1);
        return geschiedenis_herhaling(samen, uit, max);
    }
    if (!cmd[1])
        return 0;
    if (!aantal_geschiedenis)
        return -1;
    if (cmd[1] == '!' && !cmd[2]) {
        kopieer_tekst(uit,
            geschiedenis_lijst[aantal_geschiedenis - 1], max);
        return 1;
    }
    int alleen_cijfers = 1;
    int nummer = 0;
    for (int i = 1; cmd[i]; i++) {
        if (cmd[i] < '0' || cmd[i] > '9') {
            alleen_cijfers = 0;
            break;
        }
        nummer = nummer * 10 + (cmd[i] - '0');
    }
    if (alleen_cijfers) {
        if (nummer < 1 || nummer > aantal_geschiedenis)
            return -1;
        kopieer_tekst(uit, geschiedenis_lijst[nummer - 1],
                      max);
        return 1;
    }
    /* Laatste commando dat met deze tekst begint */
    for (int i = aantal_geschiedenis - 1; i >= 0; i--) {
        int j = 0;
        while (cmd[1 + j] && geschiedenis_lijst[i][j] &&
               klein(cmd[1 + j]) ==
                   klein(geschiedenis_lijst[i][j]))
            j++;
        if (!cmd[1 + j]) {
            kopieer_tekst(uit, geschiedenis_lijst[i], max);
            return 1;
        }
    }
    return -1;
}

/* --- Tab-aanvulling (nieuwe reeks, les 12) ---
 * Typ een paar letters van een commando en druk op
 * Tab: Alissa vult het commando zelf aan. Past er
 * maar een commando bij, dan komt het er helemaal
 * te staan met een spatie erachter. Passen er meer
 * bij, dan vult ze aan tot het stuk dat ze allemaal
 * gemeen hebben; nog eens Tab toont de mogelijkheden
 * en daarna staat je regel weer klaar aan de prompt.
 * Hoofdletters maken niet uit. Alleen het eerste
 * woord (het commando zelf) wordt aangevuld. */
static const char *const commando_namen[] = {
    "help", "instellingen", "over", "kernel", "coldcore",
    "tijd", "datum", "reken", "kleur", "naam", "spel",
    "notitie", "taak", "taken", "klaar", "gewicht",
    "gewichten", "calorie", "kcal", "calorieen", "water",
    "drink", "slaap", "bloeddruk", "druk", "routine",
    "plant", "planten", "sport", "roei", "roeien",
    "aquarium", "aqua", "herinnering", "herinneringen",
    "stappen", "stap", "vind", "zoeken", "geschiedenis",
    "historiek", "snel", "alias", "aandeel",
    "aandelen", "dividend", "dividenden", "kost",
    "kosten", "abonnement", "abonnementen", "vandaag",
    "dagoverzicht", "week",
    "weekoverzicht", "weer", "muziek", "kalender",
    "timer", "tekening", "dobbelsteen", "munt", "klok",
    "stopwatch", "steen-papier-schaar", "sps",
    "compliment", "bureaublad", "alissa", "chat",
    "teken", "grafiek", "grafisch", "muis", "logo",
    "coldmania", "site", "internet", "netwerk", "dns",
    "zoek", "browser", "open", "versleutel", "ontsleutel",
    "hash", "https", "tls", "versleuteling",
    "toevalsgetal", "willekeurig", "toeval", "sleutel",
    "geheim", "ongeheim", "bewaak", "controleer",
    "knoei", "certificaat", "certificaten", "handshake",
    "x25519", "handtekening", "ed25519", "ecdsa", "p256",
    "keten", "vertrouwensketen", "veilig", "agenda",
    "koop", "boodschappen", "gekocht", "slot",
    "wachtwoord", "map", "mappen", "ga", "waar",
    "bestand", "bestanden", "lees", "bewaar", "opslag",
    "schijf", "herstart", "wis", "hallo", "grap",
    "programmas", "programma", "launchpad", "apps",
    "start", "missie", "draait", "stop", "opnieuw",
    "spotlight", "zoekprogramma", "maak",
    "maakprogramma", "draai", "eigenprogrammas",
    "mijnprogrammas", "zeg", "monitor", "activiteit",
    "taakbeheer", "winkel", "appstore",
    "programmawinkel", "installeer", "verwijder",
    "verwijderprogramma", "bibliotheek", "mijnapps",
    "studio", "zet", "variabelen", "herhaal",
    "groot", "venster", "centrum",
    "bedieningspaneel", "achtergrond", "als",
    "anders", "vraag", "zolang", "vast",
    "snelkoppeling", "icoon", "opstart",
    "meldingen", "recent", "thema", "accent",
    "widget", "werkplek", "info", "hernoem",
    "kopieerprogramma", "backupprogramma",
    "herstelprogramma", "testprogramma",
    "favoriet", "favorieten", "groep", "groepen",
    "vindprogramma", "programmastats",
    "statistieken", "snelstart", "later",
    "logboek", "rechten", "maakcode", "draaicode",
    "code", "exporteer", "importeer", "hoeken",
    "schaduw", "docklabels", "dockstipjes",
    "menubalk", "begroeting", "klokseconden",
    "letterstijl", "cursor", "vergroting",
    "debugcode", "codeinfo", "kopieercode",
    "wiscode", "startvolgorde", "vensterrand",
    "titellocatie", "stoplicht", "icoonvorm",
    "patroon", "begroetingkleur", "klokformaat",
    "datumstijl", "dockgrootte", "kaartenstijl",
    "meldingenstijl", "widgetstijl", "vastlabels",
    "menulabels", "werkplekstart", "versieprogramma",
    "beschrijfprogramma", "vergelijkprogramma",
    "samenvoegprogramma", "willekeurigprogramma",
    "kaarttitel", "titelbalkstijl",
    "stoplichtgrootte", "dockrand", "dockglans",
    "menulogo", "klokpil", "begroetingschaduw",
    "alissapil", "kaarttitelkleur", "docklabelkleur",
    "snelkoppelinggrootte", "prikkertje",
    "favorietster", "meldingenkleur", "widgetkleur",
    "patroonkleur", "patroongrootte", "cursorgrootte",
    "dockhoverlabel", "telprogramma",
    "langsteprogramma", "kortsteprogramma",
    "alfabetischprogramma", "vindcode", "telcode",
    "langstecode", "draaialleprogrammas",
    "wisalleprogrammas", "programmarapport", 0
};

/* --- Eigen snelcommando's (nieuwe reeks, les 13) ---
 * Met 'snel ochtend = vandaag' maak je je eigen
 * commando: daarna doet 'ochtend' precies wat
 * 'vandaag' doet. Extra tekst erachter mag ook:
 * 'snel melk = koop' en dan 'melk kaas' wordt
 * 'koop kaas'. 'snel' toont de lijst, 'snel wis
 * ochtend' wist er een en 'snel wis' wist alles.
 * Een snelcommando mag geen bestaand commando
 * overschrijven en niet naar slot/wachtwoord of
 * naar zichzelf wijzen. Tab vult snelcommando's
 * ook aan en 'bewaar' zet ze mee op schijf. */
#define MAX_SNEL 12
#define SNEL_NAAM_LENGTE 16
#define SNEL_DOEL_LENGTE 72
static char snel_namen[MAX_SNEL][SNEL_NAAM_LENGTE];
static char snel_doelen[MAX_SNEL][SNEL_DOEL_LENGTE];
static int aantal_snel = 0;

static int snel_is_ingebouwd(const char *naam)
{
    for (int i = 0; commando_namen[i]; i++)
        if (str_equal_ci(naam, commando_namen[i]))
            return 1;
    return 0;
}

static int snel_zoek(const char *naam)
{
    for (int i = 0; i < aantal_snel; i++)
        if (str_equal_ci(naam, snel_namen[i]))
            return i;
    return -1;
}

static int snel_naam_ok(const char *naam)
{
    int lengte = str_len(naam);
    if (lengte < 2 || lengte >= SNEL_NAAM_LENGTE)
        return 0;
    if (!((naam[0] >= 'a' && naam[0] <= 'z') ||
          (naam[0] >= 'A' && naam[0] <= 'Z')))
        return 0;
    for (int i = 1; naam[i]; i++) {
        char c = naam[i];
        if (!((c >= 'a' && c <= 'z') ||
              (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') || c == '-'))
            return 0;
    }
    return 1;
}

static int snel_doel_ok(const char *doel)
{
    char woord[24];
    int i = 0;
    if (!doel || !*doel || str_len(doel) >= SNEL_DOEL_LENGTE)
        return 0;
    while (doel[i] && doel[i] != ' ' && i < 23) {
        woord[i] = doel[i];
        i++;
    }
    woord[i] = '\0';
    if (doel[i] && doel[i] != ' ')
        return 0;               /* eerste woord te lang */
    for (int j = 0; doel[j]; j++)
        if (doel[j] == '|' || doel[j] == '\n')
            return 0;           /* past niet in opslag */
    return snel_is_ingebouwd(woord) &&
           !str_equal_ci(woord, "snel") &&
           !str_equal_ci(woord, "alias") &&
           !str_equal_ci(woord, "slot") &&
           !str_equal_ci(woord, "wachtwoord");
}

/* Zet een snelcommando in de lijst (nieuw of bijwerken).
 * Geeft 1 als het lukte, 0 als de lijst vol is. */
static int snel_zet(const char *naam, const char *doel)
{
    int plek = snel_zoek(naam);
    if (plek < 0) {
        if (aantal_snel >= MAX_SNEL)
            return 0;
        plek = aantal_snel++;
        kopieer_tekst(snel_namen[plek], naam,
                      SNEL_NAAM_LENGTE);
    }
    kopieer_tekst(snel_doelen[plek], doel, SNEL_DOEL_LENGTE);
    return 1;
}

static void snel_lijst(void)
{
    if (!aantal_snel) {
        print("Je hebt nog geen snelcommando's, ");
        print(gebruikersnaam);
        print(".\nMaak er een zo: snel ochtend = vandaag\n");
        print("Daarna doet 'ochtend' hetzelfde als ");
        print("'vandaag'.\n");
        return;
    }
    print("Je snelcommando's, ");
    print(gebruikersnaam);
    print(":\n");
    for (int i = 0; i < aantal_snel; i++) {
        print("  ");
        print(snel_namen[i]);
        print(" = ");
        print(snel_doelen[i]);
        put_char('\n');
    }
    print("Wissen: snel wis <naam>. Bewaar zet ze ");
    print("op schijf.\n");
}

static void snel_commando(const char *arg)
{
    char naam[24];
    int i = 0;
    while (arg[i] && arg[i] != ' ' && i < 23) {
        naam[i] = arg[i];
        i++;
    }
    naam[i] = '\0';
    const char *rest = arg + i;
    while (*rest == ' ')
        rest++;
    if (!naam[0]) {
        snel_lijst();
        return;
    }
    if (str_equal_ci(naam, "wis")) {
        if (!*rest) {
            print_number(aantal_snel);
            print(aantal_snel == 1 ?
                  " snelcommando gewist, " :
                  " snelcommando's gewist, ");
            print(gebruikersnaam);
            print(".\n");
            aantal_snel = 0;
            return;
        }
        char wis_naam[24];
        int j = 0;
        while (rest[j] && rest[j] != ' ' && j < 23) {
            wis_naam[j] = rest[j];
            j++;
        }
        wis_naam[j] = '\0';
        int plek = snel_zoek(wis_naam);
        if (plek < 0) {
            print("Snelcommando '");
            print(wis_naam);
            print("' heb je niet, ");
            print(gebruikersnaam);
            print(". Typ 'snel' voor de lijst.\n");
            return;
        }
        for (int k = plek + 1; k < aantal_snel; k++) {
            kopieer_tekst(snel_namen[k - 1], snel_namen[k],
                          SNEL_NAAM_LENGTE);
            kopieer_tekst(snel_doelen[k - 1], snel_doelen[k],
                          SNEL_DOEL_LENGTE);
        }
        aantal_snel--;
        print("Snelcommando '");
        print(wis_naam);
        print("' gewist.\n");
        return;
    }
    const char *doel = rest;
    if (doel[0] == '=') {
        doel++;
        while (*doel == ' ')
            doel++;
    } else if ((doel[0] == 'i' || doel[0] == 'I') &&
               (doel[1] == 's' || doel[1] == 'S') &&
               doel[2] == ' ') {
        doel += 3;
        while (*doel == ' ')
            doel++;
    }
    if (!*doel) {
        int plek = snel_zoek(naam);
        if (plek >= 0) {
            print(naam);
            print(" = ");
            print(snel_doelen[plek]);
            put_char('\n');
        } else {
            print("Zo maak je een snelcommando, ");
            print(gebruikersnaam);
            print(":\nsnel ochtend = vandaag\n");
            print("Typ 'snel' voor je lijst.\n");
        }
        return;
    }
    if (!snel_naam_ok(naam)) {
        print("Die naam kan niet, ");
        print(gebruikersnaam);
        print(". Gebruik 2 tot 15 letters, cijfers ");
        print("of -, beginnend met een letter.\n");
        return;
    }
    if (snel_is_ingebouwd(naam)) {
        print("'");
        print(naam);
        print("' is al een echt commando, ");
        print(gebruikersnaam);
        print(". Kies een andere naam.\n");
        return;
    }
    if (!snel_doel_ok(doel)) {
        print("Dat doel ken ik niet of mag niet, ");
        print(gebruikersnaam);
        print(".\nBegin met een echt commando, ");
        print("bijvoorbeeld: snel ochtend = vandaag\n");
        return;
    }
    int bestond = snel_zoek(naam) >= 0;
    if (!snel_zet(naam, doel)) {
        print("Je lijst is vol (");
        print_number(MAX_SNEL);
        print(" snelcommando's). Wis er eerst een ");
        print("met snel wis <naam>.\n");
        return;
    }
    print(bestond ? "Snelcommando bijgewerkt: " :
                    "Snelcommando gemaakt: ");
    print(naam);
    print(" = ");
    print(doel);
    print("\nTyp nu gewoon '");
    print(naam);
    print("'. Met 'bewaar' blijft het na herstart.\n");
}

/* Maak van een snelcommando + extra tekst het echte
 * commando. Geeft 1 als woord een snelcommando is. */
static int snel_uitbreiding(const char *woord,
                            const char *arg,
                            char *uit, int max)
{
    int plek = snel_zoek(woord);
    if (plek < 0)
        return 0;
    kopieer_tekst(uit, snel_doelen[plek], max);
    if (arg && *arg) {
        int n = str_len(uit);
        if (n < max - 1)
            uit[n++] = ' ';
        int j = 0;
        while (arg[j] && n < max - 1)
            uit[n++] = arg[j++];
        uit[n] = '\0';
    }
    return 1;
}

/* Alle namen voor Tab: eerst de ingebouwde commando's,
 * daarna je eigen snelcommando's. */
static const char *tab_naam(int i)
{
    int ingebouwd = 0;
    while (commando_namen[ingebouwd])
        ingebouwd++;
    if (i < ingebouwd)
        return commando_namen[i];
    i -= ingebouwd;
    if (i < aantal_snel)
        return snel_namen[i];
    return 0;
}

/* Begint naam met begin (zonder hoofdletters)? */
static int commando_begint_met(const char *naam, const char *begin)
{
    int i = 0;
    while (begin[i]) {
        if (klein(naam[i]) != klein(begin[i]))
            return 0;
        i++;
    }
    return 1;
}

/* Regel lezen aan de hoofd-prompt, met pijltje
 * omhoog/omlaag door de geschiedenis. Wat je al
 * getypt had komt terug als je weer omlaag bladert
 * tot voorbij het nieuwste commando. */
static void lees_regel_met_geschiedenis(char *buf, int max)
{
    int lengte = 0;
    int positie = aantal_geschiedenis;
    int start_x = cursor_x;
    int start_y = cursor_y;
    char concept[GESCHIEDENIS_LENGTE];
    concept[0] = '\0';
    buf[0] = '\0';
    for (;;) {
        char c = keyboard_read();
        if (c == '\t') {
            /* Tab: commando aanvullen (les 12). Alleen
             * het eerste woord; staat er al een spatie,
             * dan doet Tab niets. */
            int heeft_spatie = 0;
            for (int i = 0; i < lengte; i++)
                if (buf[i] == ' ')
                    heeft_spatie = 1;
            if (heeft_spatie)
                continue;
            if (!lengte) {
                print("\nTyp eerst een paar letters van een ");
                print("commando, dan Tab.\n");
                print("Bijvoorbeeld: ges + Tab = geschiedenis\n");
                print("> ");
                start_x = 2;
                start_y = cursor_y;
                continue;
            }
            int treffers = 0;
            const char *eerste = 0;
            int gemeen = 0;
            for (int i = 0; tab_naam(i); i++) {
                if (!commando_begint_met(tab_naam(i), buf))
                    continue;
                if (!eerste) {
                    eerste = tab_naam(i);
                    gemeen = str_len(eerste);
                } else {
                    int j = 0;
                    while (j < gemeen &&
                           eerste[j] == tab_naam(i)[j])
                        j++;
                    gemeen = j;
                }
                treffers++;
            }
            if (!treffers) {
                print("\n(geen commando dat met '");
                print(buf);
                print("' begint)\n> ");
                start_x = 2;
                start_y = cursor_y;
                print(buf);
                continue;
            }
            if (treffers == 1 || gemeen > lengte) {
                /* Aanvullen: oude letters wissen en de
                 * aangevulde tekst tekenen. Een enkel
                 * commando krijgt een spatie erachter. */
                char nieuw[32];
                int n = treffers == 1
                            ? str_len(eerste) : gemeen;
                if (n > 30)
                    n = 30;
                for (int i = 0; i < n; i++)
                    nieuw[i] = eerste[i];
                if (treffers == 1 && n < 31)
                    nieuw[n++] = ' ';
                nieuw[n] = '\0';
                for (int i = 0; i < lengte; i++)
                    put_char('\b');
                kopieer_tekst(buf, nieuw, max);
                lengte = str_len(buf);
                print(buf);
                continue;
            }
            /* Meer mogelijkheden en niets meer aan te
             * vullen: toon ze en zet de regel terug. */
            put_char('\n');
            int kolom = 0;
            for (int i = 0; tab_naam(i); i++) {
                if (!commando_begint_met(tab_naam(i), buf))
                    continue;
                int w = str_len(tab_naam(i)) + 2;
                if (kolom + w > VGA_WIDTH) {
                    put_char('\n');
                    kolom = 0;
                }
                print(tab_naam(i));
                print("  ");
                kolom += w;
            }
            print("\n> ");
            start_x = 2;
            start_y = cursor_y;
            print(buf);
        } else if (c == TOETS_OMHOOG || c == TOETS_OMLAAG) {
            int nieuwe = positie;
            if (c == TOETS_OMHOOG && positie > 0)
                nieuwe = positie - 1;
            if (c == TOETS_OMLAAG &&
                positie < aantal_geschiedenis)
                nieuwe = positie + 1;
            if (nieuwe == positie)
                continue;
            if (positie == aantal_geschiedenis)
                kopieer_tekst(concept, buf, sizeof(concept));
            positie = nieuwe;
            const char *tekst =
                positie == aantal_geschiedenis
                    ? concept
                    : geschiedenis_lijst[positie];
            int oud = lengte;
            kopieer_tekst(buf, tekst, max);
            lengte = str_len(buf);
            /* Oude tekst wissen en nieuwe tekenen, ook
             * als de regel over twee schermregels liep
             * of het scherm onderaan verschoof. */
            int verschuiving = start_y +
                (start_x + oud) / VGA_WIDTH - (VGA_HEIGHT - 1);
            int teken_y = start_y -
                (verschuiving > 0 ? verschuiving : 0);
            int wissen = oud > lengte ? oud : lengte;
            for (int i = 0; i < wissen; i++) {
                int plek = start_x + i;
                put_at(plek % VGA_WIDTH,
                       teken_y + plek / VGA_WIDTH,
                       ' ', attr_text);
            }
            cursor_x = start_x;
            cursor_y = teken_y;
            start_y = teken_y;
            print(buf);
        } else if (c == '\n') {
            put_char('\n');
            break;
        } else if (c == '\b') {
            if (lengte > 0) {
                lengte--;
                buf[lengte] = '\0';
                put_char('\b');
            }
        } else if (c >= ' ' && c < 127 && lengte < max - 1) {
            buf[lengte++] = c;
            buf[lengte] = '\0';
            put_char(c);
        }
    }
    buf[lengte] = '\0';
}

/* Klok en datum uit de CMOS/RTC-chip lezen */
static u8 cmos_read(u8 reg)
{
    outb(0x70, reg);
    return inb(0x71);
}

static int bcd_to_bin(u8 v) { return (v & 0x0f) + ((v >> 4) * 10); }

struct rtc {
    int sec, min, hour, day, month, year;
};

static void rtc_lees(struct rtc *t)
{
    while (cmos_read(0x0a) & 0x80) { } /* wachten tot update klaar is */
    t->sec   = cmos_read(0x00);
    t->min   = cmos_read(0x02);
    t->hour  = cmos_read(0x04);
    t->day   = cmos_read(0x07);
    t->month = cmos_read(0x08);
    t->year  = cmos_read(0x09);
    int eeuw = cmos_read(0x32);
    u8 reg_b = cmos_read(0x0b);
    if (!(reg_b & 0x04)) { /* BCD-modus */
        t->sec   = bcd_to_bin((u8)t->sec);
        t->min   = bcd_to_bin((u8)t->min);
        t->hour  = bcd_to_bin((u8)(t->hour & 0x7f));
        t->day   = bcd_to_bin((u8)t->day);
        t->month = bcd_to_bin((u8)t->month);
        t->year  = bcd_to_bin((u8)t->year);
        eeuw     = bcd_to_bin((u8)eeuw);
    }
    if (eeuw >= 19 && eeuw <= 21)
        t->year += eeuw * 100;
    else
        t->year += 2000;
}

static void print_time(void)
{
    struct rtc t;
    rtc_lees(&t);
    print("Het is nu ");
    print_number2(t.hour);
    put_char(':');
    print_number2(t.min);
    put_char(':');
    print_number2(t.sec);
    print(" (klok van de computer).\n");
}

static const char *maanden[] = {
    "januari", "februari", "maart", "april", "mei", "juni",
    "juli", "augustus", "september", "oktober", "november", "december"
};

static const char *weekdagen[] = {
    "zondag", "maandag", "dinsdag", "woensdag",
    "donderdag", "vrijdag", "zaterdag"
};

/* Dag van de week (0 = zondag), Sakamoto-methode */
static int weekdag(int jaar, int maand, int dag)
{
    static const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    if (maand < 3)
        jaar--;
    return (jaar + jaar / 4 - jaar / 100 + jaar / 400 + t[maand - 1] + dag) % 7;
}

static void print_datum(void)
{
    struct rtc t;
    rtc_lees(&t);
    print("Vandaag is ");
    if (t.month >= 1 && t.month <= 12) {
        print(weekdagen[weekdag(t.year, t.month, t.day)]);
        put_char(' ');
        print_number(t.day);
        put_char(' ');
        print(maanden[t.month - 1]);
        put_char(' ');
        print_number(t.year);
    } else {
        print_number2(t.day);
        put_char('/');
        print_number2(t.month);
        put_char('/');
        print_number(t.year);
    }
    print(".\n");
}

/* --- Rekenmachine --- */

/* Lees een getal (mag negatief zijn); geeft 1 als het gelukt is */
static int lees_getal(const char **p, int *uit)
{
    const char *s = *p;
    int teken = 1, waarde = 0, cijfers = 0;
    while (*s == ' ')
        s++;
    if (*s == '-') {
        teken = -1;
        s++;
    } else if (*s == '+') {
        s++;
    }
    while (*s >= '0' && *s <= '9') {
        waarde = waarde * 10 + (*s - '0');
        s++;
        cijfers++;
    }
    if (!cijfers)
        return 0;
    *uit = teken * waarde;
    *p = s;
    return 1;
}

static void reken(const char *som)
{
    char buf[64];
    if (!som || !*som) {
        print("Welke som? Bijvoorbeeld 5+3, 12-4, 6*7 of 20/4\n");
        print("Som: ");
        lees_regel(buf, sizeof(buf));
        som = buf;
    }
    const char *p = som;
    int a, b;
    if (!lees_getal(&p, &a)) {
        print("Dat begrijp ik niet. Voorbeeld: reken 5+3\n");
        return;
    }
    while (*p == ' ')
        p++;
    char op = *p;
    if (op == 'x' || op == 'X')
        op = '*';
    if (op != '+' && op != '-' && op != '*' && op != '/') {
        print("Gebruik + - * of /, bijvoorbeeld: reken 5+3\n");
        return;
    }
    p++;
    if (!lees_getal(&p, &b)) {
        print("Er ontbreekt een tweede getal. Voorbeeld: reken 5+3\n");
        return;
    }
    print_number(a);
    put_char(' ');
    put_char(op);
    put_char(' ');
    print_number(b);
    print(" = ");
    if (op == '+')
        print_number(a + b);
    else if (op == '-')
        print_number(a - b);
    else if (op == '*')
        print_number(a * b);
    else if (b == 0) {
        print("... delen door nul kan niet, ");
        print(gebruikersnaam);
        print("!\n");
        return;
    } else {
        print_number(a / b);
        if (a % b != 0) {
            print(" rest ");
            print_number(a % b);
        }
    }
    put_char('\n');
}

/* --- Kleur --- */

static void zet_kleur(int achtergrond)
{
    attr_bg   = (u8)(achtergrond << 4);
    attr_text = (u8)(attr_bg | 0x0f);
    attr_soft = (u8)(attr_bg | 0x07);
    /* Bestaand scherm mee omkleuren */
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        u8 teken = (u8)(vga[i] & 0xff);
        u8 oud_fg = (u8)((vga[i] >> 8) & 0x0f);
        u8 fg = (oud_fg == 0x07) ? 0x07 : 0x0f;
        if (teken == ' ')
            vga[i] = (u16)((attr_bg << 8) | ' ');
        else
            vga[i] = (u16)(((attr_bg | fg) << 8) | teken);
    }
}

static void kleur(const char *arg)
{
    struct { const char *naam; int code; } kleuren[] = {
        {"zwart", 0}, {"blauw", 1}, {"groen", 2}, {"cyaan", 3},
        {"rood", 4}, {"paars", 5}, {"bruin", 6},
    };
    if (!arg || !*arg) {
        print("Welke kleur? Kies uit: zwart, blauw, groen,\n");
        print("cyaan, rood, paars of bruin.\n");
        print("Voorbeeld: kleur groen\n");
        return;
    }
    for (unsigned i = 0; i < sizeof(kleuren) / sizeof(kleuren[0]); i++) {
        if (str_equal_ci(arg, kleuren[i].naam)) {
            zet_kleur(kleuren[i].code);
            kopieer_tekst(kleur_naam, kleuren[i].naam, sizeof(kleur_naam));
            print("Zo, het scherm is nu ");
            print(kleuren[i].naam);
            print(". Mooi he, ");
            print(gebruikersnaam);
            print("?\n");
            return;
        }
    }
    print("Die kleur ken ik niet. Kies uit: zwart, blauw,\n");
    print("groen, cyaan, rood, paars of bruin.\n");
}

/* --- Naam --- */

static void zet_naam(const char *arg)
{
    char buf[32];
    if (!arg || !*arg) {
        print("Hoe heet je? ");
        lees_regel(buf, sizeof(buf));
        arg = buf;
    }
    if (!*arg) {
        print("Geen naam ingevuld, ik blijf je ");
        print(gebruikersnaam);
        print(" noemen.\n");
        return;
    }
    int i = 0;
    while (arg[i] && i < 31) {
        gebruikersnaam[i] = arg[i];
        i++;
    }
    gebruikersnaam[i] = '\0';
    print("Leuk je te leren kennen, ");
    print(gebruikersnaam);
    print("! Ik onthoud je naam.\n");
}

/* --- Spel: raad het getal --- */

static void spel(void)
{
    struct rtc t;
    rtc_lees(&t);
    int geheim = (t.sec * 7 + t.min * 3 + t.hour) % 10 + 1;
    int pogingen = 0;
    print("Ik denk aan een getal van 1 tot 10.\n");
    print("Raad het maar, ");
    print(gebruikersnaam);
    print("! (typ 'stop' om te stoppen)\n");
    for (;;) {
        char buf[16];
        print("Jouw gok: ");
        lees_regel(buf, sizeof(buf));
        if (str_equal_ci(buf, "stop")) {
            print("Jammer! Het getal was ");
            print_number(geheim);
            print(".\n");
            return;
        }
        const char *p = buf;
        int gok;
        if (!lees_getal(&p, &gok) || gok < 1 || gok > 10) {
            print("Typ een getal van 1 tot 10.\n");
            continue;
        }
        pogingen++;
        if (gok == geheim) {
            print("Juist, ");
            print(gebruikersnaam);
            print("! Het was ");
            print_number(geheim);
            print(". Je had ");
            print_number(pogingen);
            print(pogingen == 1 ? " poging nodig. Knap!\n"
                                : " pogingen nodig.\n");
            return;
        }
        print(gok < geheim ? "Hoger!\n" : "Lager!\n");
    }
}

/* --- Notitie en taken (bewaard tijdens de sessie) --- */

static char notitie_tekst[64];
static int heeft_notitie = 0;

#define MAX_TAKEN 10
static char taken_lijst[MAX_TAKEN][48];
static int taken_klaar[MAX_TAKEN];
static int aantal_taken = 0;

static void kopieer_tekst(char *doel, const char *bron, int max)
{
    int i = 0;
    while (bron[i] && i < max - 1) {
        doel[i] = bron[i];
        i++;
    }
    doel[i] = '\0';
}

static void notitie(const char *arg)
{
    if (arg && *arg) {
        if (str_equal_ci(arg, "wis")) {
            heeft_notitie = 0;
            notitie_tekst[0] = '\0';
            print("Notitie gewist.\n");
            return;
        }
        kopieer_tekst(notitie_tekst, arg, sizeof(notitie_tekst));
        heeft_notitie = 1;
        print("Bewaard, ");
        print(gebruikersnaam);
        print(": ");
        print(notitie_tekst);
        print("\nTyp 'notitie' om hem terug te lezen.\n");
        return;
    }
    if (!heeft_notitie) {
        print("Je hebt nog geen notitie.\n");
        print("Bewaar er een met: notitie <tekst>\n");
        print("Bijvoorbeeld: notitie melk kopen\n");
        return;
    }
    print("Je notitie: ");
    print(notitie_tekst);
    put_char('\n');
}

static void taak(const char *arg)
{
    char buf[48];
    if (!arg || !*arg) {
        print("Welke taak? ");
        lees_regel(buf, sizeof(buf));
        arg = buf;
    }
    if (!*arg) {
        print("Geen taak ingevuld.\n");
        return;
    }
    if (aantal_taken >= MAX_TAKEN) {
        print("Je takenlijst is vol (");
        print_number(MAX_TAKEN);
        print(" taken). Vink er eerst een af met 'klaar'.\n");
        return;
    }
    kopieer_tekst(taken_lijst[aantal_taken], arg,
                  sizeof(taken_lijst[aantal_taken]));
    taken_klaar[aantal_taken] = 0;
    aantal_taken++;
    print("Taak ");
    print_number(aantal_taken);
    print(" toegevoegd: ");
    print(taken_lijst[aantal_taken - 1]);
    put_char('\n');
}

static void taken(void)
{
    if (aantal_taken == 0) {
        print("Je takenlijst is leeg. Goed bezig, ");
        print(gebruikersnaam);
        print("!\nVoeg er een toe met: taak <tekst>\n");
        return;
    }
    print("Je taken:\n");
    for (int i = 0; i < aantal_taken; i++) {
        print("  ");
        print_number(i + 1);
        print(taken_klaar[i] ? ". [x] " : ". [ ] ");
        print(taken_lijst[i]);
        put_char('\n');
    }
    print("Afvinken kan met: klaar <nummer>\n");
}

static void klaar(const char *arg)
{
    const char *p = arg;
    int nummer;
    if (!arg || !lees_getal(&p, &nummer) ||
        nummer < 1 || nummer > aantal_taken) {
        print("Welke taak is klaar? Bijvoorbeeld: klaar 1\n");
        if (aantal_taken > 0)
            print("Typ 'taken' om de nummers te zien.\n");
        return;
    }
    if (taken_klaar[nummer - 1]) {
        print("Taak ");
        print_number(nummer);
        print(" was al afgevinkt.\n");
        return;
    }
    taken_klaar[nummer - 1] = 1;
    print("Knap, ");
    print(gebruikersnaam);
    print("! Afgevinkt: ");
    print(taken_lijst[nummer - 1]);
    put_char('\n');
}

/* --- Gewicht bijhouden (les 16 en 17 van 20) ---
 * Geert wil naar 85 kg. Alissa onthoudt elke meting
 * met datum, toont de lijst met een balkje per meting
 * en hoeveel er nog af moet. 'bewaar' zet de metingen
 * mee op schijf, zodat ze na herstart blijven staan.
 * Les 17: ook een oude meting invoeren kan, met datum
 * erbij (gewicht 94,3 03-09-2026); de lijst blijft
 * op datum gesorteerd. 'grafiek' toont alles als
 * grafische Gewicht-app met staven en doellijn. */
#define MAX_GEWICHTEN 60
#define GEWICHT_DOEL 850        /* 85,0 kg in tienden */
static int gewichten[MAX_GEWICHTEN];            /* in tienden */
static char gewicht_datums[MAX_GEWICHTEN][12];  /* dd-mm-jjjj */
static int aantal_gewichten = 0;

static void print_kg(int tienden)
{
    if (tienden < 0) {
        put_char('-');
        tienden = -tienden;
    }
    print_number(tienden / 10);
    put_char(',');
    put_char((char)('0' + tienden % 10));
}

static void gewicht_lijst(void)
{
    if (aantal_gewichten == 0) {
        print("Nog geen gewicht genoteerd, ");
        print(gebruikersnaam);
        print(".\nNoteer er een met: gewicht 91,1\n");
        print("Je doel is 85,0 kg.\n");
        return;
    }
    print("Je gewichten (doel 85,0 kg):\n");
    for (int i = 0; i < aantal_gewichten; i++) {
        print("  ");
        print(gewicht_datums[i]);
        print("  ");
        print_kg(gewichten[i]);
        print(" kg  ");
        /* Balkje: langer = zwaarder, 80 kg = leeg */
        int balk = (gewichten[i] - 800) / 5;
        if (balk < 1) balk = 1;
        if (balk > 28) balk = 28;
        for (int j = 0; j < balk; j++)
            put_char('#');
        put_char('\n');
    }
    int laatste = gewichten[aantal_gewichten - 1];
    if (aantal_gewichten > 1) {
        int verschil = laatste - gewichten[0];
        print(verschil <= 0 ? "Al " : "Erbij: ");
        print_kg(verschil <= 0 ? -verschil : verschil);
        print(verschil <= 0 ? " kg eraf sinds de eerste meting.\n"
                            : " kg sinds de eerste meting.\n");
    }
    if (laatste > GEWICHT_DOEL) {
        print("Nog ");
        print_kg(laatste - GEWICHT_DOEL);
        print(" kg tot je doel van 85,0 kg. Ge kunt dat, ");
        print(gebruikersnaam);
        print("!\n");
    } else {
        print("Doel bereikt: 85,0 kg of minder. Knap, ");
        print(gebruikersnaam);
        print("!\n");
    }
}

/* Datum dd-mm-jjjj als sorteersleutel jjjjmmdd;
 * 0 als de datum niet klopt. */
static int datum_sleutel(const char *datum)
{
    int dag = 0, maand = 0, jaar = 0, i = 0;
    while (datum[i] >= '0' && datum[i] <= '9' && i < 2)
        dag = dag * 10 + (datum[i++] - '0');
    if (datum[i] != '-' && datum[i] != '/')
        return 0;
    i++;
    int begin = i;
    while (datum[i] >= '0' && datum[i] <= '9' && i < begin + 2)
        maand = maand * 10 + (datum[i++] - '0');
    if (datum[i] != '-' && datum[i] != '/')
        return 0;
    i++;
    begin = i;
    while (datum[i] >= '0' && datum[i] <= '9' && i < begin + 4)
        jaar = jaar * 10 + (datum[i++] - '0');
    if (datum[i] || dag < 1 || dag > 31 ||
        maand < 1 || maand > 12 || jaar < 2000 || jaar > 2100)
        return 0;
    return jaar * 10000 + maand * 100 + dag;
}

/* Meting noteren op datum, lijst blijft gesorteerd.
 * Zelfde datum opnieuw = bijwerken. Geeft 1 terug als
 * nieuw, 2 als bijgewerkt. */
static int gewicht_noteer(int tienden, const char *datum)
{
    int sleutel = datum_sleutel(datum);
    for (int i = 0; i < aantal_gewichten; i++) {
        if (datum_sleutel(gewicht_datums[i]) == sleutel) {
            gewichten[i] = tienden;
            return 2;
        }
    }
    if (aantal_gewichten >= MAX_GEWICHTEN) {
        /* Oudste eruit, zodat de nieuwste past */
        for (int i = 1; i < aantal_gewichten; i++) {
            gewichten[i - 1] = gewichten[i];
            kopieer_tekst(gewicht_datums[i - 1],
                          gewicht_datums[i],
                          sizeof(gewicht_datums[0]));
        }
        aantal_gewichten--;
    }
    int plek = aantal_gewichten;
    while (plek > 0 &&
           datum_sleutel(gewicht_datums[plek - 1]) > sleutel) {
        gewichten[plek] = gewichten[plek - 1];
        kopieer_tekst(gewicht_datums[plek],
                      gewicht_datums[plek - 1],
                      sizeof(gewicht_datums[0]));
        plek--;
    }
    gewichten[plek] = tienden;
    kopieer_tekst(gewicht_datums[plek], datum,
                  sizeof(gewicht_datums[0]));
    aantal_gewichten++;
    return 1;
}

static void vandaag_datum(char *datum_uit)
{
    struct rtc t;
    rtc_lees(&t);
    datum_uit[0] = (char)('0' + t.day / 10);
    datum_uit[1] = (char)('0' + t.day % 10);
    datum_uit[2] = '-';
    datum_uit[3] = (char)('0' + t.month / 10);
    datum_uit[4] = (char)('0' + t.month % 10);
    datum_uit[5] = '-';
    datum_uit[6] = (char)('0' + (t.year / 1000) % 10);
    datum_uit[7] = (char)('0' + (t.year / 100) % 10);
    datum_uit[8] = (char)('0' + (t.year / 10) % 10);
    datum_uit[9] = (char)('0' + t.year % 10);
    datum_uit[10] = '\0';
}

/* Lees "91,1", "91,1 kg" of "94,3 03-09-2026".
 * Zonder datum geldt vandaag. Geeft 1 als het klopt. */
static int gewicht_parse(const char *arg, int *tienden_uit,
                         char *datum_uit)
{
    const char *p = arg;
    while (*p == ' ')
        p++;
    int heel = 0, cijfers = 0;
    while (*p >= '0' && *p <= '9') {
        heel = heel * 10 + (*p - '0');
        p++;
        cijfers++;
    }
    int tiende = 0;
    if ((*p == ',' || *p == '.') && p[1] >= '0' && p[1] <= '9') {
        tiende = p[1] - '0';
        p += 2;
    }
    while (*p == ' ')
        p++;
    if (p[0] == 'k' && p[1] == 'g') {
        p += 2;
        while (*p == ' ')
            p++;
    }
    if (!cijfers || heel < 30 || heel > 300)
        return 0;
    *tienden_uit = heel * 10 + tiende;
    if (!*p) {
        /* Geen datum: vandaag, van de computerklok */
        vandaag_datum(datum_uit);
        return datum_sleutel(datum_uit) != 0;
    }
    /* Datum erbij, zoals 03-09-2026 */
    int i = 0;
    while (p[i] && p[i] != ' ' && i < 11) {
        datum_uit[i] = p[i] == '/' ? '-' : p[i];
        i++;
    }
    datum_uit[i] = '\0';
    while (p[i] == ' ')
        i++;
    if (p[i] || !datum_sleutel(datum_uit))
        return 0;
    return 1;
}

static void gewicht(const char *arg)
{
    if (!arg || !*arg) {
        gewicht_lijst();
        return;
    }
    if (str_equal_ci(arg, "wis")) {
        aantal_gewichten = 0;
        print("Alle gewichten gewist.\n");
        return;
    }
    int tienden;
    char datum[12];
    if (!gewicht_parse(arg, &tienden, datum)) {
        print("Zo noteer je je gewicht: gewicht 91,1\n");
        print("Oude meting kan ook: gewicht 94,3 03-09-2026\n");
        return;
    }
    if (gewicht_noteer(tienden, datum) == 2)
        print("Bijgewerkt voor ");
    else {
        print("Genoteerd, ");
        print(gebruikersnaam);
        print(": ");
    }
    print_kg(tienden);
    print(" kg op ");
    print(datum);
    print(".\n");
    if (tienden > GEWICHT_DOEL) {
        print("Nog ");
        print_kg(tienden - GEWICHT_DOEL);
        print(" kg tot 85,0 kg. Typ 'gewichten' voor de lijst,\n");
        print("'grafiek' voor de grafiek, 'bewaar' zet ze\n");
        print("op schijf.\n");
    } else {
        print("Doel van 85,0 kg bereikt. Knap!\n");
    }
}


/* --- Calorieen bijhouden (les 18 van 20) ---
 * Dagbudget 1.400 kcal. 'calorie 350 ontbijt' noteert
 * wat Geert eet met de datum van vandaag; 'calorieen'
 * toont de lijst van vandaag, het totaal en hoeveel
 * er nog over is. 'bewaar' zet alles mee op schijf. */
#define MAX_CALORIEEN 120
#define CALORIE_BUDGET 1400
static int calorie_kcal[MAX_CALORIEEN];
static char calorie_datums[MAX_CALORIEEN][12];
static char calorie_namen[MAX_CALORIEEN][32];
static int aantal_calorieen = 0;

static int calorie_totaal_vandaag(void)
{
    char vandaag[12];
    vandaag_datum(vandaag);
    int totaal = 0;
    for (int i = 0; i < aantal_calorieen; i++)
        if (str_equal_ci(calorie_datums[i], vandaag))
            totaal += calorie_kcal[i];
    return totaal;
}

static void calorie_lijst(void)
{
    char vandaag[12];
    vandaag_datum(vandaag);
    int totaal = 0, aantal = 0;
    print("Calorieen van vandaag (");
    print(vandaag);
    print("), budget 1400 kcal:\n");
    for (int i = 0; i < aantal_calorieen; i++) {
        if (!str_equal_ci(calorie_datums[i], vandaag))
            continue;
        print("  ");
        print(calorie_namen[i]);
        print(": ");
        print_number(calorie_kcal[i]);
        print(" kcal\n");
        totaal += calorie_kcal[i];
        aantal++;
    }
    if (!aantal)
        print("  Nog niets genoteerd vandaag.\n");
    print("Totaal: ");
    print_number(totaal);
    print(" van 1400 kcal  ");
    int balk = totaal / 50;
    if (balk > 28) balk = 28;
    for (int j = 0; j < balk; j++)
        put_char('#');
    put_char('\n');
    if (totaal < CALORIE_BUDGET) {
        print("Nog ");
        print_number(CALORIE_BUDGET - totaal);
        print(" kcal over vandaag, ");
        print(gebruikersnaam);
        print(".\n");
    } else if (totaal == CALORIE_BUDGET) {
        print("Precies op je budget. Knap, ");
        print(gebruikersnaam);
        print("!\n");
    } else {
        print("Dat is ");
        print_number(totaal - CALORIE_BUDGET);
        print(" kcal over je budget. Morgen nieuwe kans!\n");
    }
    print("Noteer met: calorie 350 ontbijt\n");
}

static void calorie(const char *arg)
{
    if (!arg || !*arg) {
        calorie_lijst();
        return;
    }
    if (str_equal_ci(arg, "wis")) {
        aantal_calorieen = 0;
        print("Alle calorieen gewist.\n");
        return;
    }
    const char *p = arg;
    while (*p == ' ')
        p++;
    int kcal = 0, cijfers = 0;
    while (*p >= '0' && *p <= '9') {
        kcal = kcal * 10 + (*p - '0');
        p++;
        cijfers++;
    }
    while (*p == ' ')
        p++;
    if (!cijfers || kcal < 1 || kcal > 5000) {
        print("Zo noteer je calorieen: calorie 350 ontbijt\n");
        print("Je dagbudget is 1400 kcal.\n");
        return;
    }
    if (aantal_calorieen >= MAX_CALORIEEN) {
        for (int i = 1; i < aantal_calorieen; i++) {
            calorie_kcal[i - 1] = calorie_kcal[i];
            kopieer_tekst(calorie_datums[i - 1],
                          calorie_datums[i],
                          sizeof(calorie_datums[0]));
            kopieer_tekst(calorie_namen[i - 1],
                          calorie_namen[i],
                          sizeof(calorie_namen[0]));
        }
        aantal_calorieen--;
    }
    int plek = aantal_calorieen++;
    calorie_kcal[plek] = kcal;
    vandaag_datum(calorie_datums[plek]);
    kopieer_tekst(calorie_namen[plek], *p ? p : "eten",
                  sizeof(calorie_namen[0]));
    int totaal = calorie_totaal_vandaag();
    print("Genoteerd, ");
    print(gebruikersnaam);
    print(": ");
    print(calorie_namen[plek]);
    print(" ");
    print_number(kcal);
    print(" kcal. Vandaag ");
    print_number(totaal);
    print(" van 1400 kcal");
    if (totaal < CALORIE_BUDGET) {
        print(", nog ");
        print_number(CALORIE_BUDGET - totaal);
        print(" over.\n");
    } else if (totaal == CALORIE_BUDGET) {
        print(". Precies op je budget!\n");
    } else {
        print(", ");
        print_number(totaal - CALORIE_BUDGET);
        print(" over je budget.\n");
    }
    print("Typ 'calorieen' voor de lijst, 'bewaar' zet ze\n");
    print("op schijf.\n");
}

/* --- Water bijhouden (nieuwe reeks, les 1 van 20) ---
 * Doel: 8 glazen van 250 ml per dag (2 liter).
 * 'drink' noteert een glas, 'water 2' twee glazen,
 * 'water' toont vandaag met balkje en nog te gaan.
 * 'bewaar' zet de dagen mee op schijf. */
#define MAX_WATERDAGEN 60
#define WATER_DOEL 8
static int water_glazen[MAX_WATERDAGEN];
static char water_datums[MAX_WATERDAGEN][12];
static int aantal_waterdagen = 0;

static int water_vandaag(void)
{
    char vandaag[12];
    vandaag_datum(vandaag);
    for (int i = 0; i < aantal_waterdagen; i++)
        if (str_equal_ci(water_datums[i], vandaag))
            return water_glazen[i];
    return 0;
}

static void water_lijst(void)
{
    char vandaag[12];
    vandaag_datum(vandaag);
    int glazen = water_vandaag();
    print("Water van vandaag (");
    print(vandaag);
    print("): ");
    print_number(glazen);
    print(glazen == 1 ? " glas (" : " glazen (");
    print_number(glazen * 250);
    print(" ml) van 8 glazen (2000 ml)\n  ");
    for (int i = 0; i < WATER_DOEL; i++)
        put_char(i < glazen ? '#' : '.');
    if (glazen > WATER_DOEL) {
        print(" +");
        print_number(glazen - WATER_DOEL);
    }
    put_char('\n');
    if (glazen < WATER_DOEL) {
        print("Nog ");
        print_number(WATER_DOEL - glazen);
        print(WATER_DOEL - glazen == 1 ? " glas te gaan, "
                                      : " glazen te gaan, ");
        print(gebruikersnaam);
        print(". Typ 'drink' voor een glas.\n");
    } else {
        print("Doel bereikt. Goed gedronken, ");
        print(gebruikersnaam);
        print("!\n");
    }
}

static void water(const char *arg)
{
    if (!arg || !*arg) {
        water_lijst();
        return;
    }
    if (str_equal_ci(arg, "wis")) {
        aantal_waterdagen = 0;
        print("Alle waterdagen gewist.\n");
        return;
    }
    int erbij = 0;
    if (str_equal_ci(arg, "glas"))
        erbij = 1;
    else {
        const char *p = arg;
        while (*p == ' ')
            p++;
        int cijfers = 0;
        while (*p >= '0' && *p <= '9') {
            erbij = erbij * 10 + (*p - '0');
            p++;
            cijfers++;
        }
        while (*p == ' ')
            p++;
        if (!cijfers || *p || erbij < 1 || erbij > 20)
            erbij = 0;
    }
    if (!erbij) {
        print("Zo noteer je water: drink (een glas)\n");
        print("of water 2 (twee glazen). 'water' toont\n");
        print("vandaag, doel is 8 glazen (2 liter).\n");
        return;
    }
    char vandaag[12];
    vandaag_datum(vandaag);
    int plek = -1;
    for (int i = 0; i < aantal_waterdagen; i++)
        if (str_equal_ci(water_datums[i], vandaag))
            plek = i;
    if (plek < 0) {
        if (aantal_waterdagen >= MAX_WATERDAGEN) {
            for (int i = 1; i < aantal_waterdagen; i++) {
                water_glazen[i - 1] = water_glazen[i];
                kopieer_tekst(water_datums[i - 1],
                              water_datums[i],
                              sizeof(water_datums[0]));
            }
            aantal_waterdagen--;
        }
        plek = aantal_waterdagen++;
        water_glazen[plek] = 0;
        kopieer_tekst(water_datums[plek], vandaag,
                      sizeof(water_datums[0]));
    }
    water_glazen[plek] += erbij;
    print("Genoteerd, ");
    print(gebruikersnaam);
    print(": ");
    print_number(erbij);
    print(erbij == 1 ? " glas water erbij. Vandaag "
                     : " glazen water erbij. Vandaag ");
    print_number(water_glazen[plek]);
    print(" van 8 glazen (");
    print_number(water_glazen[plek] * 250);
    print(" ml)");
    if (water_glazen[plek] < WATER_DOEL) {
        print(", nog ");
        print_number(WATER_DOEL - water_glazen[plek]);
        print(" te gaan.\n");
    } else {
        print(". Doel bereikt, knap!\n");
    }
    print("Typ 'water' voor het overzicht, 'bewaar' zet\n");
    print("het op schijf.\n");
}


/* --- Slaap bijhouden (nieuwe reeks, les 2 van 20) ---
 * 'slaap 23u30 7u00' rekent zelf uit hoe lang Geert
 * sliep; 'slaap 7,5' of 'slaap 450 min' kan ook.
 * Een oude nacht kan met datum erbij, bijvoorbeeld
 * 'slaap 7,5 13-12-2026'. De datum is de ochtend
 * waarop hij wakker werd. Doel: 8 uur per nacht.
 * 'bewaar' zet de nachten mee op schijf. */
#define MAX_SLAAPDAGEN 60
#define SLAAP_DOEL 480          /* 8 uur in minuten */
static int slaap_minuten[MAX_SLAAPDAGEN];
static char slaap_datums[MAX_SLAAPDAGEN][12];
static int aantal_slaapdagen = 0;

static int slaap_vandaag(void)
{
    char vandaag[12];
    vandaag_datum(vandaag);
    for (int i = 0; i < aantal_slaapdagen; i++)
        if (str_equal_ci(slaap_datums[i], vandaag))
            return slaap_minuten[i];
    return -1;
}

static int slaap_gemiddelde(void)
{
    if (!aantal_slaapdagen)
        return -1;
    int begin = aantal_slaapdagen > 7 ? aantal_slaapdagen - 7 : 0;
    int totaal = 0;
    for (int i = begin; i < aantal_slaapdagen; i++)
        totaal += slaap_minuten[i];
    return totaal / (aantal_slaapdagen - begin);
}

static void print_slaapduur(int minuten)
{
    if (minuten >= 60) {
        print_number(minuten / 60);
        print(" uur");
        if (minuten % 60) {
            put_char(' ');
            print_number(minuten % 60);
            print(" min");
        }
    } else {
        print_number(minuten);
        print(" min");
    }
}

static void slaap_lijst(void)
{
    if (!aantal_slaapdagen) {
        print("Nog geen slaap genoteerd, ");
        print(gebruikersnaam);
        print(".\nNoteer met: slaap 23u30 7u00\n");
        print("Of korter: slaap 7,5 (uren). Doel: 8 uur.\n");
        return;
    }
    int begin = aantal_slaapdagen > 7 ? aantal_slaapdagen - 7 : 0;
    print("Je slaap (doel 8 uur per nacht):\n");
    for (int i = begin; i < aantal_slaapdagen; i++) {
        print("  ");
        print(slaap_datums[i]);
        print("  ");
        print_slaapduur(slaap_minuten[i]);
        print("  ");
        int balk = slaap_minuten[i] / 30;
        if (balk > 20) balk = 20;
        for (int j = 0; j < balk; j++)
            put_char('#');
        put_char('\n');
    }
    print("Gemiddeld ");
    print_slaapduur(slaap_gemiddelde());
    print(" per nacht (laatste ");
    print_number(aantal_slaapdagen - begin);
    print(aantal_slaapdagen - begin == 1 ? " nacht).\n"
                                         : " nachten).\n");
    int laatste = slaap_minuten[aantal_slaapdagen - 1];
    if (laatste < SLAAP_DOEL) {
        print("Laatste nacht ");
        print_slaapduur(SLAAP_DOEL - laatste);
        print(" onder je doel. Vroeg in bed vanavond, ");
        print(gebruikersnaam);
        print("?\n");
    } else {
        print("Laatste nacht doel bereikt. Goed geslapen, ");
        print(gebruikersnaam);
        print("!\n");
    }
    print("Noteer met: slaap 23u30 7u00\n");
}

static int slaap_noteer(int minuten, const char *datum)
{
    int sleutel = datum_sleutel(datum);
    for (int i = 0; i < aantal_slaapdagen; i++) {
        if (datum_sleutel(slaap_datums[i]) == sleutel) {
            slaap_minuten[i] = minuten;
            return 2;
        }
    }
    if (aantal_slaapdagen >= MAX_SLAAPDAGEN) {
        for (int i = 1; i < aantal_slaapdagen; i++) {
            slaap_minuten[i - 1] = slaap_minuten[i];
            kopieer_tekst(slaap_datums[i - 1], slaap_datums[i],
                          sizeof(slaap_datums[0]));
        }
        aantal_slaapdagen--;
    }
    int plek = aantal_slaapdagen;
    while (plek > 0 &&
           datum_sleutel(slaap_datums[plek - 1]) > sleutel) {
        slaap_minuten[plek] = slaap_minuten[plek - 1];
        kopieer_tekst(slaap_datums[plek], slaap_datums[plek - 1],
                      sizeof(slaap_datums[0]));
        plek--;
    }
    slaap_minuten[plek] = minuten;
    kopieer_tekst(slaap_datums[plek], datum,
                  sizeof(slaap_datums[0]));
    aantal_slaapdagen++;
    return 1;
}

/* Lees een kloktijd zoals 23u30 of 7:00. */
static int slaap_kloktijd(const char **pp, int *minuten_uit)
{
    const char *p = *pp;
    while (*p == ' ')
        p++;
    int uur = 0, cijfers = 0;
    while (*p >= '0' && *p <= '9' && cijfers < 2) {
        uur = uur * 10 + (*p - '0');
        p++;
        cijfers++;
    }
    if (!cijfers || (*p != 'u' && *p != ':'))
        return 0;
    p++;
    int minuut = 0;
    cijfers = 0;
    while (*p >= '0' && *p <= '9' && cijfers < 2) {
        minuut = minuut * 10 + (*p - '0');
        p++;
        cijfers++;
    }
    if (!cijfers || uur > 23 || minuut > 59)
        return 0;
    *minuten_uit = uur * 60 + minuut;
    *pp = p;
    return 1;
}

static int slaap_parse(const char *arg, int *minuten_uit,
                       char *datum_uit)
{
    const char *p = arg;
    while (*p == ' ')
        p++;
    const char *proef = p;
    int begin_tijd, eind_tijd;
    if (slaap_kloktijd(&proef, &begin_tijd)) {
        p = proef;
        if (!slaap_kloktijd(&p, &eind_tijd))
            return 0;
        int duur = eind_tijd - begin_tijd;
        if (duur <= 0)
            duur += 24 * 60;    /* over middernacht heen */
        if (duur > 16 * 60)
            return 0;
        *minuten_uit = duur;
    } else {
        int heel = 0, cijfers = 0;
        while (*p >= '0' && *p <= '9') {
            heel = heel * 10 + (*p - '0');
            p++;
            cijfers++;
        }
        if (!cijfers)
            return 0;
        int honderdsten = 0, breuk = 0;
        if ((*p == ',' || *p == '.') &&
            p[1] >= '0' && p[1] <= '9') {
            p++;
            int plek = 10;
            while (*p >= '0' && *p <= '9' && plek <= 100) {
                honderdsten += (*p - '0') * (100 / plek);
                plek *= 10;
                p++;
            }
            if (*p >= '0' && *p <= '9')
                return 0;
            breuk = 1;
        }
        while (*p == ' ')
            p++;
        if (p[0] == 'm' && p[1] == 'i' && p[2] == 'n') {
            if (breuk)
                return 0;
            *minuten_uit = heel;
            p += 3;
        } else {
            if (p[0] == 'u' && p[1] == 'u' && p[2] == 'r')
                p += 3;
            else if (*p == 'u')
                p++;
            *minuten_uit = heel * 60 + honderdsten * 60 / 100;
        }
        if (*minuten_uit < 1 || *minuten_uit > 16 * 60)
            return 0;
    }
    while (*p == ' ')
        p++;
    if (!*p) {
        vandaag_datum(datum_uit);
        return datum_sleutel(datum_uit) != 0;
    }
    int i = 0;
    while (p[i] && p[i] != ' ' && i < 11) {
        datum_uit[i] = p[i] == '/' ? '-' : p[i];
        i++;
    }
    datum_uit[i] = '\0';
    while (p[i] == ' ')
        i++;
    return !p[i] && datum_sleutel(datum_uit) != 0;
}

static void slaap(const char *arg)
{
    if (!arg || !*arg) {
        slaap_lijst();
        return;
    }
    if (str_equal_ci(arg, "wis")) {
        aantal_slaapdagen = 0;
        print("Alle slaapdagen gewist.\n");
        return;
    }
    int minuten;
    char datum[12];
    if (!slaap_parse(arg, &minuten, datum)) {
        print("Zo noteer je slaap: slaap 23u30 7u00\n");
        print("Of: slaap 7,5 (uren) of slaap 450 min.\n");
        print("Oude nacht kan ook: slaap 7,5 13-12-2026\n");
        return;
    }
    if (slaap_noteer(minuten, datum) == 2)
        print("Bijgewerkt voor ");
    else {
        print("Genoteerd, ");
        print(gebruikersnaam);
        print(": ");
    }
    print_slaapduur(minuten);
    print(" slaap op ");
    print(datum);
    print(".\n");
    if (minuten < SLAAP_DOEL) {
        print("Dat is ");
        print_slaapduur(SLAAP_DOEL - minuten);
        print(" onder je doel van 8 uur.\n");
    } else {
        print("Doel van 8 uur bereikt. Knap!\n");
    }
    print("Typ 'slaap' voor de lijst, 'bewaar' zet het\n");
    print("op schijf.\n");
}

/* --- Bloeddruk bijhouden (nieuwe reeks, les 3 van 20) ---
 * 'bloeddruk 131 79 76' noteert boven-/onderdruk en
 * pols met de datum van vandaag; '131/79' kan ook en
 * een oude meting kan met datum erbij, bijvoorbeeld
 * 'bloeddruk 131 79 76 09-12-2026'. Meerdere metingen
 * op een dag blijven allemaal staan, gesorteerd op
 * datum. Alissa noteert alleen en geeft geen medisch
 * oordeel. 'bewaar' zet de metingen mee op schijf. */
#define MAX_BLOEDDRUK 60
static int bd_boven[MAX_BLOEDDRUK];
static int bd_onder[MAX_BLOEDDRUK];
static int bd_pols[MAX_BLOEDDRUK];
static char bd_datums[MAX_BLOEDDRUK][12];
static int aantal_bloeddruk = 0;

static void print_bloeddruk(int i)
{
    print_number(bd_boven[i]);
    put_char('/');
    print_number(bd_onder[i]);
    if (bd_pols[i]) {
        print(", pols ");
        print_number(bd_pols[i]);
    }
}

static void bloeddruk_gemiddelde(int begin, int *boven,
                                 int *onder, int *pols)
{
    int tb = 0, to = 0, tp = 0, np = 0;
    for (int i = begin; i < aantal_bloeddruk; i++) {
        tb += bd_boven[i];
        to += bd_onder[i];
        if (bd_pols[i]) {
            tp += bd_pols[i];
            np++;
        }
    }
    int n = aantal_bloeddruk - begin;
    *boven = n ? tb / n : 0;
    *onder = n ? to / n : 0;
    *pols = np ? tp / np : 0;
}

static void bloeddruk_lijst(void)
{
    if (!aantal_bloeddruk) {
        print("Nog geen bloeddruk genoteerd, ");
        print(gebruikersnaam);
        print(".\nNoteer met: bloeddruk 131 79 76\n");
        print("(boven, onder, pols; pols mag weg).");
        print("\nOude meting: bloeddruk 131 79 76 "
              "09-12-2026\n");
        return;
    }
    int begin = aantal_bloeddruk > 7 ?
                aantal_bloeddruk - 7 : 0;
    print("Je bloeddruk (boven/onder, pols):\n");
    for (int i = begin; i < aantal_bloeddruk; i++) {
        print("  ");
        print(bd_datums[i]);
        print("  ");
        print_bloeddruk(i);
        put_char('\n');
    }
    int boven, onder, pols;
    bloeddruk_gemiddelde(begin, &boven, &onder, &pols);
    print("Gemiddeld ");
    print_number(boven);
    put_char('/');
    print_number(onder);
    if (pols) {
        print(", pols ");
        print_number(pols);
    }
    print(" (laatste ");
    print_number(aantal_bloeddruk - begin);
    print(aantal_bloeddruk - begin == 1 ?
          " meting).\n" : " metingen).\n");
    print("Laatste meting: ");
    print_bloeddruk(aantal_bloeddruk - 1);
    print(" op ");
    print(bd_datums[aantal_bloeddruk - 1]);
    print(".\nNoteer met: bloeddruk 131 79 76\n");
}

static int bd_getal(const char *t, int *uit)
{
    int v = 0, cijfers = 0;
    while (*t >= '0' && *t <= '9') {
        v = v * 10 + (*t - '0');
        t++;
        cijfers++;
    }
    if (!cijfers || *t)
        return 0;
    *uit = v;
    return 1;
}

static void bloeddruk(const char *arg)
{
    if (!arg || !*arg) {
        bloeddruk_lijst();
        return;
    }
    if (str_equal_ci(arg, "wis")) {
        aantal_bloeddruk = 0;
        print("Alle bloeddrukmetingen gewist.\n");
        return;
    }
    /* Splits in woorden: 131 79 76 [datum] of 131/79 */
    char woorden[5][16];
    int aantal_woorden = 0;
    const char *p = arg;
    while (*p && aantal_woorden < 5) {
        while (*p == ' ')
            p++;
        if (!*p)
            break;
        int j = 0;
        while (*p && *p != ' ' && j < 15)
            woorden[aantal_woorden][j++] = *p++;
        woorden[aantal_woorden][j] = '\0';
        if (*p && *p != ' ') {   /* woord te lang */
            aantal_woorden = 0;
            break;
        }
        aantal_woorden++;
    }
    int waarden[3] = { 0, 0, 0 };
    int aantal_waarden = 0;
    char datum[12];
    vandaag_datum(datum);
    int ok = aantal_woorden >= 1;
    for (int i = 0; ok && i < aantal_woorden; i++) {
        char *w = woorden[i];
        int streep = 0, schuin = -1;
        for (int j = 0; w[j]; j++) {
            if (w[j] == '-')
                streep++;
            if (w[j] == '/')
                schuin = j;
        }
        if (streep == 2) {          /* datum dd-mm-jjjj */
            kopieer_tekst(datum, w, sizeof(datum));
            ok = datum_sleutel(datum) != 0;
        } else if (schuin > 0) {    /* 131/79 in een woord */
            w[schuin] = '\0';
            ok = aantal_waarden == 0 &&
                 bd_getal(w, &waarden[0]) &&
                 bd_getal(w + schuin + 1, &waarden[1]);
            aantal_waarden = 2;
        } else {
            ok = aantal_waarden < 3 &&
                 bd_getal(w, &waarden[aantal_waarden]);
            aantal_waarden++;
        }
    }
    int boven = waarden[0], onder = waarden[1];
    int pols = aantal_waarden > 2 ? waarden[2] : 0;
    if (!ok || aantal_waarden < 2 ||
        boven < 60 || boven > 260 ||
        onder < 30 || onder > 180 || boven <= onder ||
        (pols && (pols < 30 || pols > 220))) {
        print("Zo noteer je bloeddruk: "
              "bloeddruk 131 79 76\n");
        print("(boven, onder, pols; pols mag weg, "
              "131/79 kan ook).\n");
        print("Oude meting kan ook: bloeddruk 131 79 76 "
              "09-12-2026\n");
        return;
    }
    if (aantal_bloeddruk >= MAX_BLOEDDRUK) {
        for (int i = 1; i < aantal_bloeddruk; i++) {
            bd_boven[i - 1] = bd_boven[i];
            bd_onder[i - 1] = bd_onder[i];
            bd_pols[i - 1] = bd_pols[i];
            kopieer_tekst(bd_datums[i - 1], bd_datums[i],
                          sizeof(bd_datums[0]));
        }
        aantal_bloeddruk--;
    }
    int sleutel = datum_sleutel(datum);
    int plek = aantal_bloeddruk;
    while (plek > 0 &&
           datum_sleutel(bd_datums[plek - 1]) > sleutel) {
        bd_boven[plek] = bd_boven[plek - 1];
        bd_onder[plek] = bd_onder[plek - 1];
        bd_pols[plek] = bd_pols[plek - 1];
        kopieer_tekst(bd_datums[plek], bd_datums[plek - 1],
                      sizeof(bd_datums[0]));
        plek--;
    }
    bd_boven[plek] = boven;
    bd_onder[plek] = onder;
    bd_pols[plek] = pols;
    kopieer_tekst(bd_datums[plek], datum,
                  sizeof(bd_datums[0]));
    aantal_bloeddruk++;
    print("Genoteerd, ");
    print(gebruikersnaam);
    print(": bloeddruk ");
    print_bloeddruk(plek);
    print(" op ");
    print(datum);
    print(".\nTyp 'bloeddruk' voor de lijst met "
          "gemiddelde,\n'bewaar' zet het op schijf.\n");
}


/* --- Routine afvinken (nieuwe reeks, les 4 van 20) ---
 * Geerts dagelijkse routine als checklist: ochtend,
 * supplementen bij een maaltijd en avond. 'routine'
 * toont de lijst van vandaag, 'routine klaar 1' vinkt
 * af (nog eens = weer open), 'routine wis' zet alles
 * van vandaag terug open. Elke nieuwe dag begint de
 * lijst vanzelf opnieuw. 'bewaar' zet datum en
 * afgevinkte nummers mee op schijf. */
#define ROUTINE_AANTAL 6
static const char *routine_items[ROUTINE_AANTAL] = {
    "Medicatie ochtend",
    "Gezicht ochtend: reiniger, serum, zonnecreme",
    "Voeten ochtend: nagel, huid, spray",
    "Supplementen bij een maaltijd",
    "Gezicht avond: reiniger, serum, jojoba-olie",
    "Voeten avond: nagel en huid"
};
static int routine_gedaan = 0;      /* bit per item */
static char routine_datum[12] = "";

static void routine_nieuwe_dag(void)
{
    char vandaag[12];
    vandaag_datum(vandaag);
    if (!str_equal_ci(routine_datum, vandaag)) {
        kopieer_tekst(routine_datum, vandaag,
                      sizeof(routine_datum));
        routine_gedaan = 0;
    }
}

static int routine_klaar_aantal(void)
{
    routine_nieuwe_dag();
    int klaar = 0;
    for (int i = 0; i < ROUTINE_AANTAL; i++)
        if (routine_gedaan & (1 << i))
            klaar++;
    return klaar;
}

static void routine_lijst(void)
{
    routine_nieuwe_dag();
    print("Je routine van vandaag (");
    print(routine_datum);
    print("):\n");
    print("  Ochtend:\n");
    for (int i = 0; i < 3; i++) {
        print("  ");
        print_number(i + 1);
        print(routine_gedaan & (1 << i) ? ". [x] " : ". [ ] ");
        print(routine_items[i]);
        put_char('\n');
    }
    print("  Bij een maaltijd:\n");
    print("  4");
    print(routine_gedaan & (1 << 3) ? ". [x] " : ". [ ] ");
    print(routine_items[3]);
    print("\n  Avond:\n");
    for (int i = 4; i < ROUTINE_AANTAL; i++) {
        print("  ");
        print_number(i + 1);
        print(routine_gedaan & (1 << i) ? ". [x] " : ". [ ] ");
        print(routine_items[i]);
        put_char('\n');
    }
    int klaar = routine_klaar_aantal();
    print_number(klaar);
    print(" van ");
    print_number(ROUTINE_AANTAL);
    print(klaar == ROUTINE_AANTAL ?
          " klaar. Hele routine gedaan, knap!\n" :
          " klaar. Afvinken: routine klaar <nummer>\n");
    print("Nog eens hetzelfde nummer = weer open.\n");
}

static void routine(const char *arg)
{
    routine_nieuwe_dag();
    if (!arg || !*arg) {
        routine_lijst();
        return;
    }
    if (str_equal_ci(arg, "wis")) {
        routine_gedaan = 0;
        print("Routine van vandaag weer helemaal open.\n");
        return;
    }
    const char *p = arg;
    const char *woord_klaar = "klaar";
    int is_klaar = 1;
    for (int i = 0; i < 5; i++) {
        char c = arg[i];
        if (c >= 'A' && c <= 'Z')
            c = (char)(c - 'A' + 'a');
        if (c != woord_klaar[i])
            is_klaar = 0;
    }
    if (is_klaar && (arg[5] == ' ' || arg[5] == '\0'))
        p = arg + 5;    /* 'routine klaar 1' */
    while (*p == ' ')
        p++;
    int nummer;
    if (!lees_getal(&p, &nummer) || *p ||
        nummer < 1 || nummer > ROUTINE_AANTAL) {
        print("Zo vink je af: routine klaar 1\n");
        print("Typ 'routine' om de nummers te zien, ");
        print("'routine wis' zet alles weer open.\n");
        return;
    }
    if (routine_gedaan & (1 << (nummer - 1))) {
        routine_gedaan &= ~(1 << (nummer - 1));
        print("Weer open: ");
        print(routine_items[nummer - 1]);
        print(".\n");
    } else {
        routine_gedaan |= 1 << (nummer - 1);
        print("Afgevinkt: ");
        print(routine_items[nummer - 1]);
        print(". Goed bezig, ");
        print(gebruikersnaam);
        print("! (");
        print_number(routine_klaar_aantal());
        print(" van ");
        print_number(ROUTINE_AANTAL);
        print(" klaar)\n");
    }
    print("Typ 'routine' voor de lijst, 'bewaar' zet "
          "het op schijf.\n");
}

/* --- Planten water geven (nieuwe reeks, les 5 van 20) ---
 * 'plant water' noteert dat Geert vandaag zijn planten
 * water gaf; een oude keer kan met datum erbij, zoals
 * 'plant water 07-12-2026'. 'planten' toont de laatste
 * keren en hoeveel dagen geleden de laatste keer was.
 * Richtlijn: om de 7 dagen controleren of ze water
 * nodig hebben (niet elke plant wil evenveel).
 * 'planten wis' wist alles. 'bewaar' zet de datums
 * mee op schijf. */
#define MAX_PLANTENDAGEN 60
#define PLANTEN_RICHTLIJN 7     /* dagen tussen controles */
static char planten_datums[MAX_PLANTENDAGEN][12];
static int aantal_plantendagen = 0;

/* Datum dd-mm-jjjj naar dagnummer, om verschillen
 * in dagen te kunnen rekenen. */
static int planten_dagnummer(const char *datum)
{
    int dag = (datum[0] - '0') * 10 + (datum[1] - '0');
    int maand = (datum[3] - '0') * 10 + (datum[4] - '0');
    int jaar = (datum[6] - '0') * 1000 + (datum[7] - '0') * 100 +
               (datum[8] - '0') * 10 + (datum[9] - '0');
    jaar -= maand <= 2;
    int era = jaar / 400;
    int joe = jaar - era * 400;
    int mp = (maand + 9) % 12;
    int doy = (153 * mp + 2) / 5 + dag - 1;
    int doe = joe * 365 + joe / 4 - joe / 100 + doy;
    return era * 146097 + doe;
}

/* Hoeveel dagen geleden was de laatste keer water?
 * -1 als er nog niets genoteerd is. */
static int planten_dagen_geleden(void)
{
    if (!aantal_plantendagen)
        return -1;
    char vandaag[12];
    vandaag_datum(vandaag);
    if (!datum_sleutel(vandaag))
        return -1;
    return planten_dagnummer(vandaag) -
           planten_dagnummer(planten_datums[aantal_plantendagen - 1]);
}

static void planten_lijst(void)
{
    if (!aantal_plantendagen) {
        print("Nog geen plantendag genoteerd, ");
        print(gebruikersnaam);
        print(".\nNoteer met: plant water\n");
        print("Oude keer kan ook: plant water 07-12-2026\n");
        return;
    }
    int begin = aantal_plantendagen > 7 ?
                aantal_plantendagen - 7 : 0;
    print("Je planten water gegeven:\n");
    for (int i = begin; i < aantal_plantendagen; i++) {
        print("  ");
        print(planten_datums[i]);
        if (i > 0) {
            print("  (");
            print_number(planten_dagnummer(planten_datums[i]) -
                         planten_dagnummer(planten_datums[i - 1]));
            print(" dagen na de vorige)");
        }
        put_char('\n');
    }
    int geleden = planten_dagen_geleden();
    print("Laatste keer: ");
    print(planten_datums[aantal_plantendagen - 1]);
    if (geleden == 0)
        print(" (vandaag). Goed bezig, ");
    else if (geleden == 1)
        print(" (gisteren). Goed bezig, ");
    else {
        print(" (");
        print_number(geleden);
        print(" dagen geleden). ");
    }
    print(gebruikersnaam);
    print("!\n");
    if (geleden >= PLANTEN_RICHTLIJN)
        print("Tijd om te controleren of ze water nodig\n"
              "hebben (richtlijn: om de 7 dagen kijken).\n");
    else {
        print("Volgende controle over ");
        print_number(PLANTEN_RICHTLIJN - geleden);
        print(PLANTEN_RICHTLIJN - geleden == 1 ?
              " dag (richtlijn: om de 7 dagen kijken).\n" :
              " dagen (richtlijn: om de 7 dagen kijken).\n");
    }
    print("Noteer met: plant water\n");
}

/* Noteer een datum, lijst blijft gesorteerd.
 * Geeft 1 als nieuw, 2 als die dag er al stond. */
static int planten_noteer(const char *datum)
{
    int sleutel = datum_sleutel(datum);
    for (int i = 0; i < aantal_plantendagen; i++)
        if (datum_sleutel(planten_datums[i]) == sleutel)
            return 2;
    if (aantal_plantendagen >= MAX_PLANTENDAGEN) {
        for (int i = 1; i < aantal_plantendagen; i++)
            kopieer_tekst(planten_datums[i - 1],
                          planten_datums[i],
                          sizeof(planten_datums[0]));
        aantal_plantendagen--;
    }
    int plek = aantal_plantendagen;
    while (plek > 0 &&
           datum_sleutel(planten_datums[plek - 1]) > sleutel) {
        kopieer_tekst(planten_datums[plek],
                      planten_datums[plek - 1],
                      sizeof(planten_datums[0]));
        plek--;
    }
    kopieer_tekst(planten_datums[plek], datum,
                  sizeof(planten_datums[0]));
    aantal_plantendagen++;
    return 1;
}

static void planten(const char *arg)
{
    if (!arg || !*arg) {
        planten_lijst();
        return;
    }
    if (str_equal_ci(arg, "wis")) {
        aantal_plantendagen = 0;
        print("Alle plantendagen gewist.\n");
        return;
    }
    /* 'water' vooraan mag, met of zonder datum erna */
    const char *p = arg;
    const char *woord_water = "water";
    int is_water = 1;
    for (int i = 0; i < 5; i++) {
        char c = arg[i];
        if (c >= 'A' && c <= 'Z')
            c = (char)(c - 'A' + 'a');
        if (c != woord_water[i])
            is_water = 0;
    }
    if (is_water && (arg[5] == ' ' || arg[5] == '\0'))
        p = arg + 5;
    while (*p == ' ')
        p++;
    char datum[12];
    if (!*p) {
        vandaag_datum(datum);
    } else {
        int i = 0;
        while (p[i] && p[i] != ' ' && i < 11) {
            datum[i] = p[i] == '/' ? '-' : p[i];
            i++;
        }
        datum[i] = '\0';
        while (p[i] == ' ')
            i++;
        if (p[i] || !datum_sleutel(datum)) {
            print("Zo noteer je planten: plant water\n");
            print("Oude keer kan ook: plant water 07-12-2026\n");
            print("Typ 'planten' voor de lijst.\n");
            return;
        }
        /* Normaliseren naar dd-mm-jjjj met nullen */
        int sleutel = datum_sleutel(datum);
        int dag = sleutel % 100;
        int maand = (sleutel / 100) % 100;
        int jaar = sleutel / 10000;
        datum[0] = (char)('0' + dag / 10);
        datum[1] = (char)('0' + dag % 10);
        datum[2] = '-';
        datum[3] = (char)('0' + maand / 10);
        datum[4] = (char)('0' + maand % 10);
        datum[5] = '-';
        datum[6] = (char)('0' + (jaar / 1000) % 10);
        datum[7] = (char)('0' + (jaar / 100) % 10);
        datum[8] = (char)('0' + (jaar / 10) % 10);
        datum[9] = (char)('0' + jaar % 10);
        datum[10] = '\0';
    }
    char vandaag[12];
    vandaag_datum(vandaag);
    if (datum_sleutel(datum) > datum_sleutel(vandaag)) {
        print("Die datum ligt in de toekomst, ");
        print(gebruikersnaam);
        print(". Dat kan ik nog niet noteren.\n");
        return;
    }
    if (planten_noteer(datum) == 2) {
        print("Die dag stond al genoteerd: planten water\n");
        print("gegeven op ");
        print(datum);
        print(".\n");
    } else {
        print("Genoteerd, ");
        print(gebruikersnaam);
        print(": planten water gegeven op ");
        print(datum);
        print(".\n");
    }
    print("Typ 'planten' voor de lijst, 'bewaar' zet het\n");
    print("op schijf.\n");
}

/* --- Sport bijhouden (nieuwe reeks, les 6 van 20) ---
 * 'sport 20 roeien' noteert 20 minuten sporten van
 * vandaag; zonder soort is het roeien, en een oude
 * keer kan met datum erbij, zoals
 * 'sport 20 roeien 13-12-2026'. 'roei 20' kan ook.
 * 'sport' toont de laatste keren, het totaal van
 * vandaag en van de laatste 7 dagen, met als doel
 * 150 minuten beweging per week. 'sport wis' wist
 * alles. 'bewaar' zet het mee op schijf. */
#define MAX_SPORT 60
#define SPORT_WEEKDOEL 150      /* minuten per week */
static int sport_minuten[MAX_SPORT];
static char sport_soorten[MAX_SPORT][16];
static char sport_datums[MAX_SPORT][12];
static int aantal_sport = 0;

/* Minuten sport op een bepaalde datum */
static int sport_op_datum(const char *datum)
{
    int totaal = 0;
    for (int i = 0; i < aantal_sport; i++)
        if (str_equal_ci(sport_datums[i], datum))
            totaal += sport_minuten[i];
    return totaal;
}

static int sport_vandaag(void)
{
    char vandaag[12];
    vandaag_datum(vandaag);
    return sport_op_datum(vandaag);
}

/* Minuten sport in de laatste 7 dagen (vandaag erbij) */
static int sport_week_totaal(void)
{
    char vandaag[12];
    vandaag_datum(vandaag);
    if (!datum_sleutel(vandaag))
        return 0;
    int nu = planten_dagnummer(vandaag);
    int totaal = 0;
    for (int i = 0; i < aantal_sport; i++) {
        int geleden = nu - planten_dagnummer(sport_datums[i]);
        if (geleden >= 0 && geleden < 7)
            totaal += sport_minuten[i];
    }
    return totaal;
}

static void sport_lijst(void)
{
    if (!aantal_sport) {
        print("Nog geen sport genoteerd, ");
        print(gebruikersnaam);
        print(".\nNoteer met: sport 20 roeien\n");
        print("Oude keer kan ook: sport 20 roeien "
              "13-12-2026\n");
        return;
    }
    int begin = aantal_sport > 7 ? aantal_sport - 7 : 0;
    print("Je sport:\n");
    for (int i = begin; i < aantal_sport; i++) {
        print("  ");
        print(sport_datums[i]);
        print("  ");
        print_number(sport_minuten[i]);
        print(" min ");
        print(sport_soorten[i]);
        put_char('\n');
    }
    print("Vandaag: ");
    print_number(sport_vandaag());
    print(" min.\nLaatste 7 dagen: ");
    int week = sport_week_totaal();
    print_number(week);
    print(" van ");
    print_number(SPORT_WEEKDOEL);
    print(" min");
    if (week >= SPORT_WEEKDOEL)
        print(" (weekdoel bereikt!). Knap, ");
    else {
        print(" (nog ");
        print_number(SPORT_WEEKDOEL - week);
        print(" min te gaan). Ge kunt dat, ");
    }
    print(gebruikersnaam);
    print("!\n");
    print("Noteer met: sport 20 roeien\n");
}

/* Noteer een sportkeer, lijst blijft op datum gesorteerd */
static void sport_noteer(int minuten, const char *soort,
                         const char *datum)
{
    if (aantal_sport >= MAX_SPORT) {
        for (int i = 1; i < aantal_sport; i++) {
            sport_minuten[i - 1] = sport_minuten[i];
            kopieer_tekst(sport_soorten[i - 1],
                          sport_soorten[i],
                          sizeof(sport_soorten[0]));
            kopieer_tekst(sport_datums[i - 1],
                          sport_datums[i],
                          sizeof(sport_datums[0]));
        }
        aantal_sport--;
    }
    int sleutel = datum_sleutel(datum);
    int plek = aantal_sport;
    while (plek > 0 &&
           datum_sleutel(sport_datums[plek - 1]) > sleutel) {
        sport_minuten[plek] = sport_minuten[plek - 1];
        kopieer_tekst(sport_soorten[plek],
                      sport_soorten[plek - 1],
                      sizeof(sport_soorten[0]));
        kopieer_tekst(sport_datums[plek],
                      sport_datums[plek - 1],
                      sizeof(sport_datums[0]));
        plek--;
    }
    sport_minuten[plek] = minuten;
    kopieer_tekst(sport_soorten[plek], soort,
                  sizeof(sport_soorten[0]));
    kopieer_tekst(sport_datums[plek], datum,
                  sizeof(sport_datums[0]));
    aantal_sport++;
}

static void sport(const char *arg)
{
    if (!arg || !*arg) {
        sport_lijst();
        return;
    }
    if (str_equal_ci(arg, "wis")) {
        aantal_sport = 0;
        print("Alle sport gewist.\n");
        return;
    }
    /* Eerst de minuten */
    const char *p = arg;
    int minuten = 0, cijfers = 0;
    while (*p >= '0' && *p <= '9') {
        minuten = minuten * 10 + (*p - '0');
        p++;
        cijfers++;
    }
    if (!cijfers || minuten < 1 || minuten > 600 ||
        (*p && *p != ' ')) {
        print("Zo noteer je sport: sport 20 roeien\n");
        print("Oude keer kan ook: sport 20 roeien "
              "13-12-2026\n");
        print("Typ 'sport' voor de lijst.\n");
        return;
    }
    while (*p == ' ')
        p++;
    /* Daarna een soort en/of een datum, in die volgorde */
    char soort[16] = "roeien";
    int soort_gezet = 0, datum_gezet = 0;
    char datum[12];
    vandaag_datum(datum);
    for (int ronde = 0; ronde < 2 && *p; ronde++) {
        char woord[16];
        int i = 0;
        while (p[i] && p[i] != ' ' && i < 15) {
            woord[i] = p[i] == '/' ? '-' : p[i];
            i++;
        }
        woord[i] = '\0';
        if (p[i] && p[i] != ' ') {
            print("Zo noteer je sport: sport 20 roeien\n");
            return;
        }
        if (datum_sleutel(woord) && !datum_gezet) {
            datum_gezet = 1;
            /* Normaliseren naar dd-mm-jjjj met nullen */
            int sleutel = datum_sleutel(woord);
            int dag = sleutel % 100;
            int maand = (sleutel / 100) % 100;
            int jaar = sleutel / 10000;
            datum[0] = (char)('0' + dag / 10);
            datum[1] = (char)('0' + dag % 10);
            datum[2] = '-';
            datum[3] = (char)('0' + maand / 10);
            datum[4] = (char)('0' + maand % 10);
            datum[5] = '-';
            datum[6] = (char)('0' + (jaar / 1000) % 10);
            datum[7] = (char)('0' + (jaar / 100) % 10);
            datum[8] = (char)('0' + (jaar / 10) % 10);
            datum[9] = (char)('0' + jaar % 10);
            datum[10] = '\0';
        } else if (!soort_gezet) {
            kopieer_tekst(soort, woord, sizeof(soort));
            soort_gezet = 1;
        } else {
            print("Zo noteer je sport: sport 20 roeien\n");
            print("Oude keer kan ook: sport 20 roeien "
                  "13-12-2026\n");
            return;
        }
        p += i;
        while (*p == ' ')
            p++;
    }
    if (*p) {
        print("Zo noteer je sport: sport 20 roeien\n");
        return;
    }
    char vandaag[12];
    vandaag_datum(vandaag);
    if (datum_sleutel(datum) > datum_sleutel(vandaag)) {
        print("Die datum ligt in de toekomst, ");
        print(gebruikersnaam);
        print(". Dat kan ik nog niet noteren.\n");
        return;
    }
    sport_noteer(minuten, soort, datum);
    print("Genoteerd, ");
    print(gebruikersnaam);
    print(": ");
    print_number(minuten);
    print(" min ");
    print(soort);
    print(" op ");
    print(datum);
    print(".\nLaatste 7 dagen: ");
    int week = sport_week_totaal();
    print_number(week);
    print(" van ");
    print_number(SPORT_WEEKDOEL);
    print(" min");
    if (week >= SPORT_WEEKDOEL)
        print(" (weekdoel bereikt!)");
    print(".\nTyp 'sport' voor de lijst, 'bewaar' zet "
          "het\nop schijf.\n");
}


/* --- Aquarium bijhouden (nieuwe reeks, les 7 van 20) ---
 * Geert houdt zijn aquarium rond 23 graden en
 * controleert met een thermometerstrip.
 * 'aquarium 23,1' noteert de watertemperatuur van
 * vandaag; een oude meting kan met datum erbij,
 * zoals 'aquarium 22,8 13-12-2026'. Meerdere
 * metingen op een dag blijven allemaal staan.
 * 'aquarium' toont de laatste metingen, het
 * gemiddelde en hoe de laatste tegenover de
 * richtlijn van 23,0 graden staat. 'aquarium wis'
 * wist alles. 'bewaar' zet het mee op schijf. */
#define MAX_AQUARIUM 60
#define AQUARIUM_RICHTLIJN 230  /* 23,0 graden in tienden */
static int aquarium_tienden[MAX_AQUARIUM];
static char aquarium_datums[MAX_AQUARIUM][12];
static int aantal_aquarium = 0;

static void print_graden(int tienden)
{
    print_kg(tienden);
}

static int aquarium_gemiddelde(void)
{
    if (!aantal_aquarium)
        return -1;
    int begin = aantal_aquarium > 7 ? aantal_aquarium - 7 : 0;
    int totaal = 0;
    for (int i = begin; i < aantal_aquarium; i++)
        totaal += aquarium_tienden[i];
    return totaal / (aantal_aquarium - begin);
}

static void aquarium_lijst(void)
{
    if (!aantal_aquarium) {
        print("Nog geen aquariumtemperatuur genoteerd, ");
        print(gebruikersnaam);
        print(".\nNoteer met: aquarium 23,1\n");
        print("Oude meting kan ook: aquarium 22,8 "
              "13-12-2026\n");
        print("Je richtlijn is rond 23,0 graden.\n");
        return;
    }
    int begin = aantal_aquarium > 7 ? aantal_aquarium - 7 : 0;
    print("Je aquarium (richtlijn rond 23,0 graden):\n");
    for (int i = begin; i < aantal_aquarium; i++) {
        print("  ");
        print(aquarium_datums[i]);
        print("  ");
        print_graden(aquarium_tienden[i]);
        print(" graden  ");
        int balk = (aquarium_tienden[i] - 200) / 2;
        if (balk < 1) balk = 1;
        if (balk > 24) balk = 24;
        for (int j = 0; j < balk; j++)
            put_char('#');
        put_char('\n');
    }
    print("Gemiddeld ");
    print_graden(aquarium_gemiddelde());
    print(" graden (laatste ");
    print_number(aantal_aquarium - begin);
    print(aantal_aquarium - begin == 1 ? " meting).\n"
                                       : " metingen).\n");
    int laatste = aquarium_tienden[aantal_aquarium - 1];
    int verschil = laatste - AQUARIUM_RICHTLIJN;
    if (verschil >= -5 && verschil <= 5) {
        print("Laatste meting zit mooi rond je richtlijn, ");
        print(gebruikersnaam);
        print(".\n");
    } else {
        print("Laatste meting is ");
        print_graden(verschil < 0 ? -verschil : verschil);
        print(verschil < 0 ? " graden onder" :
                             " graden boven");
        print(" je richtlijn");
        if (verschil < -10 || verschil > 10)
            print(".\nControleer thermometer en verwarmer");
        print(".\n");
    }
    print("Noteer met: aquarium 23,1\n");
}

/* Noteer een meting, lijst blijft op datum gesorteerd */
static void aquarium_noteer(int tienden, const char *datum)
{
    if (aantal_aquarium >= MAX_AQUARIUM) {
        for (int i = 1; i < aantal_aquarium; i++) {
            aquarium_tienden[i - 1] = aquarium_tienden[i];
            kopieer_tekst(aquarium_datums[i - 1],
                          aquarium_datums[i],
                          sizeof(aquarium_datums[0]));
        }
        aantal_aquarium--;
    }
    int sleutel = datum_sleutel(datum);
    int plek = aantal_aquarium;
    while (plek > 0 &&
           datum_sleutel(aquarium_datums[plek - 1]) > sleutel) {
        aquarium_tienden[plek] = aquarium_tienden[plek - 1];
        kopieer_tekst(aquarium_datums[plek],
                      aquarium_datums[plek - 1],
                      sizeof(aquarium_datums[0]));
        plek--;
    }
    aquarium_tienden[plek] = tienden;
    kopieer_tekst(aquarium_datums[plek], datum,
                  sizeof(aquarium_datums[0]));
    aantal_aquarium++;
}

static int aquarium_parse(const char *arg, int *tienden_uit,
                          char *datum_uit)
{
    const char *p = arg;
    while (*p == ' ')
        p++;
    int heel = 0, cijfers = 0;
    while (*p >= '0' && *p <= '9') {
        heel = heel * 10 + (*p - '0');
        p++;
        cijfers++;
    }
    int tiende = 0;
    if ((*p == ',' || *p == '.') &&
        p[1] >= '0' && p[1] <= '9') {
        tiende = p[1] - '0';
        p += 2;
        if (*p >= '0' && *p <= '9')
            return 0;
    }
    if (!cijfers || heel < 10 || heel > 35 ||
        (heel == 35 && tiende))
        return 0;
    *tienden_uit = heel * 10 + tiende;
    while (*p == ' ')
        p++;
    if (p[0] == 'g' && p[1] == 'r' && p[2] == 'a' &&
        p[3] == 'd' && p[4] == 'e' && p[5] == 'n') {
        p += 6;
        while (*p == ' ')
            p++;
    } else if (*p == 'c' || *p == 'C') {
        p++;
        while (*p == ' ')
            p++;
    }
    if (!*p) {
        vandaag_datum(datum_uit);
        return datum_sleutel(datum_uit) != 0;
    }
    int i = 0;
    while (p[i] && p[i] != ' ' && i < 11) {
        datum_uit[i] = p[i] == '/' ? '-' : p[i];
        i++;
    }
    datum_uit[i] = '\0';
    while (p[i] == ' ')
        i++;
    return !p[i] && datum_sleutel(datum_uit) != 0;
}

static void aquarium(const char *arg)
{
    if (!arg || !*arg) {
        aquarium_lijst();
        return;
    }
    if (str_equal_ci(arg, "wis")) {
        aantal_aquarium = 0;
        print("Alle aquariummetingen gewist.\n");
        return;
    }
    int tienden;
    char datum[12];
    if (!aquarium_parse(arg, &tienden, datum)) {
        print("Zo noteer je het aquarium: aquarium 23,1\n");
        print("Oude meting kan ook: aquarium 22,8 "
              "13-12-2026\n");
        print("Typ 'aquarium' voor de lijst.\n");
        return;
    }
    char vandaag[12];
    vandaag_datum(vandaag);
    if (datum_sleutel(datum) > datum_sleutel(vandaag)) {
        print("Die datum ligt in de toekomst, ");
        print(gebruikersnaam);
        print(". Dat kan ik nog niet noteren.\n");
        return;
    }
    aquarium_noteer(tienden, datum);
    print("Genoteerd, ");
    print(gebruikersnaam);
    print(": aquarium ");
    print_graden(tienden);
    print(" graden op ");
    print(datum);
    print(".\nGemiddeld ");
    print_graden(aquarium_gemiddelde());
    print(" graden, richtlijn rond 23,0.\n");
    print("Typ 'aquarium' voor de lijst, 'bewaar' zet het\n");
    print("op schijf.\n");
}

/* --- Herinneringen met datum (nieuwe reeks, les 8 van 20) ---
 * 'herinnering morgen planten water' of
 * 'herinnering 20-12-2026 tandarts' zet iets klaar op
 * een datum. 'herinnering' (of 'herinneringen') toont de
 * lijst op datum gesorteerd, met vandaag, morgen, over
 * zoveel dagen of te laat erbij. 'herinnering klaar 1'
 * haalt nummer 1 weg als het gedaan is, 'herinnering
 * wis 1' wist er een en 'herinnering wis' wist alles.
 * Dag- en weekoverzicht tonen ze mee en 'bewaar' zet ze
 * op schijf, zodat ze na herstart blijven staan. */
#define MAX_HERINNERINGEN 12
static char herinnering_datums[MAX_HERINNERINGEN][12];
static char herinnering_teksten[MAX_HERINNERINGEN][41];
static int aantal_herinneringen = 0;

static int herinnering_schrikkeljaar(int jaar)
{
    return (jaar % 4 == 0 && jaar % 100 != 0) ||
           jaar % 400 == 0;
}

static int herinnering_dagen_in_maand(int jaar, int maand)
{
    static const int dagen[] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };
    if (maand == 2 && herinnering_schrikkeljaar(jaar))
        return 29;
    return dagen[maand - 1];
}

static int herinnering_datum_geldig(int dag, int maand, int jaar)
{
    return jaar >= 2000 && jaar <= 2100 &&
           maand >= 1 && maand <= 12 &&
           dag >= 1 &&
           dag <= herinnering_dagen_in_maand(jaar, maand);
}

static void herinnering_zet_datum(char *uit, int dag,
                                  int maand, int jaar)
{
    uit[0] = (char)('0' + dag / 10);
    uit[1] = (char)('0' + dag % 10);
    uit[2] = '-';
    uit[3] = (char)('0' + maand / 10);
    uit[4] = (char)('0' + maand % 10);
    uit[5] = '-';
    uit[6] = (char)('0' + (jaar / 1000) % 10);
    uit[7] = (char)('0' + (jaar / 100) % 10);
    uit[8] = (char)('0' + (jaar / 10) % 10);
    uit[9] = (char)('0' + jaar % 10);
    uit[10] = '\0';
}

/* Lees vandaag, morgen, overmorgen of een datum zoals
 * 20-12-2026 (20/12/2026 mag ook) en maak er altijd
 * dd-mm-jjjj van. Geeft 1 als de datum echt bestaat. */
static int herinnering_parse_datumwoord(const char *woord,
                                        char *datum_uit)
{
    int extra = -1;
    if (str_equal_ci(woord, "vandaag"))
        extra = 0;
    else if (str_equal_ci(woord, "morgen"))
        extra = 1;
    else if (str_equal_ci(woord, "overmorgen"))
        extra = 2;
    if (extra >= 0) {
        char vandaag[12];
        vandaag_datum(vandaag);
        if (!datum_sleutel(vandaag))
            return 0;
        int dag = (vandaag[0] - '0') * 10 + (vandaag[1] - '0');
        int maand = (vandaag[3] - '0') * 10 +
                    (vandaag[4] - '0');
        int jaar = (vandaag[6] - '0') * 1000 +
                   (vandaag[7] - '0') * 100 +
                   (vandaag[8] - '0') * 10 +
                   (vandaag[9] - '0');
        while (extra-- > 0) {
            dag++;
            if (dag > herinnering_dagen_in_maand(jaar, maand)) {
                dag = 1;
                maand++;
                if (maand > 12) {
                    maand = 1;
                    jaar++;
                }
            }
        }
        if (!herinnering_datum_geldig(dag, maand, jaar))
            return 0;
        herinnering_zet_datum(datum_uit, dag, maand, jaar);
        return 1;
    }

    int i = 0, dag = 0, maand = 0, jaar = 0, cijfers = 0;
    while (woord[i] >= '0' && woord[i] <= '9' && cijfers < 2) {
        dag = dag * 10 + (woord[i++] - '0');
        cijfers++;
    }
    if (!cijfers || (woord[i] != '-' && woord[i] != '/'))
        return 0;
    i++;
    cijfers = 0;
    while (woord[i] >= '0' && woord[i] <= '9' && cijfers < 2) {
        maand = maand * 10 + (woord[i++] - '0');
        cijfers++;
    }
    if (!cijfers || (woord[i] != '-' && woord[i] != '/'))
        return 0;
    i++;
    cijfers = 0;
    while (woord[i] >= '0' && woord[i] <= '9' && cijfers < 4) {
        jaar = jaar * 10 + (woord[i++] - '0');
        cijfers++;
    }
    if (cijfers != 4 || woord[i] ||
        !herinnering_datum_geldig(dag, maand, jaar))
        return 0;
    herinnering_zet_datum(datum_uit, dag, maand, jaar);
    return 1;
}

/* Dagen tot herinnering i: negatief is te laat. */
static int herinnering_dagen_tot(int i)
{
    char vandaag[12];
    vandaag_datum(vandaag);
    if (!datum_sleutel(vandaag))
        return 9999;
    return planten_dagnummer(herinnering_datums[i]) -
           planten_dagnummer(vandaag);
}

static int herinnering_te_doen_aantal(void)
{
    int aantal = 0;
    for (int i = 0; i < aantal_herinneringen; i++)
        if (herinnering_dagen_tot(i) <= 0)
            aantal++;
    return aantal;
}

/* Te laat, vandaag en de komende 6 dagen: samen de
 * eerstvolgende 7 kalenderdagen. */
static int herinnering_week_aantal(void)
{
    int aantal = 0;
    for (int i = 0; i < aantal_herinneringen; i++)
        if (herinnering_dagen_tot(i) <= 6)
            aantal++;
    return aantal;
}

static void herinnering_print_status(int verschil)
{
    if (verschil < -1) {
        print_number(-verschil);
        print(" dagen te laat");
    } else if (verschil == -1) {
        print("1 dag te laat");
    } else if (verschil == 0) {
        print("vandaag");
    } else if (verschil == 1) {
        print("morgen");
    } else {
        print("over ");
        print_number(verschil);
        print(" dagen");
    }
}

static void herinnering_lijst(void)
{
    if (!aantal_herinneringen) {
        print("Nog geen herinneringen, ");
        print(gebruikersnaam);
        print(".\nZet er een klaar met: herinnering morgen "
              "planten water\n");
        print("Of met datum: herinnering 20-12-2026 "
              "tandarts\n");
        return;
    }
    print("Je herinneringen:\n");
    for (int i = 0; i < aantal_herinneringen; i++) {
        print("  ");
        print_number(i + 1);
        print(". ");
        print(herinnering_datums[i]);
        print(" (");
        herinnering_print_status(herinnering_dagen_tot(i));
        print(") ");
        print(herinnering_teksten[i]);
        put_char('\n');
    }
    int te_doen = herinnering_te_doen_aantal();
    if (te_doen > 0) {
        print_number(te_doen);
        print(te_doen == 1 ?
              " herinnering is voor vandaag of te laat.\n" :
              " herinneringen zijn voor vandaag of te laat.\n");
    }
    print("Klaar? herinnering klaar <nummer>\n");
    print("Nieuw: herinnering morgen <tekst>\n");
}

static void herinnering_verwijder(int index)
{
    for (int i = index + 1; i < aantal_herinneringen; i++) {
        kopieer_tekst(herinnering_datums[i - 1],
                      herinnering_datums[i],
                      sizeof(herinnering_datums[0]));
        kopieer_tekst(herinnering_teksten[i - 1],
                      herinnering_teksten[i],
                      sizeof(herinnering_teksten[0]));
    }
    aantal_herinneringen--;
}

static int herinnering_nummer(const char *arg, int *nummer)
{
    const char *p = arg;
    if (!arg || !lees_getal(&p, nummer))
        return 0;
    while (*p == ' ')
        p++;
    return !*p && *nummer >= 1 &&
           *nummer <= aantal_herinneringen;
}

static void herinnering(const char *arg)
{
    if (!arg || !*arg) {
        herinnering_lijst();
        return;
    }
    char woord[24];
    int i = 0;
    while (arg[i] && arg[i] != ' ' && i < 23) {
        woord[i] = arg[i];
        i++;
    }
    woord[i] = '\0';
    const char *rest = arg + i;
    while (*rest == ' ')
        rest++;

    if (str_equal_ci(woord, "wis")) {
        if (!*rest) {
            aantal_herinneringen = 0;
            print("Alle herinneringen gewist.\n");
            return;
        }
        int nummer;
        if (!herinnering_nummer(rest, &nummer)) {
            print("Welke herinnering wis ik? "
                  "Bijvoorbeeld: herinnering wis 1\n");
            print("Typ 'herinneringen' om de nummers "
                  "te zien.\n");
            return;
        }
        print("Herinnering gewist: ");
        print(herinnering_teksten[nummer - 1]);
        print(" (");
        print(herinnering_datums[nummer - 1]);
        print(").\n");
        herinnering_verwijder(nummer - 1);
        return;
    }
    if (str_equal_ci(woord, "klaar")) {
        int nummer;
        if (!herinnering_nummer(rest, &nummer)) {
            print("Welke herinnering is klaar? "
                  "Bijvoorbeeld: herinnering klaar 1\n");
            print("Typ 'herinneringen' om de nummers "
                  "te zien.\n");
            return;
        }
        print("Knap, ");
        print(gebruikersnaam);
        print("! Klaar: ");
        print(herinnering_teksten[nummer - 1]);
        print(" (");
        print(herinnering_datums[nummer - 1]);
        print(").\n");
        herinnering_verwijder(nummer - 1);
        return;
    }

    char datum[12];
    if (!herinnering_parse_datumwoord(woord, datum) || !*rest) {
        print("Zo zet je een herinnering klaar:\n");
        print("herinnering morgen planten water\n");
        print("herinnering 20-12-2026 tandarts\n");
        print("Typ 'herinneringen' voor de lijst.\n");
        return;
    }
    if (aantal_herinneringen >= MAX_HERINNERINGEN) {
        print("Je herinneringenlijst is vol (");
        print_number(MAX_HERINNERINGEN);
        print("). Maak er eerst een klaar met:\n");
        print("herinnering klaar <nummer>\n");
        return;
    }
    int sleutel = datum_sleutel(datum);
    int plek = aantal_herinneringen;
    while (plek > 0 &&
           datum_sleutel(herinnering_datums[plek - 1]) > sleutel) {
        kopieer_tekst(herinnering_datums[plek],
                      herinnering_datums[plek - 1],
                      sizeof(herinnering_datums[0]));
        kopieer_tekst(herinnering_teksten[plek],
                      herinnering_teksten[plek - 1],
                      sizeof(herinnering_teksten[0]));
        plek--;
    }
    kopieer_tekst(herinnering_datums[plek], datum,
                  sizeof(herinnering_datums[0]));
    kopieer_tekst(herinnering_teksten[plek], rest,
                  sizeof(herinnering_teksten[0]));
    aantal_herinneringen++;
    print("Herinnering gezet, ");
    print(gebruikersnaam);
    print(": ");
    print(herinnering_datums[plek]);
    print(" (");
    herinnering_print_status(herinnering_dagen_tot(plek));
    print(") ");
    print(herinnering_teksten[plek]);
    print(".\nTyp 'herinneringen' voor de lijst, 'bewaar' zet\n");
    print("ze op schijf.\n");
}

/* --- Stappen bijhouden (nieuwe reeks, les 9 van 20) ---
 * 'stappen 6500' noteert het totaal van vandaag
 * (6.500 met punt kan ook); een oude dag kan met
 * datum erbij, zoals 'stappen 7200 13-12-2026'.
 * Dezelfde dag opnieuw noteren werkt het totaal bij.
 * 'stappen' toont de laatste dagen met balkje tegen
 * het dagdoel van 8.000 stappen en het gemiddelde
 * van de laatste 7 dagen. 'stappen wis' wist alles.
 * 'bewaar' zet het mee op schijf. */
#define MAX_STAPPEN 60
#define STAPPEN_DOEL 8000       /* stappen per dag */
static int stappen_aantallen[MAX_STAPPEN];
static char stappen_datums[MAX_STAPPEN][12];
static int aantal_stappendagen = 0;

static int stappen_op_datum(const char *datum)
{
    for (int i = 0; i < aantal_stappendagen; i++)
        if (str_equal_ci(stappen_datums[i], datum))
            return stappen_aantallen[i];
    return 0;
}

static int stappen_vandaag(void)
{
    char vandaag[12];
    vandaag_datum(vandaag);
    return stappen_op_datum(vandaag);
}

/* Totaal en aantal genoteerde dagen in laatste 7 dagen */
static void stappen_week(int *totaal, int *dagen,
                         int *doeldagen)
{
    *totaal = 0;
    *dagen = 0;
    *doeldagen = 0;
    char vandaag[12];
    vandaag_datum(vandaag);
    if (!datum_sleutel(vandaag))
        return;
    int nu = planten_dagnummer(vandaag);
    for (int i = 0; i < aantal_stappendagen; i++) {
        int geleden = nu - planten_dagnummer(stappen_datums[i]);
        if (geleden >= 0 && geleden < 7) {
            *totaal += stappen_aantallen[i];
            (*dagen)++;
            if (stappen_aantallen[i] >= STAPPEN_DOEL)
                (*doeldagen)++;
        }
    }
}

static void stappen_lijst(void)
{
    if (!aantal_stappendagen) {
        print("Nog geen stappen genoteerd, ");
        print(gebruikersnaam);
        print(".\nNoteer met: stappen 6500\n");
        print("Oude dag kan ook: stappen 7200 "
              "13-12-2026\n");
        return;
    }
    int begin = aantal_stappendagen > 7 ?
                aantal_stappendagen - 7 : 0;
    print("Je stappen (doel ");
    print_number(STAPPEN_DOEL);
    print(" per dag):\n");
    for (int i = begin; i < aantal_stappendagen; i++) {
        print("  ");
        print(stappen_datums[i]);
        print("  ");
        print_number(stappen_aantallen[i]);
        print(" stappen ");
        int balk = stappen_aantallen[i] / 400;
        if (balk > 20) balk = 20;
        for (int b = 0; b < 20; b++)
            put_char(b < balk ? '#' : '.');
        if (stappen_aantallen[i] >= STAPPEN_DOEL)
            print(" doel!");
        put_char('\n');
    }
    int vandaag = stappen_vandaag();
    print("Vandaag: ");
    print_number(vandaag);
    print(" van ");
    print_number(STAPPEN_DOEL);
    print(" stappen");
    if (vandaag >= STAPPEN_DOEL)
        print(" (doel bereikt!). Knap, ");
    else {
        print(" (nog ");
        print_number(STAPPEN_DOEL - vandaag);
        print(" te gaan). Ge kunt dat, ");
    }
    print(gebruikersnaam);
    print("!\n");
    int totaal, dagen, doeldagen;
    stappen_week(&totaal, &dagen, &doeldagen);
    if (dagen > 0) {
        print("Laatste 7 dagen: gemiddeld ");
        print_number(totaal / dagen);
        print(" stappen per genoteerde dag, ");
        print_number(doeldagen);
        print(doeldagen == 1 ? " dag" : " dagen");
        print(" op doel.\n");
    }
    print("Noteer met: stappen 6500\n");
}

/* Noteer een dagtotaal; dezelfde dag werkt bij en de
 * lijst blijft op datum gesorteerd. */
static void stappen_noteer(int aantal, const char *datum)
{
    for (int i = 0; i < aantal_stappendagen; i++) {
        if (str_equal_ci(stappen_datums[i], datum)) {
            stappen_aantallen[i] = aantal;
            return;
        }
    }
    if (aantal_stappendagen >= MAX_STAPPEN) {
        for (int i = 1; i < aantal_stappendagen; i++) {
            stappen_aantallen[i - 1] = stappen_aantallen[i];
            kopieer_tekst(stappen_datums[i - 1],
                          stappen_datums[i],
                          sizeof(stappen_datums[0]));
        }
        aantal_stappendagen--;
    }
    int sleutel = datum_sleutel(datum);
    int plek = aantal_stappendagen;
    while (plek > 0 &&
           datum_sleutel(stappen_datums[plek - 1]) > sleutel) {
        stappen_aantallen[plek] = stappen_aantallen[plek - 1];
        kopieer_tekst(stappen_datums[plek],
                      stappen_datums[plek - 1],
                      sizeof(stappen_datums[0]));
        plek--;
    }
    stappen_aantallen[plek] = aantal;
    kopieer_tekst(stappen_datums[plek], datum,
                  sizeof(stappen_datums[0]));
    aantal_stappendagen++;
}

static void stappen(const char *arg)
{
    if (!arg || !*arg) {
        stappen_lijst();
        return;
    }
    if (str_equal_ci(arg, "wis")) {
        aantal_stappendagen = 0;
        print("Alle stappen gewist.\n");
        return;
    }
    /* Eerst het aantal; een punt als duizendtalscheiding
     * mag, zoals 6.500. */
    const char *p = arg;
    int aantal = 0, cijfers = 0;
    while ((*p >= '0' && *p <= '9') ||
           (*p == '.' && cijfers &&
            p[1] >= '0' && p[1] <= '9')) {
        if (*p != '.') {
            aantal = aantal * 10 + (*p - '0');
            cijfers++;
        }
        p++;
    }
    if (!cijfers || aantal < 1 || aantal > 60000 ||
        (*p && *p != ' ')) {
        print("Zo noteer je stappen: stappen 6500\n");
        print("Oude dag kan ook: stappen 7200 "
              "13-12-2026\n");
        print("Typ 'stappen' voor de lijst.\n");
        return;
    }
    while (*p == ' ')
        p++;
    char datum[12];
    vandaag_datum(datum);
    if (*p) {
        char woord[16];
        int i = 0;
        while (p[i] && p[i] != ' ' && i < 15) {
            woord[i] = p[i] == '/' ? '-' : p[i];
            i++;
        }
        woord[i] = '\0';
        if ((p[i] && p[i] != ' ') || !datum_sleutel(woord)) {
            print("Zo noteer je stappen: stappen 6500\n");
            print("Oude dag kan ook: stappen 7200 "
                  "13-12-2026\n");
            return;
        }
        int sleutel = datum_sleutel(woord);
        int dag = sleutel % 100;
        int maand = (sleutel / 100) % 100;
        int jaar = sleutel / 10000;
        datum[0] = (char)('0' + dag / 10);
        datum[1] = (char)('0' + dag % 10);
        datum[2] = '-';
        datum[3] = (char)('0' + maand / 10);
        datum[4] = (char)('0' + maand % 10);
        datum[5] = '-';
        datum[6] = (char)('0' + (jaar / 1000) % 10);
        datum[7] = (char)('0' + (jaar / 100) % 10);
        datum[8] = (char)('0' + (jaar / 10) % 10);
        datum[9] = (char)('0' + jaar % 10);
        datum[10] = '\0';
        p += i;
        while (*p == ' ')
            p++;
        if (*p) {
            print("Zo noteer je stappen: stappen 6500\n");
            return;
        }
    }
    char vandaag[12];
    vandaag_datum(vandaag);
    if (datum_sleutel(datum) > datum_sleutel(vandaag)) {
        print("Die datum ligt in de toekomst, ");
        print(gebruikersnaam);
        print(". Dat kan ik nog niet noteren.\n");
        return;
    }
    stappen_noteer(aantal, datum);
    print("Genoteerd, ");
    print(gebruikersnaam);
    print(": ");
    print_number(aantal);
    print(" stappen op ");
    print(datum);
    if (aantal >= STAPPEN_DOEL)
        print(" (dagdoel bereikt!)");
    else {
        print(" (nog ");
        print_number(STAPPEN_DOEL - aantal);
        print(" tot je doel van ");
        print_number(STAPPEN_DOEL);
        print(")");
    }
    print(".\nTyp 'stappen' voor de lijst, 'bewaar' zet "
          "het\nop schijf.\n");
}


/* --- Aandelen en dividend (nieuwe reeks, les 14) ---
 * 'aandeel proximus 5862 0,30' noteert een positie:
 * naam, aantal stuks en het verwachte dividend per
 * aandeel per jaar in euro. Een koers mag erbij:
 * 'aandeel proximus 5862 0,30 6,44', dan rekent
 * Alissa ook de waarde uit. Dezelfde naam opnieuw
 * noteren werkt de positie bij. 'aandelen' (of
 * 'dividend') toont de lijst met bruto en netto
 * dividend per jaar; netto is na 30% Belgische
 * dividendbelasting. 'aandeel wis proximus' wist
 * een positie, 'aandeel wis' wist alles. Alissa
 * koopt of verkoopt niets en verwacht dividend is
 * geen garantie. 'bewaar' zet het mee op schijf. */
#define MAX_AANDELEN 12
#define AANDEEL_NAAM_LENGTE 24
static char aandeel_namen[MAX_AANDELEN][AANDEEL_NAAM_LENGTE];
static int aandeel_aantallen[MAX_AANDELEN];
static int aandeel_dividend_cent[MAX_AANDELEN];
static int aandeel_koers_cent[MAX_AANDELEN];
static int aantal_aandelen = 0;

/* Getal als tekst met punten als duizendtalscheiding,
 * zoals 5.862. Geeft de nieuwe lengte terug. */
static int aandelen_getal_tekst(char *buf, int n, int waarde)
{
    char omgekeerd[16];
    int m = 0;
    if (!waarde)
        omgekeerd[m++] = '0';
    while (waarde > 0) {
        omgekeerd[m++] = (char)('0' + waarde % 10);
        waarde /= 10;
    }
    for (int i = m - 1; i >= 0; i--) {
        buf[n++] = omgekeerd[i];
        if (i > 0 && i % 3 == 0)
            buf[n++] = '.';
    }
    buf[n] = '\0';
    return n;
}

/* Centen als eurotekst, zoals 1.758,60. */
static void aandelen_euro_tekst(char *buf, int centen)
{
    int n = aandelen_getal_tekst(buf, 0, centen / 100);
    buf[n++] = ',';
    buf[n++] = (char)('0' + (centen / 10) % 10);
    buf[n++] = (char)('0' + centen % 10);
    buf[n] = '\0';
}

static void aandelen_print_euro(int centen)
{
    char buf[24];
    aandelen_euro_tekst(buf, centen);
    print(buf);
    print(" euro");
}

/* Netto na 30% belasting, afgerond op de cent.
 * In stukjes gerekend zodat grote bedragen niet
 * over de rand van een int gaan. */
static int aandelen_netto(int bruto_cent)
{
    return (bruto_cent / 10) * 7 +
           ((bruto_cent % 10) * 7 + 5) / 10;
}

static int aandelen_bruto_totaal(void)
{
    int totaal = 0;
    for (int i = 0; i < aantal_aandelen; i++)
        totaal += aandeel_aantallen[i] *
                  aandeel_dividend_cent[i];
    return totaal;
}

static int aandelen_waarde_totaal(void)
{
    int totaal = 0;
    for (int i = 0; i < aantal_aandelen; i++)
        totaal += aandeel_aantallen[i] *
                  aandeel_koers_cent[i];
    return totaal;
}

static int aandelen_zoek(const char *naam)
{
    for (int i = 0; i < aantal_aandelen; i++)
        if (str_equal_ci(naam, aandeel_namen[i]))
            return i;
    return -1;
}

static int aandelen_naam_ok(const char *naam)
{
    int lengte = str_len(naam);
    if (lengte < 2 || lengte >= AANDEEL_NAAM_LENGTE)
        return 0;
    for (int i = 0; naam[i]; i++) {
        char c = naam[i];
        if (!((c >= 'a' && c <= 'z') ||
              (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') || c == '-'))
            return 0;
    }
    return !str_equal_ci(naam, "wis");
}

/* Zet een positie in de lijst (nieuw of bijwerken).
 * Geeft 1 als het lukte, 0 als de lijst vol is en
 * -1 als de bedragen te groot worden om netjes
 * mee te rekenen. */
static int aandelen_zet(const char *naam, int aantal,
                        int dividend_cent, int koers_cent,
                        int *bestond)
{
    if (dividend_cent > 0 &&
        aantal > 500000000 / dividend_cent)
        return -1;
    if (koers_cent > 0 &&
        aantal > 1500000000 / koers_cent)
        return -1;
    int plek = aandelen_zoek(naam);
    if (bestond)
        *bestond = plek >= 0;
    int bruto_totaal = 0, waarde_totaal = 0;
    for (int i = 0; i < aantal_aandelen; i++) {
        if (i == plek)
            continue;
        bruto_totaal += aandeel_aantallen[i] *
                        aandeel_dividend_cent[i];
        waarde_totaal += aandeel_aantallen[i] *
                         aandeel_koers_cent[i];
    }
    if (bruto_totaal + aantal * dividend_cent >
            1500000000 ||
        waarde_totaal + aantal * koers_cent >
            1500000000)
        return -1;
    if (plek < 0) {
        if (aantal_aandelen >= MAX_AANDELEN)
            return 0;
        plek = aantal_aandelen++;
        kopieer_tekst(aandeel_namen[plek], naam,
                      AANDEEL_NAAM_LENGTE);
    }
    aandeel_aantallen[plek] = aantal;
    aandeel_dividend_cent[plek] = dividend_cent;
    aandeel_koers_cent[plek] = koers_cent;
    return 1;
}

static void aandelen_lijst(void)
{
    if (!aantal_aandelen) {
        print("Nog geen aandelen genoteerd, ");
        print(gebruikersnaam);
        print(".\nNoteer met: aandeel proximus 5862 0,30\n");
        print("Koers erbij kan ook: aandeel proximus "
              "5862 0,30 6,44\n");
        return;
    }
    print("Je aandelen en verwacht dividend per jaar, ");
    print(gebruikersnaam);
    print(":\n");
    for (int i = 0; i < aantal_aandelen; i++) {
        char aantal_tekst[20];
        aandelen_getal_tekst(aantal_tekst, 0,
                             aandeel_aantallen[i]);
        int bruto = aandeel_aantallen[i] *
                    aandeel_dividend_cent[i];
        print("  ");
        print(aandeel_namen[i]);
        print(": ");
        print(aantal_tekst);
        print(" x, dividend ");
        aandelen_print_euro(aandeel_dividend_cent[i]);
        print("/aandeel\n    bruto ");
        aandelen_print_euro(bruto);
        print(", netto ");
        aandelen_print_euro(aandelen_netto(bruto));
        print("\n");
        if (aandeel_koers_cent[i] > 0) {
            print("    koers ");
            aandelen_print_euro(aandeel_koers_cent[i]);
            print(", waarde ");
            aandelen_print_euro(aandeel_aantallen[i] *
                                aandeel_koers_cent[i]);
            print("\n");
        }
    }
    int bruto = aandelen_bruto_totaal();
    int netto = aandelen_netto(bruto);
    print("Totaal per jaar: bruto ");
    aandelen_print_euro(bruto);
    print(", netto ");
    aandelen_print_euro(netto);
    print("\n  (netto is na 30% Belgische "
          "dividendbelasting)\n");
    print("Gemiddeld netto ");
    aandelen_print_euro((netto + 6) / 12);
    print(" per maand.\n");
    int waarde = aandelen_waarde_totaal();
    if (waarde > 0) {
        print("Waarde van je posities met koers: ");
        aandelen_print_euro(waarde);
        print(".\n");
    }
    print("Verwacht dividend is geen garantie; ik koop "
          "of verkoop niets.\n");
    print("Noteer: aandeel <naam> <aantal> <dividend> "
          "[koers]\n");
    print("Wissen: aandeel wis <naam>. Bewaar zet het "
          "op schijf.\n");
}

/* Lees een aantal stuks; een punt als
 * duizendtalscheiding mag, zoals 5.862. */
static int aandelen_parse_aantal(const char **pp, int *uit)
{
    const char *p = *pp;
    while (*p == ' ')
        p++;
    int aantal = 0, cijfers = 0;
    while ((*p >= '0' && *p <= '9') ||
           (*p == '.' && cijfers &&
            p[1] >= '0' && p[1] <= '9')) {
        if (*p != '.') {
            aantal = aantal * 10 + (*p - '0');
            if (aantal > 100000)
                return 0;
            cijfers++;
        }
        p++;
    }
    if (!cijfers || aantal < 1 || (*p && *p != ' '))
        return 0;
    *pp = p;
    *uit = aantal;
    return 1;
}

/* Lees een eurobedrag als centen: 0,30 of 2.43 of 5.
 * Hoogstens twee cijfers na de komma. */
static int aandelen_parse_euro(const char **pp, int *uit,
                               int max_cent)
{
    const char *p = *pp;
    while (*p == ' ')
        p++;
    int euro = 0, cijfers = 0;
    while (*p >= '0' && *p <= '9') {
        euro = euro * 10 + (*p - '0');
        if (euro > max_cent / 100)
            return 0;
        cijfers++;
        p++;
    }
    if (!cijfers)
        return 0;
    int centen = euro * 100;
    if (*p == ',' || *p == '.') {
        p++;
        if (*p < '0' || *p > '9')
            return 0;
        centen += (*p - '0') * 10;
        p++;
        if (*p >= '0' && *p <= '9') {
            centen += *p - '0';
            p++;
        }
    }
    if (centen > max_cent || (*p && *p != ' '))
        return 0;
    *pp = p;
    *uit = centen;
    return 1;
}

static void aandelen_uitleg(void)
{
    print("Zo noteer je een aandeel, ");
    print(gebruikersnaam);
    print(":\naandeel proximus 5862 0,30\n");
    print("Koers erbij kan ook: aandeel proximus "
          "5862 0,30 6,44\n");
    print("Typ 'aandelen' voor de lijst met bruto "
          "en netto.\n");
}

static void aandelen(const char *arg)
{
    if (!arg || !*arg) {
        aandelen_lijst();
        return;
    }
    char naam[AANDEEL_NAAM_LENGTE];
    int i = 0;
    while (arg[i] && arg[i] != ' ' &&
           i < AANDEEL_NAAM_LENGTE - 1) {
        naam[i] = arg[i];
        i++;
    }
    naam[i] = '\0';
    if (arg[i] && arg[i] != ' ') {
        aandelen_uitleg();
        return;
    }
    const char *rest = arg + i;
    while (*rest == ' ')
        rest++;
    if (str_equal_ci(naam, "wis")) {
        if (!*rest) {
            int oud = aantal_aandelen;
            aantal_aandelen = 0;
            print_number(oud);
            print(oud == 1 ? " aandeel gewist.\n"
                           : " aandelen gewist.\n");
            return;
        }
        char wis_naam[AANDEEL_NAAM_LENGTE];
        int j = 0;
        while (rest[j] && rest[j] != ' ' &&
               j < AANDEEL_NAAM_LENGTE - 1) {
            wis_naam[j] = rest[j];
            j++;
        }
        wis_naam[j] = '\0';
        const char *staart = rest + j;
        while (*staart == ' ')
            staart++;
        int plek = *staart ? -1 : aandelen_zoek(wis_naam);
        if (plek < 0) {
            print("Aandeel '");
            print(wis_naam);
            print("' vind ik niet. Typ 'aandelen' "
                  "voor de lijst.\n");
            return;
        }
        for (int k = plek + 1; k < aantal_aandelen; k++) {
            kopieer_tekst(aandeel_namen[k - 1],
                          aandeel_namen[k],
                          AANDEEL_NAAM_LENGTE);
            aandeel_aantallen[k - 1] = aandeel_aantallen[k];
            aandeel_dividend_cent[k - 1] =
                aandeel_dividend_cent[k];
            aandeel_koers_cent[k - 1] =
                aandeel_koers_cent[k];
        }
        aantal_aandelen--;
        print("Aandeel '");
        print(wis_naam);
        print("' gewist.\n");
        return;
    }
    if (!aandelen_naam_ok(naam)) {
        aandelen_uitleg();
        return;
    }
    int aantal, dividend_cent, koers_cent = 0;
    const char *p = rest;
    if (!aandelen_parse_aantal(&p, &aantal) ||
        !aandelen_parse_euro(&p, &dividend_cent, 10000)) {
        aandelen_uitleg();
        return;
    }
    while (*p == ' ')
        p++;
    if (*p && !aandelen_parse_euro(&p, &koers_cent, 100000)) {
        aandelen_uitleg();
        return;
    }
    while (*p == ' ')
        p++;
    if (*p) {
        aandelen_uitleg();
        return;
    }
    int bestond = 0;
    int uitkomst = aandelen_zet(naam, aantal,
                                dividend_cent, koers_cent,
                                &bestond);
    if (uitkomst == 0) {
        print("Je lijst zit vol (");
        print_number(MAX_AANDELEN);
        print(" aandelen). Wis er eerst een met "
              "aandeel wis <naam>.\n");
        return;
    }
    if (uitkomst < 0) {
        print("Dat bedrag wordt te groot om netjes "
              "mee te rekenen, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    int bruto = aantal * dividend_cent;
    char aantal_tekst[20];
    aandelen_getal_tekst(aantal_tekst, 0, aantal);
    print(bestond ? "Aandeel bijgewerkt, "
                  : "Aandeel genoteerd, ");
    print(gebruikersnaam);
    print(": ");
    print(naam);
    print(", ");
    print(aantal_tekst);
    print(" x, dividend ");
    aandelen_print_euro(dividend_cent);
    print("/aandeel.\nVerwacht per jaar: bruto ");
    aandelen_print_euro(bruto);
    print(", netto ");
    aandelen_print_euro(aandelen_netto(bruto));
    print(" na 30% belasting.\n");
    print("Typ 'aandelen' voor de lijst, 'bewaar' zet "
          "het op schijf.\n");
}

/* --- Maandkosten en abonnementen (nieuwe reeks, les 15) ---
 * 'kost internet 49,99' noteert een vaste kost per
 * maand. Een jaarkost kan ook: 'kost verzekering
 * 600 jaar'; Alissa rekent die om naar per maand.
 * Dezelfde naam opnieuw noteren werkt de kost bij.
 * 'kosten' (of 'abonnementen') toont de lijst met
 * het totaal per maand en per jaar, de grootste
 * kost, en - als er aandelen genoteerd staan -
 * hoeveel van je maandkosten je verwachte netto
 * dividend per maand dekt. 'kost wis internet'
 * wist er een, 'kost wis' wist alles. Alissa betaalt
 * niets en zegt erbij dat verwacht dividend geen
 * garantie is. 'bewaar' zet het mee op schijf. */
#define MAX_KOSTEN 16
static char kost_namen[MAX_KOSTEN][AANDEEL_NAAM_LENGTE];
static int kost_cent[MAX_KOSTEN];
static int kost_per_jaar[MAX_KOSTEN];
static int aantal_kosten = 0;

static int kosten_zoek(const char *naam)
{
    for (int i = 0; i < aantal_kosten; i++)
        if (str_equal_ci(naam, kost_namen[i]))
            return i;
    return -1;
}

/* Een kost omgerekend naar centen per maand. */
static int kost_per_maand_cent(int i)
{
    if (!kost_per_jaar[i])
        return kost_cent[i];
    return (kost_cent[i] + 6) / 12;
}

static int kosten_maand_totaal(void)
{
    int totaal = 0;
    for (int i = 0; i < aantal_kosten; i++)
        totaal += kost_per_maand_cent(i);
    return totaal;
}

static int kosten_jaar_totaal(void)
{
    int totaal = 0;
    for (int i = 0; i < aantal_kosten; i++)
        totaal += kost_per_jaar[i] ? kost_cent[i]
                                   : kost_cent[i] * 12;
    return totaal;
}

/* Zet een kost in de lijst (nieuw of bijwerken).
 * Geeft 1 als het lukte en 0 als de lijst vol is. */
static int kosten_zet(const char *naam, int cent,
                      int per_jaar, int *bestond)
{
    int plek = kosten_zoek(naam);
    if (bestond)
        *bestond = plek >= 0;
    if (plek < 0) {
        if (aantal_kosten >= MAX_KOSTEN)
            return 0;
        plek = aantal_kosten++;
        kopieer_tekst(kost_namen[plek], naam,
                      AANDEEL_NAAM_LENGTE);
    }
    kost_cent[plek] = cent;
    kost_per_jaar[plek] = per_jaar;
    return 1;
}

static void kosten_lijst(void)
{
    if (!aantal_kosten) {
        print("Nog geen maandkosten genoteerd, ");
        print(gebruikersnaam);
        print(".\nNoteer met: kost internet 49,99\n");
        print("Jaarkost kan ook: kost verzekering "
              "600 jaar\n");
        return;
    }
    print("Je vaste kosten, ");
    print(gebruikersnaam);
    print(":\n");
    int grootste = 0;
    for (int i = 0; i < aantal_kosten; i++) {
        print("  ");
        print(kost_namen[i]);
        print(": ");
        aandelen_print_euro(kost_cent[i]);
        print(kost_per_jaar[i] ? " per jaar" : " per maand");
        if (kost_per_jaar[i]) {
            print(" (");
            aandelen_print_euro(kost_per_maand_cent(i));
            print(" per maand)");
        }
        print("\n");
        if (kost_per_maand_cent(i) >
            kost_per_maand_cent(grootste))
            grootste = i;
    }
    int maand = kosten_maand_totaal();
    print("Totaal: ");
    aandelen_print_euro(maand);
    print(" per maand, ");
    aandelen_print_euro(kosten_jaar_totaal());
    print(" per jaar.\n");
    print("Grootste kost: ");
    print(kost_namen[grootste]);
    print(" met ");
    aandelen_print_euro(kost_per_maand_cent(grootste));
    print(" per maand.\n");
    if (aantal_aandelen > 0 && maand > 0) {
        int netto_maand =
            (aandelen_netto(aandelen_bruto_totaal()) + 6) / 12;
        print("Je verwacht netto dividend is ");
        aandelen_print_euro(netto_maand);
        print(" per maand;\n");
        print("dat dekt ");
        print_number(netto_maand * 100 / maand);
        print("% van je maandkosten");
        if (netto_maand >= maand) {
            print(", er blijft ");
            aandelen_print_euro(netto_maand - maand);
            print(" over.\n");
        } else {
            print(", er blijft ");
            aandelen_print_euro(maand - netto_maand);
            print(" per maand\n");
            print("te betalen. Verwacht dividend is "
                  "geen garantie.\n");
        }
    }
    print("Noteer: kost <naam> <bedrag> [maand|jaar]\n");
    print("Wissen: kost wis <naam>. Bewaar zet het "
          "op schijf.\n");
}

static void kosten_uitleg(void)
{
    print("Zo noteer je een vaste kost, ");
    print(gebruikersnaam);
    print(":\nkost internet 49,99\n");
    print("Jaarkost kan ook: kost verzekering "
          "600 jaar\n");
    print("Typ 'kosten' voor de lijst met het "
          "totaal per maand.\n");
}

static void kosten(const char *arg)
{
    if (!arg || !*arg) {
        kosten_lijst();
        return;
    }
    char naam[AANDEEL_NAAM_LENGTE];
    int i = 0;
    while (arg[i] && arg[i] != ' ' &&
           i < AANDEEL_NAAM_LENGTE - 1) {
        naam[i] = arg[i];
        i++;
    }
    naam[i] = '\0';
    if (arg[i] && arg[i] != ' ') {
        kosten_uitleg();
        return;
    }
    const char *rest = arg + i;
    while (*rest == ' ')
        rest++;
    if (str_equal_ci(naam, "wis")) {
        if (!*rest) {
            int oud = aantal_kosten;
            aantal_kosten = 0;
            print_number(oud);
            print(oud == 1 ? " kost gewist.\n"
                           : " kosten gewist.\n");
            return;
        }
        char wis_naam[AANDEEL_NAAM_LENGTE];
        int j = 0;
        while (rest[j] && rest[j] != ' ' &&
               j < AANDEEL_NAAM_LENGTE - 1) {
            wis_naam[j] = rest[j];
            j++;
        }
        wis_naam[j] = '\0';
        const char *staart = rest + j;
        while (*staart == ' ')
            staart++;
        int plek = *staart ? -1 : kosten_zoek(wis_naam);
        if (plek < 0) {
            print("Kost '");
            print(wis_naam);
            print("' vind ik niet. Typ 'kosten' "
                  "voor de lijst.\n");
            return;
        }
        for (int k = plek + 1; k < aantal_kosten; k++) {
            kopieer_tekst(kost_namen[k - 1],
                          kost_namen[k],
                          AANDEEL_NAAM_LENGTE);
            kost_cent[k - 1] = kost_cent[k];
            kost_per_jaar[k - 1] = kost_per_jaar[k];
        }
        aantal_kosten--;
        print("Kost '");
        print(wis_naam);
        print("' gewist.\n");
        return;
    }
    if (!aandelen_naam_ok(naam)) {
        kosten_uitleg();
        return;
    }
    int cent;
    const char *p = rest;
    if (!aandelen_parse_euro(&p, &cent, 10000000) ||
        cent < 1) {
        kosten_uitleg();
        return;
    }
    while (*p == ' ')
        p++;
    int per_jaar = 0;
    if (*p) {
        char periode[8];
        int j = 0;
        while (p[j] && p[j] != ' ' && j < 7) {
            periode[j] = p[j];
            j++;
        }
        periode[j] = '\0';
        const char *staart = p + j;
        while (*staart == ' ')
            staart++;
        if (*staart ||
            (!str_equal_ci(periode, "maand") &&
             !str_equal_ci(periode, "jaar"))) {
            kosten_uitleg();
            return;
        }
        per_jaar = str_equal_ci(periode, "jaar");
    }
    int bestond = 0;
    if (!kosten_zet(naam, cent, per_jaar, &bestond)) {
        print("Je lijst zit vol (");
        print_number(MAX_KOSTEN);
        print(" kosten). Wis er eerst een met "
              "kost wis <naam>.\n");
        return;
    }
    print(bestond ? "Kost bijgewerkt, "
                  : "Kost genoteerd, ");
    print(gebruikersnaam);
    print(": ");
    print(naam);
    print(", ");
    aandelen_print_euro(cent);
    print(per_jaar ? " per jaar" : " per maand");
    if (per_jaar) {
        print(" (");
        aandelen_print_euro((cent + 6) / 12);
        print(" per maand)");
    }
    print(".\nTotaal nu ");
    aandelen_print_euro(kosten_maand_totaal());
    print(" per maand. Typ 'kosten' voor de lijst,\n");
    print("'bewaar' zet het op schijf.\n");
}

/* --- Weer (nog geen internet) --- */

static void weer(void)
{
    print("Dat weet ik nog niet, ");
    print(gebruikersnaam);
    print(": ik kan nog geen weer ophalen.\n");
    print("Mijn voorspelling: kijk even uit het raam,\n");
    print("dat is voorlopig mijn weerstation!\n");
}

/* --- Muziek via de PC-speaker --- */

/* Teller van de PIT-chip (kanaal 0), telt af aan 1,193 MHz */
static int pit_teller(void)
{
    outb(0x43, 0x00);               /* teller vastzetten om te lezen */
    int laag = inb(0x40);
    int hoog = inb(0x40);
    return laag | (hoog << 8);
}

static void wacht_ms(int ms)
{
    int resterend = ms * 1193;      /* PIT-tikken per milliseconde */
    int vorige = pit_teller();
    long veiligheid = 0;
    while (resterend > 0 && veiligheid < 20000000L) {
        int nu = pit_teller();
        int delta = (vorige - nu) & 0xffff;
        vorige = nu;
        resterend -= delta;
        veiligheid++;
    }
}

static void speaker_noot(int frequentie, int ms)
{
    if (frequentie > 0) {
        int deler = 1193180 / frequentie;
        outb(0x43, 0xb6);           /* kanaal 2, blokgolf */
        outb(0x42, (u8)(deler & 0xff));
        outb(0x42, (u8)((deler >> 8) & 0xff));
        outb(0x61, (u8)(inb(0x61) | 0x03));  /* speaker aan */
    }
    wacht_ms(ms);
    outb(0x61, (u8)(inb(0x61) & ~0x03));     /* speaker uit */
    wacht_ms(30);                   /* korte pauze tussen noten */
}

/* Liedjes voor 'muziek' en de grafische Muziek-app.
 * 0 = Vader Jacob, 1 = Ode aan de vreugde,
 * 2 = Alissa's eigen liedje. */
static void speel_liedje(int liedje)
{
    static const int vader_jacob[] = {
        262, 294, 330, 262, 262, 294, 330, 262,
        330, 349, 392, 330, 349, 392
    };
    static const int ode[] = {
        330, 330, 349, 392, 392, 349, 330, 294,
        262, 262, 294, 330, 330, 294, 294
    };
    static const int alissa[] = {
        262, 330, 392, 523, 392, 440, 392, 330,
        349, 330, 294, 262, 294, 330, 262
    };
    const int *noten = liedje == 1 ? ode :
                       liedje == 2 ? alissa : vader_jacob;
    int aantal = liedje == 0 ? 14 : 15;
    for (int i = 0; i < aantal; i++)
        speaker_noot(noten[i], i == aantal - 1 ? 600 : 300);
}

static void muziek(void)
{
    print("Ik speel een liedje voor je, ");
    print(gebruikersnaam);
    print("... ");
    put_char(0x0e);                 /* muzieknoot-teken */
    put_char('\n');
    speel_liedje(0);
    print("Dat was Vader Jacob. Mooi he?\n");
    print("In 'grafisch' klik je in Muziek ook\n");
    print("op Ode aan de vreugde en Alissa's liedje.\n");
}

/* --- Herstart --- */

static void herstart(void)
{
    print("Tot zo, ");
    print(gebruikersnaam);
    print("! Ik herstart de computer...\n");
    opslag_bewaar();       /* eerst alles op schijf zetten */
    wacht_ms(600);
    /* Wacht tot de toetsenbordcontroller vrij is, dan resetpuls */
    while (inb(0x64) & 0x02) { }
    outb(0x64, 0xfe);
    for (;;)
        __asm__ volatile ("hlt");
}

/* --- Les 4: kalender, timer, tekening, dobbelsteen, munt --- */

static int schrikkeljaar(int jaar)
{
    return (jaar % 4 == 0 && jaar % 100 != 0) || jaar % 400 == 0;
}

static void kalender(void)
{
    static const int dagen_per_maand[] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };
    struct rtc t;
    rtc_lees(&t);
    if (t.month < 1 || t.month > 12) {
        print("De klok geeft geen geldige maand, dus geen kalender.\n");
        return;
    }
    int dagen = dagen_per_maand[t.month - 1];
    if (t.month == 2 && schrikkeljaar(t.year))
        dagen = 29;

    print("Kalender: ");
    print(maanden[t.month - 1]);
    put_char(' ');
    print_number(t.year);
    print("   [vandaag]\n");
    print("   ma   di   wo   do   vr   za   zo\n");

    /* weekdag(): 0=zondag; omzetten naar 0=maandag */
    int eerste = (weekdag(t.year, t.month, 1) + 6) % 7;
    int kolom = eerste;
    for (int i = 0; i < eerste; i++)
        print("     ");
    for (int dag = 1; dag <= dagen; dag++) {
        if (dag == t.day) {
            print(" [");
            if (dag < 10)
                put_char(' ');
            print_number(dag);
            put_char(']');
        } else {
            print("   ");
            if (dag < 10)
                put_char(' ');
            print_number(dag);
        }
        kolom++;
        if (kolom == 7) {
            kolom = 0;
            put_char('\n');
        }
    }
    if (kolom != 0)
        put_char('\n');
    print("Vandaag is ");
    print_number(t.day);
    put_char(' ');
    print(maanden[t.month - 1]);
    print(".\n");
}

static void timer(const char *arg)
{
    char buf[16];
    const char *p = arg;
    int seconden;
    if (!arg || !*arg) {
        print("Hoeveel seconden? ");
        lees_regel(buf, sizeof(buf));
        p = buf;
    }
    if (!lees_getal(&p, &seconden) || seconden < 1 || seconden > 3600) {
        print("Typ een getal van 1 tot 3600, bijv. timer 10\n");
        return;
    }
    print("Timer gestart: ");
    print_number(seconden);
    print(" seconden...\n");
    for (int rest = seconden; rest > 0; rest--) {
        print("Nog ");
        print_number(rest);
        print(rest == 1 ? " seconde\n" : " seconden\n");
        wacht_ms(1000);
    }
    print("Klaar, ");
    print(gebruikersnaam);
    print("! Piep piep!\n");
    speaker_noot(880, 250);
    speaker_noot(880, 250);
    speaker_noot(1320, 400);
}

static void tekening(const char *arg)
{
    if (arg && str_equal_ci(arg, "hart")) {
        print("Een hart voor jou, ");
        print(gebruikersnaam);
        print(":\n");
        print("  **   **  \n");
        print(" **** **** \n");
        print("***********\n");
        print(" ********* \n");
        print("  *******  \n");
        print("   *****   \n");
        print("    ***    \n");
        print("     *     \n");
        return;
    }
    print("Een kat voor jou, ");
    print(gebruikersnaam);
    print(":\n");
    print(" /\\_/\\  \n");
    print("( o.o ) \n");
    print(" > ^ <  \n");
    print("  / \\   \n");
    print("Tip: typ 'tekening hart' voor een hart.\n");
}

/* Simpele toevalsgenerator uit klok + PIT-teller */
static unsigned toeval_stand = 0;

static int toeval(int max)  /* 0 tot max-1 */
{
    struct rtc t;
    rtc_lees(&t);
    toeval_stand = toeval_stand * 1103515245u + 12345u
                 + (unsigned)(t.sec * 1000 + t.min * 60 + pit_teller());
    return (int)((toeval_stand >> 16) % (unsigned)max);
}

static void dobbelsteen(void)
{
    int worp = toeval(6) + 1;
    /* Ogen op de steen: posities in een 3x3-raster */
    static const char *ogen[7][3] = {
        {"", "", ""},
        {"     ", "  *  ", "     "},
        {"*    ", "     ", "    *"},
        {"*    ", "  *  ", "    *"},
        {"*   *", "     ", "*   *"},
        {"*   *", "  *  ", "*   *"},
        {"*   *", "*   *", "*   *"},
    };
    print("Je gooide een ");
    print_number(worp);
    print(", ");
    print(gebruikersnaam);
    print("!\n");
    print(" +-------+\n");
    for (int rij = 0; rij < 3; rij++) {
        print(" | ");
        print(ogen[worp][rij]);
        print(" |\n");
    }
    print(" +-------+\n");
}

static void munt(void)
{
    int kop = toeval(2);
    print("De munt draait... ");
    print(kop ? "KOP" : "MUNT");
    print(", ");
    print(gebruikersnaam);
    print("!\n");
    print("   *****\n");
    print(" *       *\n");
    print(kop ? " *  KOP  *\n" : " * MUNT  *\n");
    print(" *       *\n");
    print("   *****\n");
}

/* --- Les 5: klok, stopwatch, steen-papier-schaar, compliment --- */

/* Is er een toets ingedrukt? (zonder te wachten) */
static int toets_ingedrukt(void)
{
    u8 status = inb(0x64);
    if (status & 1) {
        u8 scancode = inb(0x60);
        if (!(status & 0x20) && !(scancode & 0x80))
            return 1;
    }
    return 0;
}

/* Wacht tot een toets wordt ingedrukt */
static void wacht_op_toets(void)
{
    while (!toets_ingedrukt()) { }
}

/* Cijfers 0-9 en dubbele punt, 3x5, elk bit is een blokje */
static const u8 font_cijfers[11][5] = {
    /* 0 */ {0x7,0x5,0x5,0x5,0x7},
    /* 1 */ {0x2,0x6,0x2,0x2,0x7},
    /* 2 */ {0x7,0x1,0x7,0x4,0x7},
    /* 3 */ {0x7,0x1,0x7,0x1,0x7},
    /* 4 */ {0x5,0x5,0x7,0x1,0x1},
    /* 5 */ {0x7,0x4,0x7,0x1,0x7},
    /* 6 */ {0x7,0x4,0x7,0x5,0x7},
    /* 7 */ {0x7,0x1,0x2,0x2,0x2},
    /* 8 */ {0x7,0x5,0x7,0x5,0x7},
    /* 9 */ {0x7,0x5,0x7,0x1,0x7},
    /* : */ {0x0,0x2,0x0,0x2,0x0},
};

/* Teken een tijd "UU:MM:SS" groot in het midden, vanaf regel y */
static void teken_grote_tijd(int y, int uur, int min, int sec)
{
    int tekens[8];
    tekens[0] = uur / 10; tekens[1] = uur % 10; tekens[2] = 10;
    tekens[3] = min / 10; tekens[4] = min % 10; tekens[5] = 10;
    tekens[6] = sec / 10; tekens[7] = sec % 10;
    const int teken_w = 3 * 2 + 2;              /* schaal x2 + spatie */
    const int start_x = (VGA_WIDTH - (teken_w * 8 - 2)) / 2;
    for (int i = 0; i < 8; i++) {
        for (int rij = 0; rij < 5; rij++) {
            for (int kol = 0; kol < 3; kol++) {
                int aan = font_cijfers[tekens[i]][rij] & (1 << (2 - kol));
                for (int dy = 0; dy < 2; dy++)
                    for (int dx = 0; dx < 2; dx++)
                        put_at(start_x + i * teken_w + kol * 2 + dx,
                               y + rij * 2 + dy,
                               aan ? 0xdb : ' ', attr_text);
            }
        }
    }
}

static void klok(void)
{
    clear_screen();
    print_centered(2, "Klok", attr_text);
    print_centered(20, "Druk op een toets om te stoppen", attr_soft);
    int vorige_sec = -1;
    for (;;) {
        struct rtc t;
        rtc_lees(&t);
        if (t.sec != vorige_sec) {
            vorige_sec = t.sec;
            teken_grote_tijd(6, t.hour, t.min, t.sec);
            /* Datum onder de klok */
            for (int x = 0; x < VGA_WIDTH; x++)
                put_at(x, 18, ' ', attr_text);
            if (t.month >= 1 && t.month <= 12) {
                char regel[48];
                int n = 0;
                const char *wd = weekdagen[weekdag(t.year, t.month, t.day)];
                while (*wd && n < 40) regel[n++] = *wd++;
                regel[n++] = ' ';
                if (t.day >= 10) regel[n++] = (char)('0' + t.day / 10);
                regel[n++] = (char)('0' + t.day % 10);
                regel[n++] = ' ';
                const char *md = maanden[t.month - 1];
                while (*md && n < 44) regel[n++] = *md++;
                regel[n] = '\0';
                print_centered(18, regel, attr_soft);
            }
        }
        if (toets_ingedrukt())
            break;
        wacht_ms(50);
    }
    clear_screen();
    print("Klok gestopt. Waarmee kan ik nog helpen, ");
    print(gebruikersnaam);
    print("?\n");
}

static void stopwatch(void)
{
    print("Stopwatch klaar, ");
    print(gebruikersnaam);
    print(".\nDruk op een toets om te starten...\n");
    wacht_op_toets();
    clear_screen();
    print_centered(2, "Stopwatch", attr_text);
    print_centered(20, "Druk op een toets om te stoppen", attr_soft);
    long ms = 0;
    for (;;) {
        int sec = (int)(ms / 1000);
        teken_grote_tijd(6, sec / 3600, (sec / 60) % 60, sec % 60);
        /* Tienden van seconden onder de tijd */
        for (int x = 0; x < VGA_WIDTH; x++)
            put_at(x, 18, ' ', attr_text);
        char regel[24] = "en 0 tienden";
        regel[3] = (char)('0' + (int)((ms / 100) % 10));
        print_centered(18, regel, attr_soft);
        if (toets_ingedrukt())
            break;
        wacht_ms(50);
        ms += 50;
    }
    int sec = (int)(ms / 1000);
    clear_screen();
    print("Gestopt op ");
    print_number(sec / 60);
    print(sec / 60 == 1 ? " minuut en " : " minuten en ");
    print_number(sec % 60);
    print(",");
    print_number((int)((ms / 100) % 10));
    print(" seconden. Goed gedaan, ");
    print(gebruikersnaam);
    print("!\n");
    speaker_noot(880, 200);
}

static void steen_papier_schaar(void)
{
    static const char *keuzes[] = {"steen", "papier", "schaar"};
    print("Steen, papier, schaar! Steen slaat schaar,\n");
    print("schaar knipt papier, papier bedekt steen.\n");
    for (;;) {
        char buf[16];
        print("Jouw keuze (steen/papier/schaar, stop): ");
        lees_regel(buf, sizeof(buf));
        if (str_equal_ci(buf, "stop")) {
            print("Tot de volgende keer, ");
            print(gebruikersnaam);
            print("!\n");
            return;
        }
        int jij = -1;
        for (int i = 0; i < 3; i++)
            if (str_equal_ci(buf, keuzes[i]))
                jij = i;
        if (jij < 0) {
            print("Typ steen, papier of schaar.\n");
            continue;
        }
        int ik = toeval(3);
        print("Jij: ");
        print(keuzes[jij]);
        print(" - Ik: ");
        print(keuzes[ik]);
        print("\n");
        if (jij == ik)
            print("Gelijkspel! Nog eens?\n");
        else if ((jij == 0 && ik == 2) || (jij == 1 && ik == 0) ||
                 (jij == 2 && ik == 1))
            print("Jij wint, ");
        else
            print("Ik win deze keer, ");
        if (jij != ik) {
            print(gebruikersnaam);
            print("! Nog eens?\n");
        }
    }
}

static int compliment_index = 0;
static const char *complimenten[] = {
    "Je bouwt je eigen besturingssysteem, dat kan bijna niemand zeggen!",
    "Je hebt een geweldige smaak in assistenten.",
    "Elke dag leer je mij iets nieuws, en dat doe je knap.",
    "Met jou als baas wordt Geert nog een groot systeem.",
    "Je geduld met een baby-besturingssysteem is bewonderenswaardig.",
    "Je bent de beste gebruiker die een assistent zich kan wensen.",
};

static void compliment(void)
{
    print(gebruikersnaam);
    print(", ");
    /* Eerste letter klein maken zodat de zin mooi loopt */
    const char *tekst = complimenten[compliment_index];
    compliment_index = (compliment_index + 1) % 6;
    put_char(klein(tekst[0]));
    print(tekst + 1);
    put_char('\n');
}

/* --- Les 6: bureaublad, agenda, boodschappen, slot --- */

#define MAX_AGENDA 8
static char agenda_lijst[MAX_AGENDA][48];
static int aantal_agenda = 0;

#define MAX_BOODSCHAPPEN 10
static char boodschappen_lijst[MAX_BOODSCHAPPEN][48];
static int boodschappen_gekocht[MAX_BOODSCHAPPEN];
static int aantal_boodschappen = 0;

static void agenda(const char *arg)
{
    if (arg && *arg) {
        if (aantal_agenda >= MAX_AGENDA) {
            print("Je agenda is vol (");
            print_number(MAX_AGENDA);
            print(" afspraken).\n");
            return;
        }
        kopieer_tekst(agenda_lijst[aantal_agenda], arg,
                      sizeof(agenda_lijst[aantal_agenda]));
        aantal_agenda++;
        print("In je agenda gezet, ");
        print(gebruikersnaam);
        print(": ");
        print(agenda_lijst[aantal_agenda - 1]);
        put_char('\n');
        return;
    }
    if (aantal_agenda == 0) {
        print("Je agenda is leeg, ");
        print(gebruikersnaam);
        print(".\nVoeg een afspraak toe met: agenda <tekst>\n");
        print("Bijvoorbeeld: agenda tandarts om 10 uur\n");
        return;
    }
    print("Je agenda:\n");
    for (int i = 0; i < aantal_agenda; i++) {
        print("  ");
        print_number(i + 1);
        print(". ");
        print(agenda_lijst[i]);
        put_char('\n');
    }
}

static void koop(const char *arg)
{
    char buf[48];
    if (!arg || !*arg) {
        print("Wat moet er op de boodschappenlijst? ");
        lees_regel(buf, sizeof(buf));
        arg = buf;
    }
    if (!*arg) {
        print("Niets ingevuld.\n");
        return;
    }
    if (aantal_boodschappen >= MAX_BOODSCHAPPEN) {
        print("Je boodschappenlijst is vol (");
        print_number(MAX_BOODSCHAPPEN);
        print(" dingen).\n");
        return;
    }
    kopieer_tekst(boodschappen_lijst[aantal_boodschappen], arg,
                  sizeof(boodschappen_lijst[aantal_boodschappen]));
    boodschappen_gekocht[aantal_boodschappen] = 0;
    aantal_boodschappen++;
    print("Op de lijst gezet: ");
    print(boodschappen_lijst[aantal_boodschappen - 1]);
    put_char('\n');
}

static void boodschappen(void)
{
    if (aantal_boodschappen == 0) {
        print("Je boodschappenlijst is leeg, ");
        print(gebruikersnaam);
        print(".\nZet er iets op met: koop <ding>\n");
        print("Bijvoorbeeld: koop melk\n");
        return;
    }
    print("Boodschappen:\n");
    for (int i = 0; i < aantal_boodschappen; i++) {
        print("  ");
        print_number(i + 1);
        print(boodschappen_gekocht[i] ? ". [x] " : ". [ ] ");
        print(boodschappen_lijst[i]);
        put_char('\n');
    }
    print("Afvinken kan met: gekocht <nummer>\n");
}

static void gekocht(const char *arg)
{
    const char *p = arg;
    int nummer;
    if (!arg || !lees_getal(&p, &nummer) ||
        nummer < 1 || nummer > aantal_boodschappen) {
        print("Wat heb je gekocht? Bijvoorbeeld: gekocht 1\n");
        if (aantal_boodschappen > 0)
            print("Typ 'boodschappen' om de nummers te zien.\n");
        return;
    }
    if (boodschappen_gekocht[nummer - 1]) {
        print("Dat was al afgevinkt: ");
        print(boodschappen_lijst[nummer - 1]);
        put_char('\n');
        return;
    }
    boodschappen_gekocht[nummer - 1] = 1;
    print("Afgevinkt: ");
    print(boodschappen_lijst[nummer - 1]);
    print(". Goed bezig, ");
    print(gebruikersnaam);
    print("!\n");
}

/* --- Les 19 van 20: dagoverzicht ---
 * Alles van vandaag in een oogopslag: datum, gewicht,
 * calorieen, taken, agenda, boodschappen en notitie.
 * Leest alleen de bestaande lijsten, verandert niets. */
static void dagoverzicht(void)
{
    print("Dagoverzicht voor ");
    print(gebruikersnaam);
    print(":\n");
    print("  ");
    print_datum();
    if (aantal_gewichten > 0) {
        int laatste = gewichten[aantal_gewichten - 1];
        print("  Gewicht: ");
        print_kg(laatste);
        print(" kg (");
        print(gewicht_datums[aantal_gewichten - 1]);
        print(")");
        if (laatste > GEWICHT_DOEL) {
            print(", nog ");
            print_kg(laatste - GEWICHT_DOEL);
            print(" kg tot 85,0 kg");
        } else {
            print(", doel bereikt!");
        }
        put_char('\n');
    } else {
        print("  Gewicht: nog geen meting (gewicht 91,1)\n");
    }
    int kcal = calorie_totaal_vandaag();
    print("  Calorieen: ");
    print_number(kcal);
    print(" van 1400 kcal");
    if (kcal < CALORIE_BUDGET) {
        print(", nog ");
        print_number(CALORIE_BUDGET - kcal);
        print(" over");
    } else if (kcal > CALORIE_BUDGET) {
        print(", ");
        print_number(kcal - CALORIE_BUDGET);
        print(" over je budget");
    } else {
        print(", precies op je budget");
    }
    put_char('\n');
    int glazen = water_vandaag();
    print("  Water: ");
    print_number(glazen);
    print(" van 8 glazen (");
    print_number(glazen * 250);
    print(" ml)");
    if (glazen < WATER_DOEL) {
        print(", nog ");
        print_number(WATER_DOEL - glazen);
        print(" te gaan");
    } else {
        print(", doel bereikt!");
    }
    put_char('\n');
    int slaap_min = slaap_vandaag();
    print("  Slaap: ");
    if (slaap_min >= 0) {
        print_slaapduur(slaap_min);
        print(slaap_min < SLAAP_DOEL ? " (doel 8 uur)"
                                     : " (doel bereikt!)");
    } else {
        print("nog niet genoteerd (slaap 23u30 7u00)");
    }
    put_char('\n');
    print("  Bloeddruk: ");
    if (aantal_bloeddruk > 0) {
        print_bloeddruk(aantal_bloeddruk - 1);
        print(" (");
        print(bd_datums[aantal_bloeddruk - 1]);
        print(")");
    } else {
        print("nog geen meting (bloeddruk 131 79 76)");
    }
    put_char('\n');
    print("  Routine: ");
    print_number(routine_klaar_aantal());
    print(" van ");
    print_number(ROUTINE_AANTAL);
    print(routine_klaar_aantal() == ROUTINE_AANTAL ?
          " klaar (hele routine gedaan!)\n" :
          " klaar (routine klaar <nummer>)\n");
    print("  Planten: ");
    if (aantal_plantendagen > 0) {
        int geleden = planten_dagen_geleden();
        print("laatst water op ");
        print(planten_datums[aantal_plantendagen - 1]);
        if (geleden == 0)
            print(" (vandaag)");
        else if (geleden == 1)
            print(" (gisteren)");
        else if (geleden > 1) {
            print(" (");
            print_number(geleden);
            print(" dagen geleden)");
        }
        if (geleden >= PLANTEN_RICHTLIJN)
            print(", controleer of ze water nodig hebben");
    } else {
        print("nog niet genoteerd (plant water)");
    }
    put_char('\n');
    print("  Sport: ");
    if (aantal_sport > 0) {
        print_number(sport_vandaag());
        print(" min vandaag, ");
        int week = sport_week_totaal();
        print_number(week);
        print(" van ");
        print_number(SPORT_WEEKDOEL);
        print(" min deze week");
        if (week >= SPORT_WEEKDOEL)
            print(" (weekdoel bereikt!)");
    } else {
        print("nog niet genoteerd (sport 20 roeien)");
    }
    put_char('\n');
    print("  Stappen: ");
    if (aantal_stappendagen > 0) {
        int st = stappen_vandaag();
        print_number(st);
        print(" van ");
        print_number(STAPPEN_DOEL);
        print(" vandaag");
        if (st >= STAPPEN_DOEL)
            print(" (doel bereikt!)");
        else {
            print(" (nog ");
            print_number(STAPPEN_DOEL - st);
            print(" te gaan)");
        }
    } else {
        print("nog niet genoteerd (stappen 6500)");
    }
    put_char('\n');
    print("  Aquarium: ");
    if (aantal_aquarium > 0) {
        print_graden(aquarium_tienden[aantal_aquarium - 1]);
        print(" graden (");
        print(aquarium_datums[aantal_aquarium - 1]);
        print("), richtlijn rond 23,0");
    } else {
        print("nog geen meting (aquarium 23,1)");
    }
    put_char('\n');
    print("  Herinneringen: ");
    if (aantal_herinneringen > 0) {
        int te_doen = herinnering_te_doen_aantal();
        if (te_doen > 0) {
            print_number(te_doen);
            print(te_doen == 1 ?
                  " voor vandaag of te laat, eerst: " :
                  " voor vandaag of te laat, eerst: ");
        } else {
            print("eerst ");
            herinnering_print_status(
                herinnering_dagen_tot(0));
            print(": ");
        }
        print(herinnering_teksten[0]);
        print(" (");
        print(herinnering_datums[0]);
        print(")");
    } else {
        print("geen (herinnering morgen <tekst>)");
    }
    put_char('\n');
    int open_taken = 0, eerste_taak = -1;
    for (int i = 0; i < aantal_taken; i++)
        if (!taken_klaar[i]) {
            open_taken++;
            if (eerste_taak < 0) eerste_taak = i;
        }
    print("  Taken: ");
    print_number(open_taken);
    print(open_taken == 1 ? " open" : " open");
    if (eerste_taak >= 0) {
        print(", eerst: ");
        print(taken_lijst[eerste_taak]);
    }
    put_char('\n');
    print("  Agenda: ");
    print_number(aantal_agenda);
    print(aantal_agenda == 1 ? " afspraak" : " afspraken");
    if (aantal_agenda > 0) {
        print(", eerst: ");
        print(agenda_lijst[0]);
    }
    put_char('\n');
    int open_boodschappen = 0, eerste_boodschap = -1;
    for (int i = 0; i < aantal_boodschappen; i++)
        if (!boodschappen_gekocht[i]) {
            open_boodschappen++;
            if (eerste_boodschap < 0) eerste_boodschap = i;
        }
    print("  Boodschappen: ");
    print_number(open_boodschappen);
    print(" te kopen");
    if (eerste_boodschap >= 0) {
        print(", eerst: ");
        print(boodschappen_lijst[eerste_boodschap]);
    }
    put_char('\n');
    if (heeft_notitie) {
        print("  Notitie: ");
        print(notitie_tekst);
        put_char('\n');
    }
    print("Dat was het voor vandaag. Ge kunt dat, ");
    print(gebruikersnaam);
    print("!\n");
}

/* --- Les 20 van 20: weekoverzicht ---
 * De laatste 7 dagen naast elkaar: calorieen per dag
 * met balkje, gewicht als er die dag een meting was,
 * plus gemiddelde en gewichtsverschil over de week.
 * Leest alleen de bestaande lijsten. */
static int dagen_in_maand(int jaar, int maand)
{
    static const int dagen[] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };
    if (maand == 2 &&
        ((jaar % 4 == 0 && jaar % 100 != 0) || jaar % 400 == 0))
        return 29;
    return dagen[maand - 1];
}

static void weekoverzicht(void)
{
    struct rtc t;
    rtc_lees(&t);
    int jaar[7], maand[7], dag[7];
    int j = t.year, m = t.month, d = t.day;
    for (int i = 6; i >= 0; i--) {
        jaar[i] = j;
        maand[i] = m;
        dag[i] = d;
        d--;
        if (d < 1) {
            m--;
            if (m < 1) {
                m = 12;
                j--;
            }
            d = dagen_in_maand(j, m);
        }
    }
    print("Weekoverzicht voor ");
    print(gebruikersnaam);
    print(" (laatste 7 dagen):\n");
    int totaal_kcal = 0, dagen_genoteerd = 0, onder_budget = 0;
    int eerste_gewicht = -1, laatste_gewicht = -1;
    int totaal_slaap = 0, slaap_dagen = 0;
    int bd_tb = 0, bd_to = 0, bd_tp = 0, bd_n = 0, bd_np = 0;
    int aqua_totaal = 0, aqua_n = 0;
    int stappen_totaal = 0, stappen_dagen = 0;
    int stappen_doeldagen = 0;
    for (int i = 0; i < 7; i++) {
        char datum[12];
        datum[0] = (char)('0' + dag[i] / 10);
        datum[1] = (char)('0' + dag[i] % 10);
        datum[2] = '-';
        datum[3] = (char)('0' + maand[i] / 10);
        datum[4] = (char)('0' + maand[i] % 10);
        datum[5] = '-';
        datum[6] = (char)('0' + (jaar[i] / 1000) % 10);
        datum[7] = (char)('0' + (jaar[i] / 100) % 10);
        datum[8] = (char)('0' + (jaar[i] / 10) % 10);
        datum[9] = (char)('0' + jaar[i] % 10);
        datum[10] = '\0';
        int kcal = 0, genoteerd = 0;
        for (int k = 0; k < aantal_calorieen; k++)
            if (str_equal_ci(calorie_datums[k], datum)) {
                kcal += calorie_kcal[k];
                genoteerd = 1;
            }
        int gewicht_vandaag = -1;
        for (int k = 0; k < aantal_gewichten; k++)
            if (str_equal_ci(gewicht_datums[k], datum))
                gewicht_vandaag = gewichten[k];
        print("  ");
        print_number2(dag[i]);
        put_char('-');
        print_number2(maand[i]);
        print(i == 6 ? " (vandaag) " : "           ");
        if (genoteerd) {
            print_number(kcal);
            print(" kcal ");
            int balk = kcal / 70;
            if (balk > 20) balk = 20;
            for (int b = 0; b < balk; b++)
                put_char('#');
            totaal_kcal += kcal;
            dagen_genoteerd++;
            if (kcal <= CALORIE_BUDGET)
                onder_budget++;
        } else {
            print("geen calorieen genoteerd");
        }
        if (gewicht_vandaag >= 0) {
            print("  ");
            print_kg(gewicht_vandaag);
            print(" kg");
            if (eerste_gewicht < 0)
                eerste_gewicht = gewicht_vandaag;
            laatste_gewicht = gewicht_vandaag;
        }
        for (int k = 0; k < aantal_bloeddruk; k++)
            if (str_equal_ci(bd_datums[k], datum)) {
                bd_tb += bd_boven[k];
                bd_to += bd_onder[k];
                bd_n++;
                if (bd_pols[k]) {
                    bd_tp += bd_pols[k];
                    bd_np++;
                }
            }
        for (int k = 0; k < aantal_slaapdagen; k++)
            if (str_equal_ci(slaap_datums[k], datum)) {
                print("  slaap ");
                print_number(slaap_minuten[k] / 60);
                put_char('u');
                print_number2(slaap_minuten[k] % 60);
                totaal_slaap += slaap_minuten[k];
                slaap_dagen++;
            }
        int sport_dag = sport_op_datum(datum);
        if (sport_dag > 0) {
            print("  sport ");
            print_number(sport_dag);
            print(" min");
        }
        int stappen_dag = stappen_op_datum(datum);
        if (stappen_dag > 0) {
            print("  stappen ");
            print_number(stappen_dag);
            stappen_totaal += stappen_dag;
            stappen_dagen++;
            if (stappen_dag >= STAPPEN_DOEL)
                stappen_doeldagen++;
        }
        int aqua_dag = -1;
        for (int k = 0; k < aantal_aquarium; k++)
            if (str_equal_ci(aquarium_datums[k], datum)) {
                aqua_dag = aquarium_tienden[k];
                aqua_totaal += aquarium_tienden[k];
                aqua_n++;
            }
        if (aqua_dag >= 0) {
            print("  aqua ");
            print_graden(aqua_dag);
        }
        put_char('\n');
    }
    if (dagen_genoteerd > 0) {
        print("Gemiddeld ");
        print_number(totaal_kcal / dagen_genoteerd);
        print(" kcal per genoteerde dag, ");
        print_number(onder_budget);
        print(" van ");
        print_number(dagen_genoteerd);
        print(" dagen binnen budget.\n");
    } else {
        print("Nog geen calorieen deze week. Noteer met:\n");
        print("calorie 350 ontbijt\n");
    }
    if (eerste_gewicht >= 0 && laatste_gewicht != eerste_gewicht) {
        int verschil = laatste_gewicht - eerste_gewicht;
        print("Gewicht deze week: ");
        print_kg(eerste_gewicht);
        print(" naar ");
        print_kg(laatste_gewicht);
        print(" kg (");
        print_kg(verschil < 0 ? -verschil : verschil);
        print(verschil < 0 ? " kg eraf). Knap, " : " kg erbij). ");
        print(gebruikersnaam);
        print("!\n");
    } else if (laatste_gewicht >= 0) {
        print("Laatste gewicht deze week: ");
        print_kg(laatste_gewicht);
        print(" kg, nog ");
        if (laatste_gewicht > GEWICHT_DOEL) {
            print_kg(laatste_gewicht - GEWICHT_DOEL);
            print(" kg tot 85,0 kg.\n");
        } else {
            print("0,0 kg: doel bereikt!\n");
        }
    }
    if (slaap_dagen > 0) {
        print("Gemiddeld ");
        print_slaapduur(totaal_slaap / slaap_dagen);
        print(" slaap per genoteerde nacht (doel 8 uur).\n");
    }
    if (bd_n > 0) {
        print("Gemiddelde bloeddruk deze week: ");
        print_number(bd_tb / bd_n);
        put_char('/');
        print_number(bd_to / bd_n);
        if (bd_np) {
            print(", pols ");
            print_number(bd_tp / bd_np);
        }
        print(" (");
        print_number(bd_n);
        print(bd_n == 1 ? " meting).\n" : " metingen).\n");
    }
    int sport_week = sport_week_totaal();
    if (sport_week > 0) {
        print("Sport deze week: ");
        print_number(sport_week);
        print(" van ");
        print_number(SPORT_WEEKDOEL);
        print(" min");
        if (sport_week >= SPORT_WEEKDOEL)
            print(" (weekdoel bereikt!). Knap, ");
        else {
            print(" (nog ");
            print_number(SPORT_WEEKDOEL - sport_week);
            print(" min te gaan). Ge kunt dat, ");
        }
        print(gebruikersnaam);
        print("!\n");
    }
    if (aqua_n > 0) {
        print("Gemiddeld aquarium deze week: ");
        print_graden(aqua_totaal / aqua_n);
        print(" graden (");
        print_number(aqua_n);
        print(aqua_n == 1 ? " meting, richtlijn rond 23,0).\n"
                          : " metingen, richtlijn rond 23,0).\n");
    }
    if (stappen_dagen > 0) {
        print("Stappen deze week: gemiddeld ");
        print_number(stappen_totaal / stappen_dagen);
        print(" per genoteerde dag (doel ");
        print_number(STAPPEN_DOEL);
        print("), ");
        print_number(stappen_doeldagen);
        print(stappen_doeldagen == 1 ? " dag" : " dagen");
        print(" op doel.\n");
    }
    int herinneringen_week = herinnering_week_aantal();
    if (herinneringen_week > 0) {
        print("Herinneringen tot en met komende week: ");
        print_number(herinneringen_week);
        print(", eerst: ");
        print(herinnering_teksten[0]);
        print(" (");
        print(herinnering_datums[0]);
        print(", ");
        herinnering_print_status(herinnering_dagen_tot(0));
        print(").\n");
    }
    print("Typ 'vandaag' voor het dagoverzicht.\n");
}

/* --- Slot: simpele vergrendeling tijdens de sessie ---
 * Let op: dit is speelgoed-beveiliging, geen echte beveiliging.
 * De code staat alleen in het geheugen, wordt bewust niet
 * op schijf bewaard en is weg na herstart. */
static char slot_code[32];
static int heeft_slot = 0;

static int str_equal(const char *a, const char *b)
{
    int i = 0;
    while (a[i] && b[i]) {
        if (a[i] != b[i])
            return 0;
        i++;
    }
    return a[i] == b[i];
}

/* Lees een regel, maar toon sterretjes in plaats van de tekens */
static void lees_regel_verborgen(char *buf, int max)
{
    int lengte = 0;
    for (;;) {
        char c = keyboard_read();
        if (c == '\n') {
            put_char('\n');
            break;
        } else if (c == '\b') {
            if (lengte > 0) {
                lengte--;
                put_char('\b');
            }
        } else if (c >= ' ' && c < 127 && lengte < max - 1) {
            buf[lengte++] = c;
            put_char('*');
        }
    }
    buf[lengte] = '\0';
}

static void vergrendel(void)
{
    for (;;) {
        char poging[32];
        clear_screen();
        print_centered(8, "Vergrendeld", attr_text);
        print_centered(10, "Voer je code in om te ontgrendelen",
                       attr_soft);
        cursor_x = 34;
        cursor_y = 12;
        print("Code: ");
        lees_regel_verborgen(poging, sizeof(poging));
        if (str_equal(poging, slot_code))
            break;
        print_centered(14, "Foute code, probeer opnieuw.", attr_soft);
        speaker_noot(220, 200);
        wacht_ms(800);
    }
    clear_screen();
    print("Welkom terug, ");
    print(gebruikersnaam);
    print("! Ontgrendeld.\n");
}

static void slot(const char *arg)
{
    char buf[32];
    if (arg && *arg && str_equal_ci(arg, "wis")) {
        if (!heeft_slot) {
            print("Er staat nog geen slot op.\n");
            return;
        }
        heeft_slot = 0;
        slot_code[0] = '\0';
        print("Slot verwijderd.\n");
        return;
    }
    if (arg && *arg) {
        kopieer_tekst(slot_code, arg, sizeof(slot_code));
        heeft_slot = 1;
        print("Slot ingesteld. Ik vergrendel nu, ");
        print(gebruikersnaam);
        print("...\n");
        wacht_ms(600);
        vergrendel();
        return;
    }
    if (heeft_slot) {
        vergrendel();
        return;
    }
    print("Kies een code voor het slot: ");
    lees_regel_verborgen(buf, sizeof(buf));
    if (!*buf) {
        print("Geen code ingevuld, geen slot gezet.\n");
        return;
    }
    kopieer_tekst(slot_code, buf, sizeof(slot_code));
    heeft_slot = 1;
    print("Slot ingesteld. Ik vergrendel nu...\n");
    wacht_ms(600);
    vergrendel();
}

/* --- Bureaublad: kaarten in tekstmodus --- */

static void print_at(int x, int y, const char *s, u8 attr)
{
    for (int i = 0; s[i]; i++)
        put_at(x + i, y, s[i], attr);
}

/* Print hoogstens max tekens, zodat tekst in de kaart blijft */
static void print_at_max(int x, int y, const char *s, int max, u8 attr)
{
    for (int i = 0; s[i] && i < max; i++)
        put_at(x + i, y, s[i], attr);
}

static int voeg_toe(char *buf, int n, const char *s)
{
    while (*s)
        buf[n++] = *s++;
    buf[n] = '\0';
    return n;
}

static int voeg_getal_toe(char *buf, int n, int waarde)
{
    char tmp[12];
    int i = 0;
    if (waarde == 0) {
        buf[n++] = '0';
        buf[n] = '\0';
        return n;
    }
    if (waarde < 0) {
        buf[n++] = '-';
        waarde = -waarde;
    }
    while (waarde > 0) {
        tmp[i++] = (char)('0' + waarde % 10);
        waarde /= 10;
    }
    while (i > 0)
        buf[n++] = tmp[--i];
    buf[n] = '\0';
    return n;
}

static int voeg_twee_toe(char *buf, int n, int waarde)
{
    buf[n++] = (char)('0' + (waarde / 10) % 10);
    buf[n++] = (char)('0' + waarde % 10);
    buf[n] = '\0';
    return n;
}

/* --- iMac-look in tekstmodus: menubalk, vensters, dock ---
 * Eerlijk: dit is VGA-tekst (80x25), dus het lijkt op macOS,
 * maar het is geen echte grafische macOS. */
#define MAC_BALK    0x70  /* zwart op lichtgrijs (menubalk/dock/venster) */
#define MAC_TEKST   0x70  /* zwarte tekst in een venster */
#define MAC_ZACHT   0x78  /* donkergrijze tekst in een venster */
#define MAC_ACCENT  0x71  /* blauw accent in een venster */
#define MAC_RAND    0x78  /* vensterrand */
#define MAC_VANDAAG 0x1f  /* wit op blauw: vandaag in de kalender */

static void vul_rij(int y, u8 attr)
{
    for (int x = 0; x < VGA_WIDTH; x++)
        put_at(x, y, ' ', attr);
}

/* Menubalk bovenaan, zoals macOS: links menu's, rechts datum en klok */
static void teken_menubalk(void)
{
    static const char *dagen_kort[] = {
        "zo", "ma", "di", "wo", "do", "vr", "za"
    };
    static const char *maanden_kort[] = {
        "jan", "feb", "mrt", "apr", "mei", "jun",
        "jul", "aug", "sep", "okt", "nov", "dec"
    };
    struct rtc t;
    rtc_lees(&t);
    vul_rij(0, MAC_BALK);
    put_at(2, 0, (char)0x09, MAC_BALK);          /* rond logo-bolletje */
    print_at(4, 0, "Geert", MAC_BALK);
    print_at(11, 0, "Archief  Bewerk  Weergave  Help", MAC_BALK);
    if (t.month >= 1 && t.month <= 12) {
        char regel[32];
        int n = voeg_toe(regel, 0, dagen_kort[weekdag(t.year, t.month, t.day)]);
        n = voeg_toe(regel, n, " ");
        n = voeg_getal_toe(regel, n, t.day);
        n = voeg_toe(regel, n, " ");
        n = voeg_toe(regel, n, maanden_kort[t.month - 1]);
        n = voeg_toe(regel, n, "  ");
        n = voeg_twee_toe(regel, n, t.hour);
        n = voeg_toe(regel, n, ":");
        n = voeg_twee_toe(regel, n, t.min);
        print_at(VGA_WIDTH - str_len(regel) - 2, 0, regel, MAC_BALK);
    }
}

/* Dock onderaan in het midden, zoals macOS */
static void teken_dock(void)
{
    static const char *apps[] = {
        "Kalender", "Browser", "Notities", "Taken",
        "Muziek", "Spel", "Coldmania", "Help"
    };
    static const u8 kleuren[] = {
        0x74, 0x73, 0x76, 0x72, 0x75, 0x71, 0x73, 0x78
    };
    const int dock_x = 2, dock_w = 76, dock_y = 21;
    for (int rij = 0; rij < 3; rij++)
        for (int kol = 0; kol < dock_w; kol++)
            put_at(dock_x + kol, dock_y + rij, ' ', MAC_BALK);
    /* Ronde-hoek-gevoel: hoeken weghalen */
    put_at(dock_x, dock_y, ' ', attr_bg);
    put_at(dock_x + dock_w - 1, dock_y, ' ', attr_bg);
    put_at(dock_x, dock_y + 2, ' ', attr_bg);
    put_at(dock_x + dock_w - 1, dock_y + 2, ' ', attr_bg);
    for (int i = 0; i < 8; i++) {
        int slot_x = 4 + i * 9;
        /* App-icoon: gekleurd blokje */
        put_at(slot_x + 3, dock_y, (char)0xdb, kleuren[i]);
        put_at(slot_x + 4, dock_y, (char)0xdb, kleuren[i]);
        put_at(slot_x + 3, dock_y + 1, (char)0xdb, kleuren[i]);
        put_at(slot_x + 4, dock_y + 1, (char)0xdb, kleuren[i]);
        /* Naam eronder, gecentreerd in het vakje */
        print_at(slot_x + (9 - str_len(apps[i])) / 2, dock_y + 2,
                 apps[i], MAC_BALK);
    }
}

/* Venster zoals macOS: titel balk met stoplichtknoppen
 * (rood, geel, groen), titel in het midden, ronde hoeken. */
static void teken_kaart(int x, int y, int breedte, int hoogte,
                        const char *titel)
{
    for (int rij = 0; rij < hoogte; rij++)
        for (int kol = 0; kol < breedte; kol++)
            put_at(x + kol, y + rij, ' ', MAC_TEKST);
    /* Rand */
    for (int kol = 1; kol < breedte - 1; kol++) {
        put_at(x + kol, y, (char)0xc4, MAC_RAND);
        put_at(x + kol, y + hoogte - 1, (char)0xc4, MAC_RAND);
    }
    for (int rij = 1; rij < hoogte - 1; rij++) {
        put_at(x, y + rij, (char)0xb3, MAC_RAND);
        put_at(x + breedte - 1, y + rij, (char)0xb3, MAC_RAND);
    }
    /* Ronde hoeken: hoekpunten leeg laten */
    put_at(x, y, ' ', attr_bg);
    put_at(x + breedte - 1, y, ' ', attr_bg);
    put_at(x, y + hoogte - 1, ' ', attr_bg);
    put_at(x + breedte - 1, y + hoogte - 1, ' ', attr_bg);
    /* Stoplichtknoppen linksboven in de titelbalk */
    put_at(x + 2, y + 1, (char)0x09, 0x74);   /* rood */
    put_at(x + 4, y + 1, (char)0x09, 0x76);   /* geel */
    put_at(x + 6, y + 1, (char)0x09, 0x72);   /* groen */
    print_at(x + (breedte - str_len(titel)) / 2, y + 1, titel, MAC_TEKST);
}

static void bureaublad(void)
{
    static const int dagen_per_maand[] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };
    struct rtc t;
    rtc_lees(&t);
    clear_screen();

    /* Rustig donker bureaublad met een paar stipjes */
    for (int y = 1; y < 21; y++)
        for (int x = 0; x < VGA_WIDTH; x++)
            if ((x * 7 + y * 13) % 47 == 0)
                put_at(x, y, '.', 0x08);
    teken_menubalk();

    /* Begroeting onder de menubalk */
    char regel[64];
    int n = voeg_toe(regel, 0, "Hallo ");
    n = voeg_toe(regel, n, gebruikersnaam);
    print_centered(1, regel, attr_text);

    /* Linkerkolom: klok, taken, notitie */
    teken_kaart(2, 2, 36, 5, "Klok");
    n = voeg_twee_toe(regel, 0, t.hour);
    n = voeg_toe(regel, n, ":");
    n = voeg_twee_toe(regel, n, t.min);
    n = voeg_toe(regel, n, ":");
    n = voeg_twee_toe(regel, n, t.sec);
    print_at(2 + (36 - str_len(regel)) / 2, 4, regel, MAC_ACCENT);
    n = voeg_twee_toe(regel, 0, t.day);
    n = voeg_toe(regel, n, "/");
    n = voeg_twee_toe(regel, n, t.month);
    n = voeg_toe(regel, n, "/");
    n = voeg_getal_toe(regel, n, t.year);
    print_at(2 + (36 - str_len(regel)) / 2, 5, regel, MAC_ZACHT);

    int open_taken = 0, klaar_taken = 0;
    const char *eerste_taak = 0;
    for (int i = 0; i < aantal_taken; i++) {
        if (taken_klaar[i])
            klaar_taken++;
        else {
            open_taken++;
            if (!eerste_taak)
                eerste_taak = taken_lijst[i];
        }
    }
    teken_kaart(2, 8, 36, 5, "Taken");
    n = voeg_getal_toe(regel, 0, open_taken);
    n = voeg_toe(regel, n, open_taken == 1 ? " taak open, " : " taken open, ");
    n = voeg_getal_toe(regel, n, klaar_taken);
    n = voeg_toe(regel, n, " klaar");
    print_at(4, 10, regel, MAC_ZACHT);
    print_at_max(4, 11, eerste_taak ? eerste_taak : "Alles klaar. Goed bezig!",
                 32, MAC_TEKST);

    teken_kaart(2, 14, 36, 6, "Notities");
    if (heeft_notitie) {
        print_at_max(4, 16, notitie_tekst, 32, MAC_TEKST);
        if (str_len(notitie_tekst) > 32)
            print_at_max(4, 17, notitie_tekst + 32, 32, MAC_TEKST);
    } else {
        print_at(4, 16, "Nog geen notitie.", MAC_ZACHT);
        print_at(4, 17, "Typ: notitie <tekst>", MAC_ZACHT);
    }

    /* Rechterkolom: kalender, agenda en boodschappen */
    teken_kaart(42, 2, 36, 11, "Kalender");
    if (t.month >= 1 && t.month <= 12) {
        int dagen = dagen_per_maand[t.month - 1];
        if (t.month == 2 && schrikkeljaar(t.year))
            dagen = 29;
        n = voeg_toe(regel, 0, maanden[t.month - 1]);
        n = voeg_toe(regel, n, " ");
        n = voeg_getal_toe(regel, n, t.year);
        print_at(44, 4, regel, MAC_ACCENT);
        print_at(44, 5, "ma di wo do vr za zo", MAC_ZACHT);
        int kolom = (weekdag(t.year, t.month, 1) + 6) % 7;
        int rij = 6;
        for (int dag = 1; dag <= dagen; dag++) {
            int x = 44 + kolom * 3;
            if (dag == t.day) {
                put_at(x, rij, ' ', MAC_VANDAAG);
                put_at(x + 1, rij, (char)('0' + dag / 10), MAC_VANDAAG);
                put_at(x + 2, rij, (char)('0' + dag % 10), MAC_VANDAAG);
            } else {
                if (dag >= 10)
                    put_at(x + 1, rij, (char)('0' + dag / 10), MAC_TEKST);
                put_at(x + 2, rij, (char)('0' + dag % 10), MAC_TEKST);
            }
            kolom++;
            if (kolom == 7) {
                kolom = 0;
                rij++;
            }
        }
    }

    int open_boodschappen = 0;
    for (int i = 0; i < aantal_boodschappen; i++)
        if (!boodschappen_gekocht[i])
            open_boodschappen++;
    teken_kaart(42, 14, 36, 6, "Agenda");
    n = voeg_getal_toe(regel, 0, aantal_agenda);
    n = voeg_toe(regel, n, aantal_agenda == 1 ? " afspraak, "
                                               : " afspraken, ");
    n = voeg_getal_toe(regel, n, open_boodschappen);
    n = voeg_toe(regel, n, " boodschappen open");
    print_at_max(44, 16, regel, 32, MAC_ZACHT);
    if (aantal_agenda > 0)
        print_at_max(44, 17, agenda_lijst[0], 32, MAC_TEKST);
    else
        print_at(44, 17, "Agenda is leeg.", MAC_ZACHT);

    teken_dock();
    print_centered(24, "Druk op een toets om terug te gaan", attr_soft);
    wacht_op_toets();
    clear_screen();
    teken_menubalk();
    cursor_x = 0;
    cursor_y = 2;
    print("Terug bij Alissa, ");
    print(gebruikersnaam);
    print(". Waarmee kan ik helpen?\n");
}

/* --- Coldmania-app: Geerts site als app in het OS ---
 * Eerlijk: de echte site openen kan nog niet, want Geert
 * heeft nog geen TCP of browser. Dit is een
 * voorbeeldvenster met nep-berichten, geen echte data. */
static void coldmania_app(void)
{
    clear_screen();
    for (int y = 1; y < 21; y++)
        for (int x = 0; x < VGA_WIDTH; x++)
            if ((x * 7 + y * 13) % 47 == 0)
                put_at(x, y, '.', 0x08);
    teken_menubalk();

    teken_kaart(4, 2, 72, 18, "Coldmania");
    print_at(4 + (72 - 17) / 2, 4, "C O L D M A N I A", MAC_ACCENT);
    print_at(4 + (72 - 12) / 2, 5, "coldmania.be", MAC_ZACHT);
    print_at(8, 7, "Jouw eigen site, als app in Geert.", MAC_TEKST);
    print_at(8, 8, "Leden, tijdlijn en berichten, zoals op de site.",
             MAC_ZACHT);
    print_at(8, 10, "Voorbeeld-tijdlijn (nep, geen echte berichten):",
             MAC_ACCENT);
    print_at_max(8, 11,
                 "Sir Memesalot: Meme van de dag! Mijn humor is zo donker...",
                 64, MAC_TEKST);
    print_at_max(8, 12,
                 "Grafhumor: Ik lachte. Bijna zo grappig als mijn levenskeuzes.",
                 64, MAC_TEKST);
    print_at_max(8, 13, "Geert: Welkom op Coldmania!", 64, MAC_TEKST);
    print_at(8, 15, "De echte site openen kan versleuteld:", MAC_ZACHT);
    print_at(8, 16, "typ 'veilig coldmania.be' (TLS, les 15).", MAC_ZACHT);
    print_at(8, 17, "Certificaat controleert Alissa nu echt.", MAC_ZACHT);

    teken_dock();
    print_centered(24, "Druk op een toets om terug te gaan", attr_soft);
    wacht_op_toets();
    clear_screen();
    teken_menubalk();
    cursor_x = 0;
    cursor_y = 2;
    print("Terug bij Alissa, ");
    print(gebruikersnaam);
    print(". Waarmee kan ik helpen?\n");
}

static void site_info(void)
{
    print("Jouw site is coldmania.be\n");
    print("Typ 'coldmania' voor de Coldmania-app in Geert.\n");
    print("Open hem versleuteld met: veilig coldmania.be\n");
    print("Dan doet Geert de TLS-handshake echt over TCP\n");
    print("en controleert Alissa het certificaat (les 15).\n");
    print("Eerlijk: alleen tot haar ingebouwde oefen-\n");
    print("root; aanmelden lukt nog niet. Http lukt ook:\n");
    print("browser example.com\n");
}

/* --- Internet, les 1: netwerkkaart herkennen via PCI ---
 * De eerste echte laag: de kaart vinden, aanzetten en het
 * MAC-adres uitlezen. Les 2 (pakketten + DHCP), les 3
 * (ARP + DNS) en les 4 (TCP + browser) staan hieronder. */
typedef unsigned int u32;

static inline u32 inl(u16 port)
{
    u32 value;
    __asm__ volatile ("inl %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static inline void outl(u16 port, u32 value)
{
    __asm__ volatile ("outl %0, %1" : : "a"(value), "Nd"(port));
}

static inline u16 inw(u16 port)
{
    u16 value;
    __asm__ volatile ("inw %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static inline void outw(u16 port, u16 value)
{
    __asm__ volatile ("outw %0, %1" : : "a"(value), "Nd"(port));
}

static u32 pci_read32(int bus, int slot, int func, int offset)
{
    u32 adres = 0x80000000u | ((u32)bus << 16) | ((u32)slot << 11) |
                ((u32)func << 8) | (u32)(offset & 0xfc);
    outl(0xcf8, adres);
    return inl(0xcfc);
}

static void pci_write32(int bus, int slot, int func, int offset, u32 waarde)
{
    u32 adres = 0x80000000u | ((u32)bus << 16) | ((u32)slot << 11) |
                ((u32)func << 8) | (u32)(offset & 0xfc);
    outl(0xcf8, adres);
    outl(0xcfc, waarde);
}

static void print_hex2(u8 waarde)
{
    static const char hex[] = "0123456789abcdef";
    put_char(hex[waarde >> 4]);
    put_char(hex[waarde & 0x0f]);
}

static void print_hex32(u32 waarde)
{
    print("0x");
    for (int i = 28; i >= 0; i -= 4)
        put_char("0123456789abcdef"[(waarde >> i) & 0x0f]);
}

struct netwerkkaart {
    int gevonden;
    int is_rtl;
    const char *naam;
    int bus, slot;
    u32 bar0;
    u8 irq;
    u8 mac[6];
    int mac_ok;
};


/* --- Grafisch scherm, eerste stap: Coldmania-logo ---
 * Coldcore zet de videokaart in grafische modus via de
 * Bochs/QEMU framebuffer (VBE-dispi-poorten 0x1ce/0x1cf):
 * 640x480, 32-bit kleur, rechtstreeks pixels tekenen.
 * Lukt dat niet (andere videokaart), dan tekent Alissa
 * het logo eerlijk in tekstmodus met blokjes.
 * Eerlijk: dit scherm zelf gebruikt nog geen muis;
 * in het grafische bureaublad ('grafisch' of 'muis')
 * werkt de PS/2-muis wel. Dit was de eerste stap:
 * echte pixels op het scherm. */
static void vbe_schrijf(u16 index, u16 waarde)
{
    outw(0x1ce, index);
    outw(0x1cf, waarde);
}

static u16 vbe_lees(u16 index)
{
    outw(0x1ce, index);
    return inw(0x1cf);
}

/* Framebuffer-adres van de VGA-kaart via PCI (BAR0) */
static u32 vga_framebuffer(void)
{
    for (int bus = 0; bus < 256; bus++) {
        for (int slot = 0; slot < 32; slot++) {
            u32 id = pci_read32(bus, slot, 0, 0x00);
            if (id == 0xffffffffu)
                continue;
            u32 klasse = pci_read32(bus, slot, 0, 0x08) >> 16;
            if (klasse == 0x0300) {          /* VGA-beeldscherm */
                u32 bar0 = pci_read32(bus, slot, 0, 0x10);
                if (bar0 && !(bar0 & 1))
                    return bar0 & ~0x0fu;
            }
        }
    }
    return 0;
}

#define GFX_BREED 640
#define GFX_HOOG  480
static volatile u32 *gfx_fb;

static void gfx_pixel(int x, int y, u32 kleur)
{
    if (x < 0 || x >= GFX_BREED || y < 0 || y >= GFX_HOOG)
        return;
    gfx_fb[y * GFX_BREED + x] = kleur;
}

static void gfx_vlak(int x, int y, int breedte, int hoogte, u32 kleur)
{
    for (int rij = 0; rij < hoogte; rij++)
        for (int kol = 0; kol < breedte; kol++)
            gfx_pixel(x + kol, y + rij, kleur);
}

static void gfx_schijf(int cx, int cy, int straal, u32 kleur)
{
    for (int y = -straal; y <= straal; y++)
        for (int x = -straal; x <= straal; x++)
            if (x * x + y * y <= straal * straal)
                gfx_pixel(cx + x, cy + y, kleur);
}

/* Dikke lijn: schijfjes langs de lijn (Bresenham) */
static void gfx_lijn(int x1, int y1, int x2, int y2, int dikte, u32 kleur)
{
    int dx = x2 - x1, dy = y2 - y1;
    int stappen = dx < 0 ? -dx : dx;
    if ((dy < 0 ? -dy : dy) > stappen)
        stappen = dy < 0 ? -dy : dy;
    if (!stappen)
        stappen = 1;
    for (int i = 0; i <= stappen; i++)
        gfx_schijf(x1 + dx * i / stappen, y1 + dy * i / stappen,
                   dikte, kleur);
}

/* Kleur lichter maken (voor glans op iconen/knoppen) */
static u32 gfx_lichter(u32 kleur, int erbij)
{
    int r = (int)((kleur >> 16) & 0xff) + erbij;
    int g = (int)((kleur >> 8) & 0xff) + erbij;
    int b = (int)(kleur & 0xff) + erbij;
    if (r > 255) r = 255;
    if (g > 255) g = 255;
    if (b > 255) b = 255;
    return (u32)((r << 16) | (g << 8) | b);
}

/* Uiterlijk-lessen 1-10 van 20: hoeken, schaduw,
 * docklabels, dockstipjes, menubalk, begroeting,
 * klokseconden, letterstijl, cursor en vergroting.
 * Lessen 1-15 van 30 erbij: vensterrand,
 * titellocatie, stoplicht, icoonvorm, patroon,
 * begroetingkleur, klokformaat, datumstijl,
 * dockgrootte, kaartenstijl, meldingenstijl,
 * widgetstijl, vastlabels, menulabels en
 * werkplekstart. Lessen 1-20 van 40 erbij:
 * kaarttitel, titelbalkstijl, stoplichtgrootte,
 * dockrand, dockglans, menulogo, klokpil,
 * begroetingschaduw, alissapil, kaarttitelkleur,
 * docklabelkleur, snelkoppelinggrootte,
 * prikkertje, favorietster, meldingenkleur,
 * widgetkleur, patroonkleur, patroongrootte,
 * cursorgrootte en dockhoverlabel.
 * 'bewaar' zet alles op schijf. */
#define UITERLIJK_AANTAL 45
static int uiterlijk[UITERLIJK_AANTAL] = {
    0,1,1,1,0,0,0,0,0,1,
    1,0,0,0,0,0,0,0,0,0,0,0,1,1,0,
    1,0,0,1,1,1,1,1,1,0,0,0,1,1,0,0,0,0,0,1
};
static char begroeting_tekst[32] = "HALLO";
static char startvolgorde[3][24];
static int aantal_startvolgorde = 0;
static const char *const uiterlijk_namen[UITERLIJK_AANTAL] = {
    "hoeken","schaduw","docklabels","dockstipjes",
    "menubalk","begroeting","klokseconden",
    "letterstijl","cursor","vergroting",
    "vensterrand","titellocatie","stoplicht",
    "icoonvorm","patroon","begroetingkleur",
    "klokformaat","datumstijl","dockgrootte",
    "kaartenstijl","meldingenstijl","widgetstijl",
    "vastlabels","menulabels","werkplekstart",
    "kaarttitel","titelbalkstijl","stoplichtgrootte",
    "dockrand","dockglans","menulogo","klokpil",
    "begroetingschaduw","alissapil",
    "kaarttitelkleur","docklabelkleur",
    "snelkoppelinggrootte","prikkertje",
    "favorietster","meldingenkleur","widgetkleur",
    "patroonkleur","patroongrootte","cursorgrootte",
    "dockhoverlabel"
};
static const char *const uiterlijk_opties[UITERLIJK_AANTAL][4] = {
    {"rond","scherp","extra",0},
    {"uit","normaal","sterk",0},
    {"uit","aan",0,0},
    {"uit","aan",0,0},
    {"thema","accent","donker","licht"},
    {"standaard","eigen",0,0},
    {"uit","aan",0,0},
    {"normaal","vet",0,0},
    {"pijl","hand","kruis",0},
    {"uit","aan",0,0},
    {"uit","dun","dik","accent"},
    {"midden","links","rechts",0},
    {"links","rechts",0,0},
    {"rond","zacht","vierkant",0},
    {"uit","stippen","strepen","raster"},
    {"wit","accent","geel","roze"},
    {"24","12",0,0},
    {"kort","lang","cijfers",0},
    {"normaal","klein","groot",0},
    {"normaal","glas","metal",0},
    {"pil","balk","compact",0},
    {"pil","kaart","compact",0},
    {"uit","aan",0,0},
    {"uit","aan",0,0},
    {"overzicht","programmas","uiterlijk","logboek"},
    {"uit","aan",0,0},                  /* kaarttitel */
    {"normaal","accent","donker","licht"},
    {"normaal","klein","groot",0},
    {"uit","dun","dik","accent"},       /* dockrand */
    {"uit","aan",0,0},                  /* dockglans */
    {"uit","aan",0,0},                  /* menulogo */
    {"uit","aan",0,0},                  /* klokpil */
    {"uit","aan",0,0},                  /* begroetingschaduw */
    {"uit","aan",0,0},                  /* alissapil */
    {"tekst","accent","wit","zwart"},
    {"tekst","accent","wit",0},
    {"normaal","klein","groot",0},
    {"uit","aan",0,0},                  /* prikkertje */
    {"uit","aan",0,0},                  /* favorietster */
    {"rood","accent","oranje","groen"},
    {"accent","rood","groen","paars"},
    {"zacht","wit","accent","geel"},
    {"normaal","klein","groot",0},
    {"normaal","groot",0,0},            /* cursorgrootte */
    {"uit","aan",0,0}                   /* dockhoverlabel */
};
static int uiterlijk_aantal_opties(int i)
{
    int n=0; while (n<4 && uiterlijk_opties[i][n]) n++;
    return n;
}

/* Vlak met ronde hoeken, zoals vensters en het dock
 * op een iMac (nieuwe reeks, les 15: uiterlijk). */
static void gfx_rond_vlak(int x, int y, int breedte, int hoogte,
                          int straal, u32 kleur)
{
    if (uiterlijk[0] == 1) straal = 0;
    else if (uiterlijk[0] == 2) straal *= 2;
    if (straal > breedte / 2) straal = breedte / 2;
    if (straal > hoogte / 2) straal = hoogte / 2;
    for (int rij = 0; rij < hoogte; rij++) {
        int inset = 0;
        int dy = rij < straal ? straal - 1 - rij
               : rij >= hoogte - straal ? rij - (hoogte - straal)
               : -1;
        if (dy >= 0) {
            while (inset < straal &&
                   inset * inset + dy * dy <
                       straal * straal - straal)
                inset++;
            inset = straal - inset;
            if (inset < 0) inset = 0;
        }
        gfx_vlak(x + inset, y + rij, breedte - 2 * inset, 1, kleur);
    }
}

/* Simpel 5x7-lettertype: heel alfabet, cijfers en
 * leestekens. Kleine letters worden hoofdletters. */
static const char gfx_letters[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 :/.!,-+'?()=<>$;";
static const u8 gfx_font[][7] = {
    {0x0e,0x11,0x11,0x1f,0x11,0x11,0x11}, /* A */
    {0x1e,0x11,0x11,0x1e,0x11,0x11,0x1e}, /* B */
    {0x0e,0x11,0x10,0x10,0x10,0x11,0x0e}, /* C */
    {0x1e,0x11,0x11,0x11,0x11,0x11,0x1e}, /* D */
    {0x1f,0x10,0x10,0x1e,0x10,0x10,0x1f}, /* E */
    {0x1f,0x10,0x10,0x1e,0x10,0x10,0x10}, /* F */
    {0x0e,0x11,0x10,0x17,0x11,0x11,0x0f}, /* G */
    {0x11,0x11,0x11,0x1f,0x11,0x11,0x11}, /* H */
    {0x0e,0x04,0x04,0x04,0x04,0x04,0x0e}, /* I */
    {0x07,0x02,0x02,0x02,0x02,0x12,0x0c}, /* J */
    {0x11,0x12,0x14,0x18,0x14,0x12,0x11}, /* K */
    {0x10,0x10,0x10,0x10,0x10,0x10,0x1f}, /* L */
    {0x11,0x1b,0x15,0x15,0x11,0x11,0x11}, /* M */
    {0x11,0x19,0x15,0x13,0x11,0x11,0x11}, /* N */
    {0x0e,0x11,0x11,0x11,0x11,0x11,0x0e}, /* O */
    {0x1e,0x11,0x11,0x1e,0x10,0x10,0x10}, /* P */
    {0x0e,0x11,0x11,0x11,0x15,0x12,0x0d}, /* Q */
    {0x1e,0x11,0x11,0x1e,0x14,0x12,0x11}, /* R */
    {0x0f,0x10,0x10,0x0e,0x01,0x01,0x1e}, /* S */
    {0x1f,0x04,0x04,0x04,0x04,0x04,0x04}, /* T */
    {0x11,0x11,0x11,0x11,0x11,0x11,0x0e}, /* U */
    {0x11,0x11,0x11,0x11,0x11,0x0a,0x04}, /* V */
    {0x11,0x11,0x11,0x15,0x15,0x1b,0x11}, /* W */
    {0x11,0x0a,0x04,0x04,0x04,0x0a,0x11}, /* X */
    {0x11,0x0a,0x04,0x04,0x04,0x04,0x04}, /* Y */
    {0x1f,0x01,0x02,0x04,0x08,0x10,0x1f}, /* Z */
    {0x0e,0x11,0x13,0x15,0x19,0x11,0x0e}, /* 0 */
    {0x04,0x0c,0x04,0x04,0x04,0x04,0x0e}, /* 1 */
    {0x0e,0x11,0x01,0x06,0x08,0x10,0x1f}, /* 2 */
    {0x0e,0x11,0x01,0x06,0x01,0x11,0x0e}, /* 3 */
    {0x02,0x06,0x0a,0x12,0x1f,0x02,0x02}, /* 4 */
    {0x1f,0x10,0x1e,0x01,0x01,0x11,0x0e}, /* 5 */
    {0x06,0x08,0x10,0x1e,0x11,0x11,0x0e}, /* 6 */
    {0x1f,0x01,0x02,0x04,0x08,0x08,0x08}, /* 7 */
    {0x0e,0x11,0x11,0x0e,0x11,0x11,0x0e}, /* 8 */
    {0x0e,0x11,0x11,0x0f,0x01,0x02,0x0c}, /* 9 */
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* spatie */
    {0x00,0x04,0x04,0x00,0x04,0x04,0x00}, /* : */
    {0x01,0x01,0x02,0x04,0x08,0x10,0x10}, /* / */
    {0x00,0x00,0x00,0x00,0x00,0x0c,0x0c}, /* . */
    {0x04,0x04,0x04,0x04,0x04,0x00,0x04}, /* ! */
    {0x00,0x00,0x00,0x00,0x0c,0x04,0x08}, /* , */
    {0x00,0x00,0x00,0x1f,0x00,0x00,0x00}, /* - */
    {0x00,0x04,0x04,0x1f,0x04,0x04,0x00}, /* + */
    {0x04,0x04,0x08,0x00,0x00,0x00,0x00}, /* ' */
    {0x0e,0x11,0x01,0x02,0x04,0x00,0x04}, /* ? */
    {0x02,0x04,0x08,0x08,0x08,0x04,0x02}, /* ( */
    {0x08,0x04,0x02,0x02,0x02,0x04,0x08}, /* ) */
    {0x00,0x00,0x1f,0x00,0x1f,0x00,0x00}, /* = */
    {0x02,0x04,0x08,0x10,0x08,0x04,0x02}, /* < */
    {0x08,0x04,0x02,0x01,0x02,0x04,0x08}, /* > */
    {0x04,0x0f,0x14,0x0e,0x05,0x1e,0x04}, /* $ */
    {0x00,0x0c,0x0c,0x00,0x0c,0x04,0x08}, /* ; */
};

static int gfx_tekst_breedte(const char *tekst, int schaal)
{
    if (!tekst[0])
        return 0;
    return str_len(tekst) * 6 * schaal - schaal;
}

/* Tekst links uitgelijnd op (x, y); kleine letters
 * worden hoofdletters, onbekende tekens een spatie. */
static void gfx_tekst_links(int x, int y, const char *tekst,
                            int schaal, u32 kleur)
{
    for (int i = 0; tekst[i]; i++) {
        char c = tekst[i];
        if (c >= 'a' && c <= 'z')
            c = (char)(c - 'a' + 'A');
        int idx = 36;                       /* spatie */
        for (int j = 0; gfx_letters[j]; j++)
            if (gfx_letters[j] == c)
                idx = j;
        for (int rij = 0; rij < 7; rij++)
            for (int kol = 0; kol < 5; kol++)
                if (gfx_font[idx][rij] & (1 << (4 - kol))) {
                    gfx_vlak(x + i * 6 * schaal + kol * schaal,
                             y + rij * schaal, schaal, schaal, kleur);
                    if (uiterlijk[7])
                        gfx_vlak(x + i * 6 * schaal +
                                 kol * schaal + 1,
                                 y + rij * schaal, schaal, schaal,
                                 kleur);
                }
    }
}

/* Hoogstens max tekens, zodat tekst in een kaart blijft */
static void gfx_tekst_max(int x, int y, const char *tekst, int max,
                          int schaal, u32 kleur)
{
    char buf[64];
    int i = 0;
    while (tekst[i] && i < max && i < 63) {
        buf[i] = tekst[i];
        i++;
    }
    buf[i] = '\0';
    gfx_tekst_links(x, y, buf, schaal, kleur);
}

/* Tekst gecentreerd rond cx */
static void gfx_tekst(int cx, int y, const char *tekst, int schaal,
                      u32 kleur)
{
    gfx_tekst_links(cx - gfx_tekst_breedte(tekst, schaal) / 2,
                    y, tekst, schaal, kleur);
}

/* Het Coldmania-logo in echte pixels: unicursal hexagram
 * (Thelema-symbool) met een klavertjevier in het midden,
 * zoals op coldmania.be. Donker bureaublad, menubalk
 * bovenaan en dock onderaan, zoals een iMac. */

/* Alle VGA-registers bewaren en terugzetten, zodat de
 * tekstmodus na het grafische logo weer netjes werkt.
 * De VBE-modus verandert die registers; zonder herstel
 * blijft het scherm een gekleurde streepjesbrij. */
static u8 vga_misc, vga_seq[5], vga_crtc[25], vga_gfx[9], vga_attr[21];
static u8 vga_dac[256][3];
static u8 vga_font[8192];   /* lettertype uit plane 2 */

static void vga_font_bewaar(void);
static void vga_bewaar(void)
{
    vga_misc = inb(0x3cc);
    for (int i = 0; i < 5; i++) {
        outb(0x3c4, (u8)i);
        vga_seq[i] = inb(0x3c5);
    }
    for (int i = 0; i < 25; i++) {
        outb(0x3d4, (u8)i);
        vga_crtc[i] = inb(0x3d5);
    }
    for (int i = 0; i < 9; i++) {
        outb(0x3ce, (u8)i);
        vga_gfx[i] = inb(0x3cf);
    }
    for (int i = 0; i < 21; i++) {
        (void)inb(0x3da);                   /* flip-flop reset */
        outb(0x3c0, (u8)i);
        vga_attr[i] = inb(0x3c1);
    }
    (void)inb(0x3da);
    outb(0x3c0, 0x20);                      /* beeld weer aan */
    outb(0x3c7, 0);
    for (int i = 0; i < 256; i++)
        for (int j = 0; j < 3; j++)
            vga_dac[i][j] = inb(0x3c9);
    vga_font_bewaar();
}


/* Lettertype (plane 2) bewaren: de grafische modus kan
 * dat vlak leegmaken, en dan wordt tekst streepjes. */
static void vga_font_bewaar(void)
{
    volatile u8 *vlak = (volatile u8 *)0xa0000;
    outb(0x3c4, 2); outb(0x3c5, 0x04);      /* alleen plane 2 */
    outb(0x3c4, 4); outb(0x3c5, 0x06);      /* geen chain4/odd-even */
    outb(0x3ce, 4); outb(0x3cf, 0x02);      /* lees plane 2 */
    outb(0x3ce, 5); outb(0x3cf, 0x00);
    outb(0x3ce, 6); outb(0x3cf, 0x05);      /* geheugen op 0xa0000 */
    for (int i = 0; i < 8192; i++)
        vga_font[i] = vlak[i];
    /* Sequencer/graphics terug naar bewaarde tekststand */
    for (int i = 1; i < 5; i++) {
        outb(0x3c4, (u8)i);
        outb(0x3c5, vga_seq[i]);
    }
    for (int i = 0; i < 9; i++) {
        outb(0x3ce, (u8)i);
        outb(0x3cf, vga_gfx[i]);
    }
}

static void vga_font_herstel(void)
{
    volatile u8 *vlak = (volatile u8 *)0xa0000;
    outb(0x3c4, 2); outb(0x3c5, 0x04);
    outb(0x3c4, 4); outb(0x3c5, 0x06);
    outb(0x3ce, 4); outb(0x3cf, 0x02);
    outb(0x3ce, 5); outb(0x3cf, 0x00);
    outb(0x3ce, 6); outb(0x3cf, 0x05);
    for (int i = 0; i < 8192; i++)
        vlak[i] = vga_font[i];
    for (int i = 1; i < 5; i++) {
        outb(0x3c4, (u8)i);
        outb(0x3c5, vga_seq[i]);
    }
    for (int i = 0; i < 9; i++) {
        outb(0x3ce, (u8)i);
        outb(0x3cf, vga_gfx[i]);
    }
}

static void vga_herstel(void)
{
    outb(0x3c2, vga_misc);
    /* Sequencer: eerst in reset, dan registers, dan los */
    outb(0x3c4, 0); outb(0x3c5, 0x01);
    for (int i = 1; i < 5; i++) {
        outb(0x3c4, (u8)i);
        outb(0x3c5, vga_seq[i]);
    }
    outb(0x3c4, 0); outb(0x3c5, vga_seq[0]);
    /* CRTC: registers 0-7 ontgrendelen */
    outb(0x3d4, 0x11); outb(0x3d5, (u8)(vga_crtc[0x11] & 0x7f));
    for (int i = 0; i < 25; i++) {
        outb(0x3d4, (u8)i);
        outb(0x3d5, vga_crtc[i]);
    }
    for (int i = 0; i < 9; i++) {
        outb(0x3ce, (u8)i);
        outb(0x3cf, vga_gfx[i]);
    }
    for (int i = 0; i < 21; i++) {
        (void)inb(0x3da);
        outb(0x3c0, (u8)i);
        outb(0x3c0, vga_attr[i]);
    }
    (void)inb(0x3da);
    outb(0x3c0, 0x20);                      /* beeld weer aan */
    outb(0x3c8, 0);
    for (int i = 0; i < 256; i++)
        for (int j = 0; j < 3; j++)
            outb(0x3c9, vga_dac[i][j]);
    vga_font_herstel();
    /* Hardware-cursor weer verbergen */
    outb(0x3d4, 0x0a);
    outb(0x3d5, 0x20);
}

/* Het echte Coldmania-logo, precies zoals op de site
 * en Geerts foto: dik zwart unicursal hexagram, in
 * een doorlopende lijn getekend door zes punten
 * (punt boven en onder, punten links en rechts),
 * met een gevuld zwart klavertjevier in het midden.
 * Geen vierkant, geen cirkel eromheen, geen steeltje.
 * Volgorde: boven -> linksonder -> rechtsboven ->
 * onder -> linksboven -> rechtsonder -> boven. */
static void gfx_logo_teken(int cx, int cy, int straal, int dikte,
                           u32 kleur, u32 achtergrond)
{
    int zij = straal * 866 / 1000;
    int half = straal / 2;
    const int px[6] = {0, zij, zij, 0, -zij, -zij};
    const int py[6] = {-straal, -half, half, straal, half, -half};
    static const int volgorde[7] = {0, 4, 1, 3, 5, 2, 0};
    for (int i = 0; i < 6; i++) {
        int a = volgorde[i], b = volgorde[i + 1];
        gfx_lijn(cx + px[a], cy + py[a], cx + px[b], cy + py[b],
                 dikte, kleur);
    }
    /* Klavertjevier: eerst lichte halo als een geheel,
     * daarna de gevulde zwarte blaadjes erbovenop. */
    int blad = straal * 165 / 1000;
    int halo = straal * 220 / 1000;
    int off = straal * 134 / 1000;
    if (blad < 2) blad = 2;
    if (halo < blad + 1) halo = blad + 1;
    if (off < 1) off = 1;
    gfx_schijf(cx - off, cy - off, halo, achtergrond);
    gfx_schijf(cx + off, cy - off, halo, achtergrond);
    gfx_schijf(cx - off, cy + off, halo, achtergrond);
    gfx_schijf(cx + off, cy + off, halo, achtergrond);
    gfx_schijf(cx, cy, halo * 3 / 5, achtergrond);
    gfx_schijf(cx - off, cy - off, blad, kleur);
    gfx_schijf(cx + off, cy - off, blad, kleur);
    gfx_schijf(cx - off, cy + off, blad, kleur);
    gfx_schijf(cx + off, cy + off, blad, kleur);
    gfx_schijf(cx, cy, blad * 3 / 5, kleur);
}

static int gfx_logo(void)
{
    u16 vbe_id = vbe_lees(0);
    if (vbe_id < 0xb0c0 || vbe_id > 0xb0c6)
        return 0;                           /* geen Bochs-VBE */
    u32 fb = vga_framebuffer();
    if (!fb)
        return 0;
    gfx_fb = (volatile u32 *)fb;
    vga_bewaar();

    vbe_schrijf(4, 0x00);                   /* eerst uit */
    vbe_schrijf(1, GFX_BREED);
    vbe_schrijf(2, GFX_HOOG);
    vbe_schrijf(3, 32);                     /* 32-bit kleur */
    vbe_schrijf(4, 0x41);                   /* aan + framebuffer */

    /* Lichte achtergrond, zoals op de site: het logo
     * zelf is dik zwart, dus geen donker scherm. */
    for (int y = 0; y < GFX_HOOG; y++)
        for (int x = 0; x < GFX_BREED; x++) {
            int dx = x - 320, dy = y - 210;
            int afstand = dx * dx / 64 + dy * dy / 64;
            int licht = 252 - afstand / 160;
            if (licht < 232)
                licht = 232;
            gfx_fb[y * GFX_BREED + x] =
                (u32)((licht << 16) | (licht << 8) | (licht - 4));
        }

    /* Menubalk bovenaan, dock onderaan */
    gfx_vlak(0, 0, GFX_BREED, 24, 0x00d8d8dc);
    gfx_logo_teken(18, 12, 9, 1, 0x00111111, 0x00d8d8dc);
    gfx_tekst(70, 6, "GEERT", 2, 0x00111118);
    gfx_vlak(150, 448, 340, 26, 0x00c8c8ce);
    {
        static const u32 dock_kleuren[] = {
            0x00e04040, 0x0040a0e0, 0x00e0c040, 0x0040c060,
            0x00a060e0, 0x004060e0, 0x00f2f2f5, 0x00808088
        };
        for (int i = 0; i < 8; i++)
            gfx_vlak(162 + i * 41, 452, 18, 18, dock_kleuren[i]);
    }

    /* Het echte logo: dik zwart, een doorlopende lijn,
     * gevuld zwart klavertjevier, geen vierkant/cirkel. */
    gfx_logo_teken(320, 205, 112, 10, 0x00111111, 0x00f8f8fa);

    gfx_tekst(320, 345, "COLDMANIA", 4, 0x00111111);
    gfx_tekst(320, 385, "GEERT", 2, 0x0060606c);
    gfx_tekst(320, 415, "DRUK OP EEN TOETS", 2, 0x00808088);

    wacht_op_toets();
    vbe_schrijf(4, 0x00);                   /* grafisch uit */
    vga_herstel();                          /* tekstmodus terug */
    return 1;
}


/* --- Grafisch bureaublad, eerste stap ---
 * Echt grafisch bureaublad in 640x480 zoals het
 * iMac-voorbeeld: menubalk bovenaan, groot "Hallo",
 * kaarten/vensters met stoplichtknoppen (klok,
 * kalender, taken, notities, agenda, Coldmania) en
 * een dock onderaan. De kaarten tonen echte gegevens
 * van deze sessie. De PS/2-muis beweegt een cursor;
 * klikken op dock of kaart opent de app in een
 * venster; de rode stoplichtknop sluit het weer,
 * slepen aan de titelbalk verplaatst het venster,
 * in Notities kan je rechtstreeks typen en in
 * Taken klik je een taak aan om af te vinken of
 * typ je een nieuwe taak met Enter erbij, en in
 * Kalender/Agenda typ je een nieuwe afspraak.
 * Esc (of een toets) gaat terug naar tekst. */
#define GFX_DONKER  0x00141828
/* Thema (les 1 van 20) en accentkleur (les 2):
 * de kaart-, tekst- en accentkleuren zijn nu
 * variabelen, zodat 'thema donker' en
 * 'accent rood' het hele bureaublad veranderen,
 * zoals op een iMac. 'bewaar' zet ze op schijf. */
static u32 gfx_kaart_kleur = 0x00f2f2f5;
static u32 gfx_balk_kleur = 0x00e2e2e8;
static u32 gfx_rand_kleur = 0x009a9aa2;
static u32 gfx_tekst_kleur = 0x001c1c22;
static u32 gfx_zacht_kleur = 0x0060606c;
static u32 gfx_accent_kleur = 0x000a64c8;
#define GFX_KAART   gfx_kaart_kleur
#define GFX_BALK    gfx_balk_kleur
#define GFX_RAND    gfx_rand_kleur
#define GFX_TEKST   gfx_tekst_kleur
#define GFX_ZACHT   gfx_zacht_kleur
#define GFX_ACCENT  gfx_accent_kleur
static int thema_mode = 0;      /* 0 licht 1 donker 2 metal */
static const char *const thema_namen[3] = {
    "licht", "donker", "metal"
};
static const char *const thema_titels[3] = {
    "LICHT", "DONKER", "METAL"
};
static void thema_zet(int mode)
{
    thema_mode = mode;
    if (mode == 1) {                    /* donker */
        gfx_kaart_kleur = 0x00262c3c;
        gfx_balk_kleur = 0x001c2230;
        gfx_rand_kleur = 0x004a5468;
        gfx_tekst_kleur = 0x00f2f4f8;
        gfx_zacht_kleur = 0x00a8b2c4;
    } else if (mode == 2) {             /* metal */
        gfx_kaart_kleur = 0x0018181c;
        gfx_balk_kleur = 0x00101012;
        gfx_rand_kleur = 0x005c2a2a;
        gfx_tekst_kleur = 0x00f4ecec;
        gfx_zacht_kleur = 0x00b8a0a0;
    } else {                            /* licht */
        gfx_kaart_kleur = 0x00f2f2f5;
        gfx_balk_kleur = 0x00e2e2e8;
        gfx_rand_kleur = 0x009a9aa2;
        gfx_tekst_kleur = 0x001c1c22;
        gfx_zacht_kleur = 0x0060606c;
    }
}
static int accent_idx = 0;
static const char *const accent_namen[6] = {
    "blauw", "rood", "oranje", "groen", "paars", "roze"
};
static const u32 accent_kleuren[6] = {
    0x000a64c8, 0x00d03030, 0x00e08030,
    0x00208040, 0x007040c0, 0x00d05090
};
static void accent_zet(int idx)
{
    accent_idx = idx;
    gfx_accent_kleur = accent_kleuren[idx];
}
/* Widget rechtsboven (les 4 van 20): een pil met
 * programma's, taken, gewicht of klok. Klikken
 * opent de Werkplek (les 5). */
static int widget_mode = 1;     /* 0 uit, 1..4 keuze */
static const char *const widget_namen[5] = {
    "uit", "programmas", "taken", "gewicht", "klok"
};
static const char *const widget_titels[5] = {
    "UIT", "PROGRAMMA'S", "TAKEN", "GEWICHT", "KLOK"
};
/* Werkplek (les 5): paneel met tabbladen */
static int gfx_werkplek = 0;
static int gfx_werkplek_tab = 0;
static char gfx_werkplek_melding[64];
/* Favorieten (les 11) en groepen (les 12) */
#define MAX_FAVORIET 8
static char favoriet_namen[MAX_FAVORIET][24];
static int aantal_favoriet = 0;
static int favoriet_index(const char *naam)
{
    for (int i = 0; i < aantal_favoriet; i++)
        if (str_equal_ci(naam, favoriet_namen[i]))
            return i;
    return -1;
}
static int is_favoriet(const char *naam)
{
    return favoriet_index(naam) >= 0;
}
/* Versie en beschrijving per eigen programma
 * (lessen 26-27 van 30); 'bewaar' zet ze op schijf. */
#define MAX_META 8
static char versie_namen[MAX_META][24];
static int versie_waarden[MAX_META];
static int aantal_versie = 0;
static char beschrijf_namen[MAX_META][24];
static char beschrijf_teksten[MAX_META][48];
static int aantal_beschrijf = 0;
static int versie_van(const char *naam)
{
    for (int i = 0; i < aantal_versie; i++)
        if (str_equal_ci(naam, versie_namen[i]))
            return versie_waarden[i];
    return 0;
}
static const char *beschrijf_van(const char *naam)
{
    for (int i = 0; i < aantal_beschrijf; i++)
        if (str_equal_ci(naam, beschrijf_namen[i]))
            return beschrijf_teksten[i];
    return 0;
}
#define MAX_GROEP 12
static char groep_programmas[MAX_GROEP][24];
static char groep_namen[MAX_GROEP][24];
static int aantal_groep = 0;
static const char *groep_van(const char *naam)
{
    for (int i = 0; i < aantal_groep; i++)
        if (str_equal_ci(naam, groep_programmas[i]))
            return groep_namen[i];
    return 0;
}
/* Snelstart 1-4 (les 15), later draaien (les 16)
 * en logboek (les 17, alleen deze sessie). */
static char snelstart_namen[4][24];
static char later_naam[24];
static int later_due = -1;
static int later_seconden = 0;
#define MAX_LOG 8
static char log_regels[MAX_LOG][64];
static int aantal_log = 0;
static void log_voeg_toe(const char *tekst)
{
    for (int i = MAX_LOG - 1; i > 0; i--)
        kopieer_tekst(log_regels[i], log_regels[i - 1],
                      sizeof(log_regels[i]));
    kopieer_tekst(log_regels[0], tekst,
                  sizeof(log_regels[0]));
    if (aantal_log < MAX_LOG)
        aantal_log++;
}

/* Vensterkaart: schaduw, lichte kaart, titelbalk met
 * stoplichtknoppen en titel in het midden. */
static void gfx_kaart(int x, int y, int breedte, int hoogte,
                      const char *titel)
{
    /* Zachte schaduw, ronde hoeken, lichte kaart met
     * kleurverloop in de titelbalk (les 15: uiterlijk,
     * zoals vensters op een iMac). Klikzones blijven
     * precies dezelfde als voorheen. */
    if (uiterlijk[1]) {
        int s = uiterlijk[1] == 2 ? 8 : 3;
        gfx_rond_vlak(x + s, y + s + 3, breedte, hoogte, 10,
                      0x00081018);
        gfx_rond_vlak(x + 1, y + 3, breedte, hoogte, 10,
                      0x00142034);
    }
    /* Vensterrand (les 1 van 30): uit, dun, dik of
     * in je accentkleur. Kaartenstijl (les 10):
     * normaal, glas (lichtblauw) of metal (grijs). */
    if (uiterlijk[10]) {
        int dik = uiterlijk[10] == 2 ? 3
                : uiterlijk[10] == 3 ? 2 : 1;
        gfx_rond_vlak(x - dik, y - dik, breedte + 2 * dik,
                      hoogte + 2 * dik, 10 + dik,
                      uiterlijk[10] == 3 ? GFX_ACCENT
                                         : GFX_RAND);
    }
    gfx_rond_vlak(x, y, breedte, hoogte, 10,
                  uiterlijk[19] == 1
                      ? (thema_mode ? 0x001c2c40 : 0x00eaf6ff)
                  : uiterlijk[19] == 2
                      ? (thema_mode ? 0x002a2a30 : 0x00e2e2e6)
                      : GFX_KAART);
    for (int rij = 0; rij < 22; rij++) {
        int licht = thema_mode == 0 ? 238 - rij * 2
                    : thema_mode == 1 ? 58 - rij
                                      : 34 - rij / 2;
        u32 balk = (u32)((licht << 16) | (licht << 8) |
                         (licht + 6));
        if (uiterlijk[26] == 1)
            balk = gfx_lichter(GFX_ACCENT, 110 - rij * 3);
        else if (uiterlijk[26] == 2) {
            int grijs = 52 - rij;
            balk = (u32)((grijs << 16) | (grijs << 8) |
                         (grijs + 10));
        } else if (uiterlijk[26] == 3) {
            int grijs = 248 - rij * 2;
            balk = (u32)((grijs << 16) | (grijs << 8) |
                         grijs);
        } else if (uiterlijk[19] == 1)
            balk = gfx_lichter(GFX_ACCENT, 130 - rij * 3);
        else if (uiterlijk[19] == 2) {
            int grijs = (thema_mode ? 52 : 120) - rij;
            balk = (u32)(((grijs + 40) << 16) |
                         (grijs << 8) | grijs);
        }
        if (rij < 10)
            gfx_rond_vlak(x, y + rij, breedte, 22 - rij, 10, balk);
        else
            gfx_vlak(x, y + rij, breedte, 1, balk);
    }
    gfx_vlak(x + 8, y + 22, breedte - 16, 1, GFX_RAND);
    gfx_vlak(x + 8, y + 23, breedte - 16, 1,
             thema_mode == 0 ? 0x00ffffff : GFX_KAART);
    /* Stoplichtknoppen met glans: rood, geel, groen.
     * Links zoals een iMac, of rechts (les 3 van 30). */
    static const u32 knoppen[3] = {
        0x00e04040, 0x00e0c040, 0x0040c060
    };
    int knop_x = uiterlijk[12] ? x + breedte - 50 : x + 14;
    int knop_r = uiterlijk[27] == 1 ? 3
               : uiterlijk[27] == 2 ? 7 : 5;
    for (int i = 0; i < 3; i++) {
        gfx_schijf(knop_x + i * 18, y + 12, knop_r + 1,
                   gfx_lichter(knoppen[i], -50));
        gfx_schijf(knop_x + i * 18, y + 11, knop_r,
                   knoppen[i]);
        gfx_schijf(knop_x - 2 + i * 18, y + 9, 2,
                   gfx_lichter(knoppen[i], 90));
    }
    /* Titellocatie (les 2 van 30): midden, links of
     * rechts in de titelbalk. */
    int titel_x = x + breedte / 2;
    if (uiterlijk[11] == 1)
        titel_x = x + (uiterlijk[12] ? 16 : 70) +
                  gfx_tekst_breedte(titel, 2) / 2;
    else if (uiterlijk[11] == 2)
        titel_x = x + breedte -
                  (uiterlijk[12] ? 70 : 16) -
                  gfx_tekst_breedte(titel, 2) / 2;
    if (uiterlijk[25]) {                /* kaarttitel */
        gfx_tekst(titel_x + 1, y + 5, titel, 2,
                  thema_mode == 0 ? 0x00ffffff
                                  : 0x00000000);
        gfx_tekst(titel_x, y + 4, titel, 2,
                  uiterlijk[34] == 1 ? GFX_ACCENT
                  : uiterlijk[34] == 2 ? 0x00ffffff
                  : uiterlijk[34] == 3 ? 0x00111111
                                       : GFX_TEKST);
    }
}


/* --- Les: muis ---
 * PS/2-muisdriver via de toetsenbordcontroller
 * (poorten 0x60/0x64, AUX-kanaal). Coldcore zet de
 * muis aan, leest pakketjes van 3 bytes (knoppen,
 * beweging x, beweging y) en tekent een pijlcursor
 * in het grafische bureaublad. Klikken op het dock
 * of een kaart opent de app in een venster met de
 * echte gegevens van deze sessie; de rode
 * stoplichtknop sluit het venster weer, klikken
 * op een andere app in het dock wisselt, slepen
 * aan de titelbalk verplaatst het venster en in
 * Notities typ je rechtstreeks met AZERTY.
 * Terug naar tekst doe je met Esc of een toets. */
static int muis_x = 320, muis_y = 240;
static int muis_knoppen = 0, muis_aan = 0, muis_getekend = 0;
#define MUIS_BREED 12
#define MUIS_HOOG  17
static u32 muis_achter[MUIS_BREED * MUIS_HOOG];
static const char *muis_pijl[MUIS_HOOG] = {
    "X           ",
    "XX          ",
    "X.X         ",
    "X..X        ",
    "X...X       ",
    "X....X      ",
    "X.....X     ",
    "X......X    ",
    "X.......X   ",
    "X........X  ",
    "X.....XXXXX ",
    "X..X..X     ",
    "X.X X..X    ",
    "XX  X..X    ",
    "X    X..X   ",
    "     X..X   ",
    "      XX    ",
};

static void muis_cursor_wis(void)
{
    if (!muis_getekend)
        return;
    for (int rij = 0; rij < MUIS_HOOG; rij++)
        for (int kol = 0; kol < MUIS_BREED; kol++) {
            int x = muis_x + kol, y = muis_y + rij;
            if (x < GFX_BREED && y < GFX_HOOG)
                gfx_fb[y * GFX_BREED + x] =
                    muis_achter[rij * MUIS_BREED + kol];
        }
    muis_getekend = 0;
}

static void muis_cursor_teken(void)
{
    for (int rij = 0; rij < MUIS_HOOG; rij++)
        for (int kol = 0; kol < MUIS_BREED; kol++) {
            int x = muis_x + kol, y = muis_y + rij;
            muis_achter[rij * MUIS_BREED + kol] =
                (x < GFX_BREED && y < GFX_HOOG)
                    ? gfx_fb[y * GFX_BREED + x] : 0;
        }
    static const char *hand[MUIS_HOOG] = {
        "    XX      ","   X..X     ","   X..XXX   ",
        "   X..X.X.X ","   X..X.X.X "," XX X..X.X.X",
        "X..XX......X","X...........X"," X..........X",
        "  X.........X","  X.........X","   X.......X ",
        "   X.......X ","    X.....X  ","    X.....X  ",
        "     XXXXX   ","             "
    };
    for (int rij = 0; rij < MUIS_HOOG; rij++)
        for (int kol = 0; kol < MUIS_BREED; kol++) {
            char c = uiterlijk[8] == 2
                ? ((rij == 8 || kol == 5) ? 'X' : ' ')
                : uiterlijk[8] == 1 ? hand[rij][kol]
                : muis_pijl[rij][kol];
            if (c == 'X') {
                gfx_pixel(muis_x + kol, muis_y + rij,
                          0x00000000);
                if (uiterlijk[43])
                    gfx_pixel(muis_x + kol + 1,
                              muis_y + rij, 0x00000000);
            } else if (c == '.') {
                gfx_pixel(muis_x + kol, muis_y + rij,
                          0x00ffffff);
                if (uiterlijk[43])
                    gfx_pixel(muis_x + kol + 1,
                              muis_y + rij, 0x00ffffff);
            }
        }
    muis_getekend = 1;
}

static int ps2_wacht_invoer(void)
{
    for (int i = 0; i < 100000; i++)
        if (!(inb(0x64) & 2))
            return 1;
    return 0;
}

static int ps2_wacht_uitvoer(void)
{
    for (int i = 0; i < 100000; i++)
        if (inb(0x64) & 1)
            return 1;
    return 0;
}

/* Commando naar de muis sturen, wachten op ACK (0xfa) */
static int muis_stuur(u8 commando)
{
    if (!ps2_wacht_invoer())
        return 0;
    outb(0x64, 0xd4);                       /* naar AUX/muis */
    if (!ps2_wacht_invoer())
        return 0;
    outb(0x60, commando);
    for (int i = 0; i < 100000; i++) {
        if (inb(0x64) & 1) {
            u8 antwoord = inb(0x60);
            if (antwoord == 0xfa)
                return 1;
            if (antwoord == 0xfe)
                return 0;
        }
    }
    return 0;
}

static int muis_start(void)
{
    while (inb(0x64) & 1)                   /* oude bytes weg */
        (void)inb(0x60);
    if (!ps2_wacht_invoer())
        return 0;
    outb(0x64, 0xa8);                       /* AUX-poort aan */
    if (!ps2_wacht_invoer())
        return 0;
    outb(0x64, 0x20);                       /* configuratie lezen */
    if (!ps2_wacht_uitvoer())
        return 0;
    u8 config = inb(0x60);
    config |= 0x02;                         /* muis-IRQ aan */
    config &= (u8)~0x20;                    /* muisklok aan */
    if (!ps2_wacht_invoer())
        return 0;
    outb(0x64, 0x60);                       /* configuratie schrijven */
    if (!ps2_wacht_invoer())
        return 0;
    outb(0x60, config);
    if (!muis_stuur(0xf6))                  /* standaardinstelling */
        return 0;
    if (!muis_stuur(0xf4))                  /* pakketjes sturen aan */
        return 0;
    muis_knoppen = 0;
    muis_aan = 1;
    return 1;
}

static void muis_stop(void)
{
    if (muis_aan)
        (void)muis_stuur(0xf5);             /* pakketjes uit */
    muis_aan = 0;
    while (inb(0x64) & 1)                   /* restbytes weg */
        (void)inb(0x60);
}

static void gfx_bureaublad_teken(void);
static void gfx_app_venster(const char *naam);

/* Bestanden-app: de mappen/bestanden zelf staan verderop
 * in dit bestand; deze hulpfuncties staan daar ook. */
static int gfx_aantal_mappen(void);
static int gfx_huidige_map(void);
static const char *gfx_map_naam(int i);
static void gfx_ga_naar_map(int i);
static int gfx_aantal_bestanden(void);
static int gfx_bestand_index(int nth);
static const char *gfx_bestand_naam(int idx);
static const char *gfx_bestand_inhoud(int idx);
static int gfx_bestand_gekozen = -1;
/* Eigen programma's (les 18): bestanden met .programma
 * erachter, in de huidige map. De functies staan bij
 * de bestanden verderop. */
static int gfx_eigen_aantal(void);
static const char *gfx_eigen_naam(int nth);
static int gfx_eigen_wis(int nth);
static const char *gfx_eigen_inhoud(int nth);
static int gfx_studio_voorbeeld(void);
/* Snelkoppelingen (les 1 van 10), verderop */
#define MAX_VAST 4
static const char *vast_zichtbaar(int nth);
static const char *eerste_woord(const char *arg, char *woord,
                                int max);
/* Programmawinkel (les 20): catalogus verderop,
 * installeren/verwijderen bij de eigen programma's. */
static int gfx_winkel_geinstalleerd(int i);
static int gfx_winkel_aantal_geinstalleerd(void);
static int gfx_winkel_installeer(int i);
static int gfx_winkel_verwijder(int i);
static void eigen_programma_draai(const char *arg);
static void voer_commando_uit(const char *cmd);
static int gfx_aantal_draait(void);

/* Welke app/kaart ligt er op (x, y)? 0 = niks */
static const char *gfx_klik_naam(int x, int y)
{
    static const char *apps[] = {
        "KALENDER", "BROWSER", "NOTITIES", "TAKEN",
        "BOODSCHAPPEN", "MUZIEK", "SPEL", "BESTANDEN",
        "COLDMANIA", "REKEN", "TEKEN", "HELP"
    };
    if (y >= 368 && y < 436 && x >= 43 && x < 595)
        return apps[(x - 43) / 46];         /* dock */
    if (y < 26 && x < 96)
        return "INSTELLINGEN";  /* logo + GEERT in menubalk */
    if (y < 26 && x >= 96 && x < 152)
        return "BIBLIOTHEEK";   /* Mijn programma's */
    if (y < 26 && x >= 152 && x < 200)
        return "WINKEL";        /* Programmawinkel (les 20) */
    if (y < 26 && x >= 200 && x < 274)
        return "MONITOR";       /* Activiteitenmonitor */
    if (y < 26 && x >= 274 && x < 356)
        return "PROGRAMMAS";    /* programma's in menubalk */
    if (y < 26 && x >= 356 && x < 408)
        return "MISSIE";        /* Mission Control */
    if (y < 26 && x >= 408 && x < 460)
        return "ZOEK";          /* Spotlight (les 18) */
    if (y < 26 && x >= 460 && x < 512)
        return "STUDIO";        /* Alissa Studio (les 2) */
    if (y < 26 && x >= 512)
        return "CENTRUM";       /* datum/klok: Bedieningspaneel */
    if (y < 26)
        return "MENUBALK";
    if (y < 78)
        return "ALISSA";   /* klik op Hallo: chat met Alissa */
    if (x >= 24 && x < 304) {
        if (y >= 78 && y < 190)  return "KLOK";
        if (y >= 198 && y < 274) return "TAKEN";
        if (y >= 282 && y < 358) return "NOTITIES";
    }
    if (x >= 336 && x < 616) {
        if (y >= 78 && y < 190)  return "KALENDER";
        if (y >= 198 && y < 274) return "AGENDA";
        if (y >= 282 && y < 358) return "COLDMANIA";
    }
    return 0;
}

/* Plek van het open app-venster; slepen aan de
 * titelbalk verplaatst het (les: vensters slepen). */
static int venster_x = 90, venster_y = 52;
/* Groot venster (nieuwe reeks les 3 van 10): de groene
 * stoplichtknop maakt het programma-venster groot,
 * bijna het hele bureaublad zoals op een iMac, en nog
 * eens klikken zet het terug op de oude plek en maat.
 * In tekst start 'groot reken' een programma meteen
 * groot. Coldcore kreeg deze les ook meer ruimte:
 * de bootloader laadt nu tot 448 KiB kernel (was
 * 384 KiB) en de stapel staat hoger in het geheugen,
 * zodat er plaats blijft voor grotere programma's. */
static int venster_w = 460, venster_h = 300;
static int venster_groot = 0;
static int venster_oud_x = 90, venster_oud_y = 52;
static int venster_plak = 1; /* 0 links 1 midden 2 rechts */
static void venster_plak_zet(int plak)
{
    venster_plak = plak;
    venster_groot = 0;
    if (plak == 0) {
        venster_x = 16; venster_y = 32;
        venster_w = 296; venster_h = 328;
    } else if (plak == 2) {
        venster_x = 328; venster_y = 32;
        venster_w = 296; venster_h = 328;
    } else {
        venster_x = 90; venster_y = 52;
        venster_w = 460; venster_h = 300;
    }
}
static void venster_zet_groot(int groot)
{
    if (groot && !venster_groot) {
        venster_oud_x = venster_x;
        venster_oud_y = venster_y;
        venster_x = 16;
        venster_y = 32;
        venster_w = 608;
        venster_h = 328;
        venster_groot = 1;
        venster_plak = 1;
    } else if (!groot && venster_groot) {
        venster_x = venster_oud_x;
        venster_y = venster_oud_y;
        venster_w = 460;
        venster_h = 300;
        venster_groot = 0;
    }
}
/* Invoerregels van de grafische Taken- en Agenda-app */
static char gfx_taak_invoer[48];
static char gfx_agenda_invoer[48];
static char gfx_koop_invoer[48];
/* Grafische Spel-app: raad het getal met muisklik */
static int gfx_spel_geheim = 0;
static int gfx_spel_pogingen = 0;
static int gfx_spel_laatste = 0;
static int gfx_spel_feedback = 0; /* 0=geen 1=hoger 2=lager 3=juist */
/* Grafische Muziek-app: klik een liedje om te spelen */
static int gfx_muziek_laatste = -1;
static int gfx_muziek_status = 0; /* 0=geen 1=speelt 2=gespeeld */
/* Grafische Rekenmachine-app: klik cijfers en bewerkingen,
 * of typ ze met AZERTY. Hele getallen, zoals 'reken'. */
static int gfx_reken_waarde = 0;    /* getal op het scherm */
static int gfx_reken_bewaard = 0;   /* eerste getal van de som */
static char gfx_reken_op = 0;       /* + - * / of 0 */
static int gfx_reken_nieuw = 1;     /* volgende cijfer begint vers */
static int gfx_reken_fout = 0;      /* delen door nul */

/* Grafische Klok-app: analoge klok + stopwatch met
 * klikbare START/STOP- en RESET-knoppen. De stopwatch
 * telt in seconden met de RTC-klok, zoals 'stopwatch'. */
static int gfx_stopwatch_loopt = 0;
static int gfx_stopwatch_start = 0;  /* seconden van de dag */
static int gfx_stopwatch_verstreken = 0;
/* Grafische Teken-app: klein tekenvel in het geheugen.
 * Elke cel is een kleurindex; 0 = wit papier. */
#define TEKEN_BREED 68
#define TEKEN_HOOG 28
static u8 gfx_teken_vel[TEKEN_BREED * TEKEN_HOOG];
static int gfx_teken_kleur = 1;
/* Grafische Kalender-app (les 14 van 20): bladeren
 * door maanden met < en >, VANDAAG springt terug,
 * klikken op een dag kiest die dag. 0 = nog niet
 * gezet, dan begint Alissa bij vandaag. */
static int gfx_kal_jaar = 0;
static int gfx_kal_maand = 0;
static int gfx_kal_dag = 0;
static void gfx_kal_naar_vandaag(void)
{
    struct rtc t;
    rtc_lees(&t);
    if (t.month >= 1 && t.month <= 12) {
        gfx_kal_jaar = t.year;
        gfx_kal_maand = t.month;
        gfx_kal_dag = t.day;
    }
}
static void gfx_kal_blader(int stap)
{
    if (!gfx_kal_maand)
        gfx_kal_naar_vandaag();
    gfx_kal_maand += stap;
    while (gfx_kal_maand < 1) {
        gfx_kal_maand += 12;
        gfx_kal_jaar--;
    }
    while (gfx_kal_maand > 12) {
        gfx_kal_maand -= 12;
        gfx_kal_jaar++;
    }
    if (gfx_kal_jaar < 1900)
        gfx_kal_jaar = 1900;
    if (gfx_kal_jaar > 2200)
        gfx_kal_jaar = 2200;
}
/* Staat er iets op het tekenvel? (les 13 van 20: dan neemt
 * 'bewaar' de tekening mee op schijf) */
static int gfx_teken_heeft(void)
{
    for (int i = 0; i < TEKEN_BREED * TEKEN_HOOG; i++)
        if (gfx_teken_vel[i])
            return 1;
    return 0;
}
static const u32 gfx_teken_kleuren[] = {
    0x00ffffff, 0x00111111, 0x00e04040, 0x00e08030,
    0x00e0c040, 0x0040c060, 0x0040a0e0, 0x00a060e0
};
/* Grafische Alissa-chat (les 15 van 20): typ een vraag
 * of klik op een woord, Alissa antwoordt in het venster.
 * Ze kent tijd, datum, taken, agenda, boodschappen,
 * notitie en grapjes; de rest leert ze nog, eerlijk. */
static char gfx_chat_invoer[48];
/* Grafische Gewicht-app (les 17 van 20): staven per
 * meting, rode doellijn op 85,0 kg en onderaan typ je
 * een nieuwe meting, zoals 'gewicht 91,1' in tekst. */
static char gfx_gewicht_invoer[24];
static int gfx_gewicht_fout = 0;
/* Achtergrond kiezen (nieuwe reeks les 5 van 10):
 * vier achtergronden voor het grafische bureaublad,
 * zoals op een iMac: oceaan, zonsondergang, bos en
 * metal (zwart met rode gloed, past bij het logo).
 * Kiezen kan in het Bedieningspaneel of met
 * 'achtergrond zonsondergang' in tekst; 'bewaar'
 * zet de keuze op schijf. Eigen programma's kunnen
 * de achtergrond ook zetten, en krijgen deze les
 * een meegegeven woord: 'draai groet Alissa' vult
 * $1 in het programma. */
#define AANTAL_ACHTERGRONDEN 6
static int achtergrond_thema = 0;
static const char *const achtergrond_namen[] = {
    "oceaan", "zonsondergang", "bos", "metal",
    "regenboog", "nacht"
};
static const char *const achtergrond_titels[] = {
    "OCEAAN", "ZONSONDERGANG", "BOS", "METAL",
    "REGENBOOG", "NACHT"
};
static int achtergrond_zoek(const char *naam)
{
    for (int i = 0; i < AANTAL_ACHTERGRONDEN; i++)
        if (str_equal_ci(naam, achtergrond_namen[i]))
            return i;
    return -1;
}
static char gfx_chat_vraag[64];
static char gfx_chat_antwoord[160] =
    "Dag! Typ een vraag of klik op een woord hieronder.";
static int gfx_chat_grap = 0;
static int gfx_bevat_ci(const char *tekst, const char *woord)
{
    for (int i = 0; tekst[i]; i++) {
        int j = 0;
        while (woord[j] && tekst[i + j]) {
            char a = tekst[i + j], b = woord[j];
            if (a >= 'A' && a <= 'Z') a = (char)(a + 32);
            if (b >= 'A' && b <= 'Z') b = (char)(b + 32);
            if (a != b)
                break;
            j++;
        }
        if (!woord[j])
            return 1;
    }
    return 0;
}
/* Zoeken in alles (nieuwe reeks les 10 van 20): de
 * zoekfunctie zelf staat verderop, bij de bestanden,
 * omdat ze ook in mappen en bestanden kijkt. Ze geeft
 * het aantal resultaten en kopieert het eerste resultaat
 * naar 'eerste' (als dat niet leeg is). */
static int vind_resultaten(const char *term, char *eerste,
                           int max);
/* Begint de vraag met vind/zoek/zoeken? Dan is de rest
 * de zoekterm. Geeft 1 als het een zoekvraag is. */
static int gfx_zoekterm(const char *vraag, char *term, int max)
{
    static const char *woorden[] = { "vind", "zoeken", "zoek" };
    term[0] = '\0';
    for (int w = 0; w < 3; w++) {
        int i = 0;
        while (woorden[w][i] && vraag[i] &&
               klein(vraag[i]) == woorden[w][i])
            i++;
        if (woorden[w][i])
            continue;
        if (vraag[i] && vraag[i] != ' ')
            continue;
        const char *rest = vraag + i;
        while (*rest == ' ')
            rest++;
        int n = 0;
        while (rest[n] && n < max - 1) {
            term[n] = rest[n];
            n++;
        }
        term[n] = '\0';
        while (n > 0 && (term[n - 1] == ' ' ||
                         term[n - 1] == '?' ||
                         term[n - 1] == '.' ||
                         term[n - 1] == '!'))
            term[--n] = '\0';
        return 1;
    }
    return 0;
}
static char recent_namen[6][24];
static int aantal_recent;
static int aantal_meldingen;
static void gfx_chat_vraag_stel(const char *vraag)
{
    static const char *grapjes[] = {
        "Wat zegt een nul tegen een acht? Leuke riem!",
        "Waarom kunnen computers niet zwemmen? "
        "Ze zinken als een harde schijf.",
        "Ik vertelde de computer een grap over UDP. "
        "Het maakt niet uit of je hem ontvangt.",
        "Waarom was de programmeur verdrietig? "
        "Hij had te veel problemen."
    };
    struct rtc t;
    rtc_lees(&t);
    kopieer_tekst(gfx_chat_vraag, vraag, sizeof(gfx_chat_vraag));
    char *a = gfx_chat_antwoord;
    int n = 0;
    char zoekterm[32];
    if (gfx_zoekterm(vraag, zoekterm, sizeof(zoekterm))) {
        if (!zoekterm[0]) {
            n = voeg_toe(a, n, "Wat moet ik zoeken? Typ "
                               "bijvoorbeeld: vind melk. "
                               "Ik kijk in alles wat ge "
                               "genoteerd hebt.");
        } else {
            char eerste[64];
            int aantal = vind_resultaten(zoekterm, eerste,
                                         sizeof(eerste));
            if (!aantal) {
                n = voeg_toe(a, n, "Niets gevonden voor ");
                n = voeg_toe(a, n, zoekterm);
                n = voeg_toe(a, n, ". Probeer een korter "
                                   "woord, bijvoorbeeld "
                                   "vind melk.");
            } else {
                n = voeg_toe(a, n, "Ik vond ");
                n = voeg_getal_toe(a, n, aantal);
                n = voeg_toe(a, n, aantal == 1 ?
                    " resultaat. Eerst: " :
                    " resultaten. Eerst: ");
                n = voeg_toe(a, n, eerste);
                n = voeg_toe(a, n, ". Alles: vind ");
                n = voeg_toe(a, n, zoekterm);
                n = voeg_toe(a, n, ".");
            }
        }
    } else if (gfx_bevat_ci(vraag, "tijd") ||
               gfx_bevat_ci(vraag, "uur") ||
        gfx_bevat_ci(vraag, "klok")) {
        n = voeg_toe(a, n, "Het is nu ");
        n = voeg_twee_toe(a, n, t.hour);
        n = voeg_toe(a, n, ":");
        n = voeg_twee_toe(a, n, t.min);
        n = voeg_toe(a, n, ":");
        n = voeg_twee_toe(a, n, t.sec);
        n = voeg_toe(a, n, ", ");
        n = voeg_toe(a, n, gebruikersnaam);
        n = voeg_toe(a, n, ".");
    } else if (gfx_bevat_ci(vraag, "herinnering")) {
        if (!aantal_herinneringen) {
            n = voeg_toe(a, n, "Ge hebt geen herinneringen. "
                               "Typ in tekst: herinnering "
                               "morgen planten water.");
        } else {
            int te_doen = herinnering_te_doen_aantal();
            if (te_doen > 0) {
                n = voeg_getal_toe(a, n, te_doen);
                n = voeg_toe(a, n, te_doen == 1 ?
                    " herinnering voor vandaag of te laat. "
                    "Eerst: " :
                    " herinneringen voor vandaag of te laat. "
                    "Eerst: ");
            } else {
                n = voeg_toe(a, n,
                             "Eerstvolgende herinnering: ");
            }
            n = voeg_toe(a, n, herinnering_teksten[0]);
            n = voeg_toe(a, n, " op ");
            n = voeg_toe(a, n, herinnering_datums[0]);
            if (te_doen == 0) {
                int verschil = herinnering_dagen_tot(0);
                if (verschil == 1) {
                    n = voeg_toe(a, n, " (morgen)");
                } else {
                    n = voeg_toe(a, n, " (over ");
                    n = voeg_getal_toe(a, n, verschil);
                    n = voeg_toe(a, n, " dagen)");
                }
            }
            n = voeg_toe(a, n, ".");
        }
    } else if (gfx_bevat_ci(vraag, "datum") ||
               gfx_bevat_ci(vraag, "vandaag")) {
        n = voeg_toe(a, n, "Vandaag is het ");
        if (t.month >= 1 && t.month <= 12) {
            n = voeg_toe(a, n,
                         weekdagen[weekdag(t.year, t.month, t.day)]);
            n = voeg_toe(a, n, " ");
            n = voeg_getal_toe(a, n, t.day);
            n = voeg_toe(a, n, " ");
            n = voeg_toe(a, n, maanden[t.month - 1]);
            n = voeg_toe(a, n, " ");
            n = voeg_getal_toe(a, n, t.year);
        }
        n = voeg_toe(a, n, ".");
    } else if (gfx_bevat_ci(vraag, "taak") ||
               gfx_bevat_ci(vraag, "taken")) {
        int open = 0, klaar = 0;
        const char *eerste = 0;
        for (int i = 0; i < aantal_taken; i++) {
            if (taken_klaar[i])
                klaar++;
            else {
                open++;
                if (!eerste)
                    eerste = taken_lijst[i];
            }
        }
        n = voeg_toe(a, n, "Ge hebt ");
        n = voeg_getal_toe(a, n, open);
        n = voeg_toe(a, n, open == 1 ? " taak open en "
                                     : " taken open en ");
        n = voeg_getal_toe(a, n, klaar);
        n = voeg_toe(a, n, " klaar.");
        if (eerste) {
            n = voeg_toe(a, n, " Eerst: ");
            n = voeg_toe(a, n, eerste);
            n = voeg_toe(a, n, ".");
        }
    } else if (gfx_bevat_ci(vraag, "agenda") ||
               gfx_bevat_ci(vraag, "afspraak")) {
        n = voeg_toe(a, n, "Er staan ");
        n = voeg_getal_toe(a, n, aantal_agenda);
        n = voeg_toe(a, n, aantal_agenda == 1
                               ? " afspraak in je agenda."
                               : " afspraken in je agenda.");
        if (aantal_agenda > 0) {
            n = voeg_toe(a, n, " Eerst: ");
            n = voeg_toe(a, n, agenda_lijst[0]);
            n = voeg_toe(a, n, ".");
        }
    } else if (gfx_bevat_ci(vraag, "boodschap")) {
        int open = 0;
        for (int i = 0; i < aantal_boodschappen; i++)
            if (!boodschappen_gekocht[i])
                open++;
        n = voeg_toe(a, n, "Nog ");
        n = voeg_getal_toe(a, n, open);
        n = voeg_toe(a, n, open == 1 ? " boodschap te kopen."
                                     : " boodschappen te kopen.");
    } else if (gfx_bevat_ci(vraag, "notitie")) {
        if (heeft_notitie) {
            n = voeg_toe(a, n, "Je notitie: ");
            n = voeg_toe(a, n, notitie_tekst);
        } else {
            n = voeg_toe(a, n, "Ge hebt nog geen notitie. "
                               "Klik op NOTITIES om er een te typen.");
        }
    } else if (gfx_bevat_ci(vraag, "gewicht") ||
               gfx_bevat_ci(vraag, "kilo")) {
        if (aantal_gewichten == 0) {
            n = voeg_toe(a, n, "Nog geen gewicht genoteerd. "
                               "Typ in tekst: gewicht 91,1. "
                               "Grafiek zien? Typ grafiek.");
        } else {
            int laatste = gewichten[aantal_gewichten - 1];
            n = voeg_toe(a, n, "Laatste meting: ");
            n = voeg_getal_toe(a, n, laatste / 10);
            n = voeg_toe(a, n, ",");
            n = voeg_getal_toe(a, n, laatste % 10);
            n = voeg_toe(a, n, " kg. ");
            if (laatste > GEWICHT_DOEL) {
                int nog = laatste - GEWICHT_DOEL;
                n = voeg_toe(a, n, "Nog ");
                n = voeg_getal_toe(a, n, nog / 10);
                n = voeg_toe(a, n, ",");
                n = voeg_getal_toe(a, n, nog % 10);
                n = voeg_toe(a, n, " kg tot 85,0 kg.");
            } else {
                n = voeg_toe(a, n, "Doel bereikt, knap!");
            }
        }
    } else if (gfx_bevat_ci(vraag, "bloeddruk") ||
               gfx_bevat_ci(vraag, "druk")) {
        if (!aantal_bloeddruk) {
            n = voeg_toe(a, n, "Nog geen bloeddruk "
                               "genoteerd. Typ in tekst: "
                               "bloeddruk 131 79 76.");
        } else {
            int begin = aantal_bloeddruk > 7 ?
                        aantal_bloeddruk - 7 : 0;
            int boven, onder, pols;
            bloeddruk_gemiddelde(begin, &boven, &onder,
                                 &pols);
            int laatste = aantal_bloeddruk - 1;
            n = voeg_toe(a, n, "Laatste bloeddruk: ");
            n = voeg_getal_toe(a, n, bd_boven[laatste]);
            n = voeg_toe(a, n, "/");
            n = voeg_getal_toe(a, n, bd_onder[laatste]);
            if (bd_pols[laatste]) {
                n = voeg_toe(a, n, ", pols ");
                n = voeg_getal_toe(a, n, bd_pols[laatste]);
            }
            n = voeg_toe(a, n, ". Gemiddeld ");
            n = voeg_getal_toe(a, n, boven);
            n = voeg_toe(a, n, "/");
            n = voeg_getal_toe(a, n, onder);
            if (pols) {
                n = voeg_toe(a, n, ", pols ");
                n = voeg_getal_toe(a, n, pols);
            }
            n = voeg_toe(a, n, ".");
        }
    } else if (gfx_bevat_ci(vraag, "slaap") ||
               gfx_bevat_ci(vraag, "geslapen") ||
               gfx_bevat_ci(vraag, "moe")) {
        if (!aantal_slaapdagen) {
            n = voeg_toe(a, n, "Nog geen slaap genoteerd. "
                               "Typ in tekst: slaap 23u30 7u00.");
        } else {
            int laatste = slaap_minuten[aantal_slaapdagen - 1];
            int gemiddeld = slaap_gemiddelde();
            n = voeg_toe(a, n, "Laatste nacht ");
            n = voeg_getal_toe(a, n, laatste / 60);
            n = voeg_toe(a, n, " uur");
            if (laatste % 60) {
                n = voeg_toe(a, n, " ");
                n = voeg_getal_toe(a, n, laatste % 60);
                n = voeg_toe(a, n, " min");
            }
            n = voeg_toe(a, n, " geslapen. Gemiddeld ");
            n = voeg_getal_toe(a, n, gemiddeld / 60);
            n = voeg_toe(a, n, " uur");
            if (gemiddeld % 60) {
                n = voeg_toe(a, n, " ");
                n = voeg_getal_toe(a, n, gemiddeld % 60);
                n = voeg_toe(a, n, " min");
            }
            n = voeg_toe(a, n, " per nacht, doel 8 uur.");
        }
    } else if (gfx_bevat_ci(vraag, "water") ||
               gfx_bevat_ci(vraag, "drink") ||
               gfx_bevat_ci(vraag, "dorst")) {
        int glazen = water_vandaag();
        n = voeg_toe(a, n, "Vandaag ");
        n = voeg_getal_toe(a, n, glazen);
        n = voeg_toe(a, n, " van 8 glazen water (");
        n = voeg_getal_toe(a, n, glazen * 250);
        n = voeg_toe(a, n, " ml)");
        if (glazen < WATER_DOEL) {
            n = voeg_toe(a, n, ", nog ");
            n = voeg_getal_toe(a, n, WATER_DOEL - glazen);
            n = voeg_toe(a, n, " te gaan. Typ drink "
                               "in tekst voor een glas.");
        } else {
            n = voeg_toe(a, n, ". Doel bereikt, knap!");
        }
    } else if (gfx_bevat_ci(vraag, "plant")) {
        int geleden = planten_dagen_geleden();
        if (geleden < 0) {
            n = voeg_toe(a, n, "Nog geen plantendag genoteerd. "
                               "Typ in tekst: plant water.");
        } else if (geleden == 0) {
            n = voeg_toe(a, n, "Je planten kregen vandaag "
                               "water. Goed bezig!");
        } else if (geleden == 1) {
            n = voeg_toe(a, n, "Je planten kregen gisteren "
                               "water.");
        } else {
            n = voeg_toe(a, n, "Je planten kregen ");
            n = voeg_getal_toe(a, n, geleden);
            n = voeg_toe(a, n, " dagen geleden water");
            if (geleden >= PLANTEN_RICHTLIJN)
                n = voeg_toe(a, n, ". Tijd om te controleren "
                                   "of ze water nodig hebben.");
            else
                n = voeg_toe(a, n, ".");
        }
    } else if (gfx_bevat_ci(vraag, "stappen") ||
               gfx_bevat_ci(vraag, "wandelen")) {
        int st = stappen_vandaag();
        n = voeg_toe(a, n, "Vandaag ");
        n = voeg_getal_toe(a, n, st);
        n = voeg_toe(a, n, " van ");
        n = voeg_getal_toe(a, n, STAPPEN_DOEL);
        n = voeg_toe(a, n, " stappen");
        if (st >= STAPPEN_DOEL)
            n = voeg_toe(a, n, ". Dagdoel bereikt, knap!");
        else {
            n = voeg_toe(a, n, ", nog ");
            n = voeg_getal_toe(a, n, STAPPEN_DOEL - st);
            n = voeg_toe(a, n, " te gaan. Typ stappen 6500 "
                               "in tekst om te noteren.");
        }
    } else if (gfx_bevat_ci(vraag, "sport") ||
               gfx_bevat_ci(vraag, "roei") ||
               gfx_bevat_ci(vraag, "beweging")) {
        int week = sport_week_totaal();
        n = voeg_toe(a, n, "Vandaag ");
        n = voeg_getal_toe(a, n, sport_vandaag());
        n = voeg_toe(a, n, " min sport, laatste 7 dagen ");
        n = voeg_getal_toe(a, n, week);
        n = voeg_toe(a, n, " van ");
        n = voeg_getal_toe(a, n, SPORT_WEEKDOEL);
        n = voeg_toe(a, n, " min");
        if (week >= SPORT_WEEKDOEL)
            n = voeg_toe(a, n, ". Weekdoel bereikt, knap!");
        else {
            n = voeg_toe(a, n, ", nog ");
            n = voeg_getal_toe(a, n, SPORT_WEEKDOEL - week);
            n = voeg_toe(a, n, " min te gaan. Typ sport 20 "
                               "roeien in tekst om te noteren.");
        }
    } else if (gfx_bevat_ci(vraag, "aquarium") ||
               gfx_bevat_ci(vraag, "vissen") ||
               gfx_bevat_ci(vraag, "watertemperatuur")) {
        if (!aantal_aquarium) {
            n = voeg_toe(a, n, "Nog geen aquariummeting. "
                               "Typ in tekst: aquarium 23,1.");
        } else {
            int laatste =
                aquarium_tienden[aantal_aquarium - 1];
            n = voeg_toe(a, n, "Je aquarium was laatst ");
            n = voeg_getal_toe(a, n, laatste / 10);
            n = voeg_toe(a, n, ",");
            n = voeg_getal_toe(a, n, laatste % 10);
            n = voeg_toe(a, n, " graden. Gemiddeld ");
            int gemiddeld = aquarium_gemiddelde();
            n = voeg_getal_toe(a, n, gemiddeld / 10);
            n = voeg_toe(a, n, ",");
            n = voeg_getal_toe(a, n, gemiddeld % 10);
            n = voeg_toe(a, n, " graden, richtlijn rond 23,0.");
        }
    } else if (gfx_bevat_ci(vraag, "routine")) {
        int klaar = routine_klaar_aantal();
        n = voeg_toe(a, n, "Routine vandaag: ");
        n = voeg_getal_toe(a, n, klaar);
        n = voeg_toe(a, n, " van 6 klaar");
        if (klaar == ROUTINE_AANTAL) {
            n = voeg_toe(a, n, ". Hele routine gedaan, knap!");
        } else {
            n = voeg_toe(a, n, ". Typ routine in tekst "
                               "om af te vinken.");
        }
    } else if (gfx_bevat_ci(vraag, "hoeken") ||
               gfx_bevat_ci(vraag, "schaduw") ||
               gfx_bevat_ci(vraag, "cursor") ||
               gfx_bevat_ci(vraag, "begroeting") ||
               gfx_bevat_ci(vraag, "dock") ||
               gfx_bevat_ci(vraag, "vensterrand") ||
               gfx_bevat_ci(vraag, "patroon") ||
               gfx_bevat_ci(vraag, "kaarttitel") ||
               gfx_bevat_ci(vraag, "dockrand") ||
               gfx_bevat_ci(vraag, "menulogo") ||
               gfx_bevat_ci(vraag, "icoonvorm")) {
        n = voeg_toe(a, n, "Uiterlijk: hoeken scherp, "
                           "vensterrand dik, patroon "
                           "stippen, kaarttitel uit, "
                           "dockrand accent, menulogo "
                           "uit, klokpil uit. Ook in "
                           "Werkplek, tab UITERLIJK.");
    } else if (gfx_bevat_ci(vraag, "startvolgorde") ||
               gfx_bevat_ci(vraag, "debugcode")) {
        n = voeg_toe(a, n, "startvolgorde ochtend feest "
                           "draait na opstarten. "
                           "debugcode tel toont elke stap.");
    } else if (gfx_bevat_ci(vraag, "thema") ||
               gfx_bevat_ci(vraag, "accent") ||
               gfx_bevat_ci(vraag, "donker") ||
               gfx_bevat_ci(vraag, "metal")) {
        n = voeg_toe(a, n, "Je thema is ");
        n = voeg_toe(a, n, thema_namen[thema_mode]);
        n = voeg_toe(a, n, " met accentkleur ");
        n = voeg_toe(a, n, accent_namen[accent_idx]);
        n = voeg_toe(a, n, ". Typ: thema donker, "
                           "thema metal, accent rood.");
    } else if (gfx_bevat_ci(vraag, "widget") ||
               gfx_bevat_ci(vraag, "werkplek")) {
        n = voeg_toe(a, n, "De widget rechtsboven "
                           "toont nu ");
        n = voeg_toe(a, n, widget_namen[widget_mode]);
        n = voeg_toe(a, n, ". Klik erop: Werkplek "
                           "met overzicht en logboek.");
    } else if (gfx_bevat_ci(vraag, "favoriet")) {
        n = voeg_toe(a, n, "Je hebt ");
        n = voeg_getal_toe(a, n, aantal_favoriet);
        n = voeg_toe(a, n, " favorieten. Typ: "
                           "favoriet ochtend.");
    } else if (gfx_bevat_ci(vraag, "bytecode") ||
               gfx_bevat_ci(vraag, "code") ||
               gfx_bevat_ci(vraag, "machineprogramma")) {
        n = voeg_toe(a, n, "maakcode tel maakt een "
                           "machineprogramma dat "
                           "Coldcore zelf draait, met "
                           "verdubbel, kwadraat, wortel, "
                           "telb, naarb en alsnul erbij. "
                           "Draaien: draaicode tel.");
    } else if (gfx_bevat_ci(vraag, "logboek")) {
        n = voeg_toe(a, n, "In het logboek staan ");
        n = voeg_getal_toe(a, n, aantal_log);
        n = voeg_toe(a, n, " gedraaide programma's. "
                           "Typ: logboek.");
    } else if (gfx_bevat_ci(vraag, "snelstart") ||
               gfx_bevat_ci(vraag, "later")) {
        n = voeg_toe(a, n, "snelstart 1 ochtend, "
                           "dan toets 1 in grafisch. "
                           "Later: later 10 ochtend.");
    } else if (gfx_bevat_ci(vraag, "achtergrond")) {
        n = voeg_toe(a, n, "Je achtergrond is nu ");
        n = voeg_toe(a, n,
                     achtergrond_namen[achtergrond_thema]);
        n = voeg_toe(a, n, ". Klik op de datum en "
                           "klok rechts boven en dan op "
                           "ACHTERGROND voor de volgende: "
                           "oceaan, zonsondergang, bos, "
                           "metal, regenboog of nacht. "
                           "In tekst kan het ook: "
                           "achtergrond metal.");
    } else if (gfx_bevat_ci(vraag, "centrum") ||
               gfx_bevat_ci(vraag, "bediening")) {
        n = voeg_toe(a, n, "Klik op de datum en klok "
                           "rechts boven: dan opent het "
                           "Bedieningspaneel met kleur, "
                           "muziek, grapjes, stem en "
                           "achtergrond als schakelaars "
                           "en programma's "
                           "om meteen te starten. In "
                           "tekst kan het ook: centrum.");
    } else if (gfx_bevat_ci(vraag, "venster") ||
               gfx_bevat_ci(vraag, "groot")) {
        n = voeg_toe(a, n, "Klik de groene knop "
                           "links boven in een "
                           "programma-venster: dan wordt "
                           "het groot, bijna het hele "
                           "bureaublad. Nog eens klikken "
                           "maakt het weer klein. In "
                           "tekst kan het ook: groot "
                           "reken start Reken meteen "
                           "groot.");
    } else if (gfx_bevat_ci(vraag, "icoon")) {
        n = voeg_toe(a, n, "Icoonkleur kiezen kan in "
                           "tekst: icoon ochtend rood. "
                           "Kleuren: rood, oranje, geel, "
                           "groen, blauw, paars, roze "
                           "en zwart. Je ziet het in "
                           "Launchpad, Mijn programma's "
                           "en bij je snelkoppeling. "
                           "Bewaar zet het op schijf.");
    } else if (gfx_bevat_ci(vraag, "opstart")) {
        n = voeg_toe(a, n, "Opstartprogramma: typ "
                           "opstart ochtend en dat eigen "
                           "programma draait meteen na "
                           "het opstarten. Opstart wis "
                           "zet het weer uit. Bewaar "
                           "zet het op schijf.");
    } else if (gfx_bevat_ci(vraag, "melding")) {
        n = voeg_toe(a, n, "Je hebt ");
        n = voeg_getal_toe(a, n, aantal_meldingen);
        n = voeg_toe(a, n, aantal_meldingen == 1
                           ? " melding. " : " meldingen. ");
        n = voeg_toe(a, n, "Typ meldingen voor het "
                           "meldingencentrum met het "
                           "echte logo.");
    } else if (gfx_bevat_ci(vraag, "recent") ||
               gfx_bevat_ci(vraag, "laatst")) {
        if (!aantal_recent) {
            n = voeg_toe(a, n, "Nog geen recente "
                               "programma's. Start er "
                               "een via PROGRAMMA'S in "
                               "de menubalk.");
        } else {
            n = voeg_toe(a, n, "Laatst gebruikt: ");
            n = voeg_toe(a, n, recent_namen[0]);
            n = voeg_toe(a, n, ". In Launchpad klik "
                               "je op RECENT om ze "
                               "allemaal te zien.");
        }
    } else if (gfx_bevat_ci(vraag, "launchpad") ||
               gfx_bevat_ci(vraag, "categorie")) {
        n = voeg_toe(a, n, "Klik PROGRAMMA'S in de "
                           "menubalk: Launchpad toont "
                           "ingebouwde en je eigen "
                           "programma's. Typ om te "
                           "zoeken en klik ALLES, MIJN, "
                           "DRAAIT of RECENT.");
    } else if (gfx_bevat_ci(vraag, "vast") ||
               gfx_bevat_ci(vraag, "snelkoppeling")) {
        int zichtbaar = 0;
        for (int i = 0; i < MAX_VAST; i++)
            if (vast_zichtbaar(i))
                zichtbaar++;
        n = voeg_toe(a, n, "Je hebt ");
        n = voeg_getal_toe(a, n, zichtbaar);
        n = voeg_toe(a, n, zichtbaar == 1
                           ? " snelkoppeling"
                           : " snelkoppelingen");
        n = voeg_toe(a, n, " linksboven op je bureaublad. "
                           "Klik er een aan en het programma "
                           "draait meteen. Vastzetten kan in "
                           "tekst: vast ochtend. Weghalen: "
                           "vast wis ochtend.");
    } else if (gfx_bevat_ci(vraag, "studio") ||
               gfx_bevat_ci(vraag, "variabele") ||
               gfx_bevat_ci(vraag, "herhaal") ||
               gfx_bevat_ci(vraag, "als") ||
               gfx_bevat_ci(vraag, "keuze") ||
               gfx_bevat_ci(vraag, "rekenen") ||
               gfx_bevat_ci(vraag, "groter") ||
               gfx_bevat_ci(vraag, "vraag") ||
               gfx_bevat_ci(vraag, "zolang") ||
               gfx_bevat_ci(vraag, "elkaar")) {
        n = voeg_toe(a, n, "Klik STUDIO in de "
                           "menubalk: daar zie je je "
                           "programma regel voor regel. "
                           "Nieuw: zet naam = Geert, "
                           "dan zeg Hallo $naam, en "
                           "herhaal 3 zeg Hoera en "
                           "als $1 = ja zeg Goed; "
                           "anders zeg Jammer. Rekenen "
                           "kan ook: zet score = 5 + 3 "
                           "en als $score > 5 zeg Goed. Vragen "
                           "kan ook: vraag naam Hoe heet je? "
                           "Doorgaan kan met zolang $score < 3 "
                           "zet score = $score + 1. En "
                           "programma's draaien elkaar: "
                           "draai groet in een programma. "
                           "In tekst kan het ook: studio.");
    } else if (gfx_bevat_ci(vraag, "bibliotheek") ||
               gfx_bevat_ci(vraag, "mijn apps") ||
               gfx_bevat_ci(vraag, "mijn programma")) {
        int aantal = gfx_eigen_aantal();
        n = voeg_toe(a, n, "Klik MIJN APPS in de "
                           "menubalk: daar staan je "
                           "eigen programma's als "
                           "kaarten. Je hebt er nu ");
        n = voeg_getal_toe(a, n, aantal);
        n = voeg_toe(a, n, ". DRAAI voert er een uit, "
                           "WIS haalt het weg. In tekst "
                           "kan het ook: bibliotheek.");
    } else if (gfx_bevat_ci(vraag, "winkel") ||
               gfx_bevat_ci(vraag, "installeer")) {
        int aantal = gfx_winkel_aantal_geinstalleerd();
        n = voeg_toe(a, n, "Klik WINKEL in de menubalk: "
                           "daar installeer je programma's "
                           "zoals ochtend en gezondheid. Er "
                           "zijn er nu ");
        n = voeg_getal_toe(a, n, aantal);
        n = voeg_toe(a, n, " geinstalleerd. Draaien kan "
                           "met de knop DRAAI of in tekst: "
                           "draai ochtend.");
    } else if (gfx_bevat_ci(vraag, "monitor") ||
               gfx_bevat_ci(vraag, "activiteit") ||
               gfx_bevat_ci(vraag, "taakbeheer")) {
        int aantal = gfx_aantal_draait();
        n = voeg_toe(a, n, "Er ");
        n = voeg_toe(a, n, aantal == 1 ? "draait " : "draaien ");
        n = voeg_getal_toe(a, n, aantal);
        n = voeg_toe(a, n, aantal == 1
                           ? " programma. Klik MONITOR in "
                             "de menubalk om te wisselen "
                             "of te stoppen."
                           : " programma's. Klik MONITOR "
                             "in de menubalk om te "
                             "wisselen of te stoppen.");
    } else if (gfx_bevat_ci(vraag, "spotlight") ||
               gfx_bevat_ci(vraag, "eigen programma")) {
        n = voeg_toe(a, n, "Klik ZOEK in de menubalk: "
                           "Spotlight zoekt programma's. "
                           "Eigen programma maken kan in "
                           "tekst: maak programma ochtend "
                           "zeg Hallo; vandaag. Daarna: "
                           "draai ochtend.");
    } else if (gfx_bevat_ci(vraag, "kosten") ||
               gfx_bevat_ci(vraag, "abonnement")) {
        if (!aantal_kosten) {
            n = voeg_toe(a, n, "Nog geen maandkosten "
                               "genoteerd. Typ in tekst: "
                               "kost internet 49,99.");
        } else {
            char maand_tekst[24], jaar_tekst[24];
            aandelen_euro_tekst(maand_tekst,
                                kosten_maand_totaal());
            aandelen_euro_tekst(jaar_tekst,
                                kosten_jaar_totaal());
            n = voeg_toe(a, n, "Je vaste kosten zijn ");
            n = voeg_toe(a, n, maand_tekst);
            n = voeg_toe(a, n, " euro per maand (");
            n = voeg_toe(a, n, jaar_tekst);
            n = voeg_toe(a, n, " euro per jaar). Typ "
                               "kosten in tekst voor "
                               "de lijst.");
        }
    } else if (gfx_bevat_ci(vraag, "dividend") ||
               gfx_bevat_ci(vraag, "aandeel")) {
        if (!aantal_aandelen) {
            n = voeg_toe(a, n, "Nog geen aandelen "
                               "genoteerd. Typ in tekst: "
                               "aandeel proximus 5862 0,30.");
        } else {
            char bruto_tekst[24], netto_tekst[24];
            char maand_tekst[24];
            int bruto = aandelen_bruto_totaal();
            int netto = aandelen_netto(bruto);
            aandelen_euro_tekst(bruto_tekst, bruto);
            aandelen_euro_tekst(netto_tekst, netto);
            aandelen_euro_tekst(maand_tekst,
                                (netto + 6) / 12);
            n = voeg_toe(a, n, "Je verwacht netto ");
            n = voeg_toe(a, n, netto_tekst);
            n = voeg_toe(a, n, " euro dividend per jaar "
                               "(bruto ");
            n = voeg_toe(a, n, bruto_tekst);
            n = voeg_toe(a, n, " euro, na 30% belasting). "
                               "Gemiddeld ");
            n = voeg_toe(a, n, maand_tekst);
            n = voeg_toe(a, n, " euro per maand. Typ "
                               "aandelen in tekst voor "
                               "de lijst.");
        }
    } else if (gfx_bevat_ci(vraag, "week")) {
        n = voeg_toe(a, n, "Typ week in tekst voor je "
                           "laatste 7 dagen: calorieen en "
                           "gewicht naast elkaar.");
    } else if (gfx_bevat_ci(vraag, "dagoverzicht") ||
               gfx_bevat_ci(vraag, "vandaag")) {
        int open_taken = 0;
        for (int i = 0; i < aantal_taken; i++)
            if (!taken_klaar[i]) open_taken++;
        int kcal = calorie_totaal_vandaag();
        n = voeg_toe(a, n, "Vandaag: ");
        n = voeg_getal_toe(a, n, kcal);
        n = voeg_toe(a, n, " van 1400 kcal, ");
        n = voeg_getal_toe(a, n, open_taken);
        n = voeg_toe(a, n, open_taken == 1 ? " taak open, "
                                           : " taken open, ");
        n = voeg_getal_toe(a, n, aantal_agenda);
        n = voeg_toe(a, n, aantal_agenda == 1
                               ? " afspraak. Typ dagoverzicht "
                                 "in tekst voor alles."
                               : " afspraken. Typ dagoverzicht "
                                 "in tekst voor alles.");
    } else if (gfx_bevat_ci(vraag, "calorie") ||
               gfx_bevat_ci(vraag, "kcal")) {
        int totaal = calorie_totaal_vandaag();
        n = voeg_toe(a, n, "Vandaag ");
        n = voeg_getal_toe(a, n, totaal);
        n = voeg_toe(a, n, " van 1400 kcal");
        if (totaal < CALORIE_BUDGET) {
            n = voeg_toe(a, n, ", nog ");
            n = voeg_getal_toe(a, n, CALORIE_BUDGET - totaal);
            n = voeg_toe(a, n, " over.");
        } else if (totaal == CALORIE_BUDGET) {
            n = voeg_toe(a, n, ". Precies op je budget!");
        } else {
            n = voeg_toe(a, n, ", ");
            n = voeg_getal_toe(a, n, totaal - CALORIE_BUDGET);
            n = voeg_toe(a, n, " over je budget.");
        }
    } else if (gfx_bevat_ci(vraag, "grap")) {
        n = voeg_toe(a, n, grapjes[gfx_chat_grap]);
        gfx_chat_grap = (gfx_chat_grap + 1) % 4;
    } else if (gfx_bevat_ci(vraag, "muziek") ||
               gfx_bevat_ci(vraag, "liedje")) {
        n = voeg_toe(a, n, "Klik op MUZIEK in het dock, "
                           "dan speel ik een liedje voor je.");
    } else if (gfx_bevat_ci(vraag, "coldmania") ||
               gfx_bevat_ci(vraag, "site")) {
        n = voeg_toe(a, n, "Je site is coldmania.be. "
                           "Typ veilig coldmania.be in tekst.");
    } else if (gfx_bevat_ci(vraag, "weer")) {
        n = voeg_toe(a, n, "Een weerbericht kan ik nog niet, "
                           "eerlijk. Daarvoor moet ik eerst "
                           "echt internet leren.");
    } else if (gfx_bevat_ci(vraag, "wie ben") ||
               gfx_bevat_ci(vraag, "naam")) {
        n = voeg_toe(a, n, "Ik ben Alissa, je assistent in "
                           "Geert. Coldcore is mijn hart.");
    } else if (gfx_bevat_ci(vraag, "dank")) {
        n = voeg_toe(a, n, "Graag gedaan, ");
        n = voeg_toe(a, n, gebruikersnaam);
        n = voeg_toe(a, n, "!");
    } else if (gfx_bevat_ci(vraag, "help") ||
               gfx_bevat_ci(vraag, "wat kan")) {
        n = voeg_toe(a, n, "Vraag mij naar tijd, "
                           "herinneringen, vandaag, week, water, slaap, routine, planten, sport, stappen, taken, agenda, gewicht, calorieen of een grap. Vind melk zoekt; pijltje omhoog herhaalt.");
    } else if (gfx_bevat_ci(vraag, "hallo") ||
               gfx_bevat_ci(vraag, "dag") ||
               gfx_bevat_ci(vraag, "hey")) {
        n = voeg_toe(a, n, "Dag ");
        n = voeg_toe(a, n, gebruikersnaam);
        n = voeg_toe(a, n, "! Plezant dat ge er zijt. "
                           "Waarmee kan ik helpen?");
    } else {
        n = voeg_toe(a, n, "Dat leer ik nog, ");
        n = voeg_toe(a, n, gebruikersnaam);
        n = voeg_toe(a, n, ". Vraag mij naar tijd, taken "
                           "of een grap.");
    }
    a[n] = '\0';
}
static const char *gfx_start_app = 0;
/* Programma's starten (nieuwe reeks les 16 van 20):
 * een Launchpad zoals op een iMac met alle programma's
 * als grote iconen. Klikken start het programma in
 * zijn eigen venster; in tekst kan het ook met
 * 'programma's' (overzicht) en 'start reken'. Zo leert
 * Geert programma's draaien: eerst de ingebouwde
 * programma's netjes starten, later losse programma's. */
static int gfx_launchpad = 0;
static const char *const gfx_programmas[] = {
    "KALENDER", "BROWSER", "NOTITIES", "TAKEN",
    "BOODSCHAPPEN", "MUZIEK", "SPEL", "BESTANDEN",
    "COLDMANIA", "REKEN", "TEKEN", "HELP",
    "KLOK", "ALISSA", "GEWICHT", "INSTELLINGEN"
};
static const u32 gfx_programma_kleuren[] = {
    0x00e04040, 0x0040a0e0, 0x00e0c040, 0x0040c060,
    0x00e08030, 0x00a060e0, 0x004060e0, 0x0040b0c0,
    0x00f2f2f5, 0x00208040, 0x00e040a0, 0x00808088,
    0x001c1c22, 0x00d05090, 0x0030b060, 0x00606878
};
#define AANTAL_PROGRAMMAS 16
/* Naam (ook klein of als bijnaam) -> programma, of 0 */
static const char *gfx_programma_zoek(const char *naam)
{
    for (int i = 0; i < AANTAL_PROGRAMMAS; i++)
        if (str_equal_ci(naam, gfx_programmas[i]))
            return gfx_programmas[i];
    if (str_equal_ci(naam, "agenda")) return "KALENDER";
    if (str_equal_ci(naam, "notitie")) return "NOTITIES";
    if (str_equal_ci(naam, "taak")) return "TAKEN";
    if (str_equal_ci(naam, "boodsch")) return "BOODSCHAPPEN";
    if (str_equal_ci(naam, "bestand")) return "BESTANDEN";
    if (str_equal_ci(naam, "rekenmachine")) return "REKEN";
    if (str_equal_ci(naam, "chat")) return "ALISSA";
    if (str_equal_ci(naam, "grafiek")) return "GEWICHT";
    return 0;
}
/* Mission Control (nieuwe reeks les 17 van 20):
 * programma's blijven draaien als je hun venster
 * minimaliseert met de gele stoplichtknop. In het
 * dock zie je een helder stipje onder draaiende
 * programma's, in het Launchpad een DRAAIT-badge en
 * in Mission Control (MISSIE in de menubalk of typ
 * 'missie') staan alle draaiende programma's als
 * vensters naast elkaar: klik om te wisselen. De
 * rode knop stopt een programma echt. In tekst:
 * 'draait' toont de lijst en 'stop reken' stopt er
 * een. Zo leert Geert programma's draaien en
 * beheren, zoals op een iMac. */
static int gfx_draait[AANTAL_PROGRAMMAS];
static int gfx_missie = 0;
/* Activiteitenmonitor (nieuwe reeks les 19 van 20):
 * klik MONITOR in de menubalk (of typ 'monitor') en
 * je ziet in een mooi frosted venster welke
 * programma's draaien, hoe vaak ze deze sessie
 * gestart zijn en welke eigen programma's er zijn.
 * Klik een rij om te wisselen, STOP om er een te
 * stoppen, of STOP ALLES. Geen verzonnen CPU- of
 * geheugencijfers: alleen echte gegevens van Geert. */
static int gfx_monitor = 0;
static int gfx_start_aantal[AANTAL_PROGRAMMAS];
/* Programmawinkel (nieuwe reeks les 20 van 20):
 * klik WINKEL in de menubalk (of typ 'winkel') en
 * er komt een mooie winkel zoals op een iMac over
 * het bureaublad, met kaarten om programma's te
 * installeren, te draaien en te verwijderen.
 * Installeren zet een echt eigen programma neer
 * (bestand met .programma erachter, zoals les 18),
 * dus Spotlight vindt het, 'draai ochtend' voert
 * het uit en 'bewaar' zet het op schijf. In tekst
 * kan het ook: 'winkel lijst', 'installeer
 * ochtend' en 'verwijder ochtend'. Eerlijk: dit
 * zijn programma's van commando's die Alissa
 * uitvoert, nog geen losse machinecode uit een
 * echte App Store. */
#define AANTAL_WINKEL 6
static int gfx_winkel = 0;
static char gfx_winkel_melding[64];
/* Mijn programma's / bibliotheek (nieuwe reeks les 1
 * van 10): klik MIJN APPS in de menubalk (of typ
 * 'bibliotheek' of 'mijnapps') en al je eigen en
 * geinstalleerde programma's staan als mooie kaarten
 * bij elkaar, zoals in Launchpad op een iMac, maar
 * dan alleen die van jou. DRAAI voert het programma
 * uit in tekst, WIS haalt het weg en als er nog niks
 * is wijst Alissa je naar de Programmawinkel.
 * Eerlijk: nog steeds reeksen commando's die Alissa
 * uitvoert, geen losse machinecode. */
static int gfx_bibliotheek = 0;
static char gfx_bibliotheek_melding[64];
/* Alissa Studio (nieuwe reeks les 2 van 10): klik
 * STUDIO in de menubalk (of typ 'studio', of klik een
 * kaart in Mijn programma's) en je programma staat
 * regel voor regel in een donker codevenster, zoals
 * op een iMac. Links kies je een programma, DRAAI
 * voert het uit in tekst en VOORBEELD maakt het
 * programma 'groet' met de nieuwe stappen:
 * variabelen (zet naam = Geert, zeg Hallo $naam)
 * en herhalen (herhaal 3 zeg Hoera). Eerlijk: nog
 * steeds commando's die Alissa uitvoert, geen losse
 * machinecode. */
static int gfx_studio = 0;
static int gfx_studio_keuze = 0;
static char gfx_studio_melding[64];
/* Bedieningspaneel (nieuwe reeks les 4 van 10):
 * klik op de datum/klok rechts in de menubalk
 * (of typ 'centrum') en er schuift een frosted
 * paneel over het bureaublad, zoals op een iMac:
 * kleur, muziek, grapjes en stem als schakelaars
 * en vier programma's om meteen te starten.
 * Zelfde instellingen als in de setup, dus
 * 'bewaar' neemt ze mee op schijf. */
static int gfx_centrum = 0;
static char gfx_centrum_melding[64];
/* Snelkoppelingen op het bureaublad (nieuwe reeks
 * les 1 van 10): met 'vast ochtend' zet je een eigen
 * programma linksboven op het grafische bureaublad,
 * zoals op een iMac. Klikken draait het meteen.
 * Maximaal vier; 'vast' toont de lijst, 'vast wis
 * ochtend' haalt er een weg en 'bewaar' zet de
 * snelkoppelingen mee op schijf. Eerlijk: het zijn
 * nog reeksen commando's die Alissa uitvoert, geen
 * losse machinecode. */
static char vast_namen[MAX_VAST][24];
static int aantal_vast = 0;
static int vast_eigen_bestaat(const char *naam)
{
    for (int i = 0; i < gfx_eigen_aantal(); i++) {
        char buf[24];
        const char *vol = gfx_eigen_naam(i);
        int lengte = str_len(vol);
        if (lengte > 10)
            lengte -= 10;               /* .programma eraf */
        int j = 0;
        while (j < lengte && j < 23) {
            buf[j] = vol[j];
            j++;
        }
        buf[j] = '\0';
        if (str_equal_ci(naam, buf))
            return 1;
    }
    return 0;
}
static int vast_index(const char *naam)
{
    for (int i = 0; i < aantal_vast; i++)
        if (str_equal_ci(naam, vast_namen[i]))
            return i;
    return -1;
}
/* Het nth zichtbare vastgezette programma dat nog
 * echt bestaat, of 0. Zo verdwijnt een snelkoppeling
 * netjes als het programma zelf gewist is. */
static const char *vast_zichtbaar(int nth)
{
    for (int i = 0; i < aantal_vast; i++) {
        if (!vast_eigen_bestaat(vast_namen[i]))
            continue;
        if (nth-- == 0)
            return vast_namen[i];
    }
    return 0;
}
/* Lessen 2-10 van 10, gebundeld: eigen programma's
 * in Launchpad, dock-vergroting, icoonkleur kiezen,
 * zoeken en categorieen in Launchpad, venster
 * plakken, opstartprogramma, meldingen en recente
 * programma's. Eerlijk: eigen programma's zijn nog
 * reeksen commando's die Alissa uitvoert, geen
 * losse machinecode. */
#define MAX_ICOON 12
static char icoon_namen[MAX_ICOON][24];
static int icoon_kleur_idx[MAX_ICOON];
static int aantal_icoon = 0;
static const char *const icoon_kleurnamen[8] = {
    "rood", "oranje", "geel", "groen",
    "blauw", "paars", "roze", "zwart"
};
static const u32 icoon_kleuren[8] = {
    0x00e04040, 0x00e08030, 0x00e0c040, 0x0030b060,
    0x0040a0e0, 0x007040c0, 0x00d05090, 0x001c1c22
};
static int icoon_index(const char *naam)
{
    for (int i = 0; i < aantal_icoon; i++)
        if (str_equal_ci(naam, icoon_namen[i]))
            return i;
    return -1;
}
static u32 icoon_kleur_voor(const char *naam, int fallback)
{
    int i = icoon_index(naam);
    if (i >= 0)
        return icoon_kleuren[icoon_kleur_idx[i] & 7];
    return icoon_kleuren[fallback & 7];
}
static char opstart_naam[24];
#define MAX_MELDINGEN 6
static char meldingen_lijst[MAX_MELDINGEN][64];
static int aantal_meldingen = 0;
static int gfx_meldingen = 0;
static void melding_voeg_toe(const char *tekst)
{
    if (aantal_meldingen > 0 &&
        str_equal_ci(meldingen_lijst[0], tekst))
        return;
    for (int i = MAX_MELDINGEN - 1; i > 0; i--)
        kopieer_tekst(meldingen_lijst[i],
                      meldingen_lijst[i - 1],
                      sizeof(meldingen_lijst[i]));
    kopieer_tekst(meldingen_lijst[0], tekst,
                  sizeof(meldingen_lijst[0]));
    if (aantal_meldingen < MAX_MELDINGEN)
        aantal_meldingen++;
}
#define MAX_RECENT 6
static char recent_namen[MAX_RECENT][24];
static int aantal_recent = 0;
static void recent_voeg_toe(const char *naam)
{
    if (!naam || !*naam)
        return;
    if (aantal_recent > 0 &&
        str_equal_ci(recent_namen[0], naam))
        return;
    int bestaand = -1;
    for (int i = 0; i < aantal_recent; i++)
        if (str_equal_ci(recent_namen[i], naam))
            bestaand = i;
    int einde = bestaand >= 0 ? bestaand
        : (aantal_recent < MAX_RECENT ? aantal_recent
                                      : MAX_RECENT - 1);
    for (int i = einde; i > 0; i--)
        kopieer_tekst(recent_namen[i], recent_namen[i - 1],
                      sizeof(recent_namen[i]));
    kopieer_tekst(recent_namen[0], naam,
                  sizeof(recent_namen[0]));
    if (bestaand < 0 && aantal_recent < MAX_RECENT)
        aantal_recent++;
}
static int gfx_dock_hover = -1;
static char gfx_launchpad_zoek[24];
static int gfx_launchpad_categorie = 0; /* 0 alles 1 mijn 2 draait 3 recent */

static const char *const winkel_namen[AANTAL_WINKEL] = {
    "ochtend", "avond", "gezondheid",
    "planten", "geld", "focus"
};
static const char *const winkel_titels[AANTAL_WINKEL] = {
    "OCHTEND", "AVOND", "GEZONDHEID",
    "PLANTEN", "GELD", "FOCUS"
};
static const char *const winkel_uitleg[AANTAL_WINKEL] = {
    "DAGOVERZICHT EN JE ROUTINE",
    "WEEK EN HERINNERINGEN",
    "GEWICHT, BLOEDDRUK, SLAAP",
    "PLANTEN EN AQUARIUM",
    "DIVIDEND EN MAANDKOSTEN",
    "TAKEN, AGENDA, BOODSCHAPPEN"
};
static const char *const winkel_regels[AANTAL_WINKEL] = {
    "zeg Goeiemorgen; vandaag; routine",
    "zeg Goedenavond; week; herinneringen",
    "gewichten; bloeddruk; slaap; stappen",
    "planten; aquarium; herinneringen",
    "aandelen; kosten",
    "taken; agenda; boodschappen; vandaag"
};
static const u32 winkel_kleuren[AANTAL_WINKEL] = {
    0x00e8a020, 0x004060c0, 0x00e04060,
    0x0030b060, 0x00208040, 0x007040c0
};
static int gfx_laatste_programma = -1;
static int gfx_programma_index(const char *naam)
{
    const char *app = gfx_programma_zoek(naam);
    if (!app)
        return -1;
    for (int i = 0; i < AANTAL_PROGRAMMAS; i++)
        if (str_equal_ci(app, gfx_programmas[i]))
            return i;
    return -1;
}
static int gfx_aantal_draait(void)
{
    int n = 0;
    for (int i = 0; i < AANTAL_PROGRAMMAS; i++)
        if (gfx_draait[i])
            n++;
    return n;
}
/* Spotlight + eigen programma's (nieuwe reeks les 18
 * van 20): klik ZOEK in de menubalk (of typ
 * 'spotlight') en er komt een zoekvenster zoals op
 * een iMac over het bureaublad. Typ een stukje van
 * een naam, pijltje omhoog/omlaag kiest, Enter of
 * klikken start. Spotlight vindt de ingebouwde
 * programma's en je eigen programma's: bestanden met
 * .programma erachter, gemaakt met bijvoorbeeld
 * 'maak programma ochtend zeg Hallo; vandaag' en te
 * draaien met 'draai ochtend'. Zo leert Geert losse
 * programma's van schijf draaien: eerst reeksen
 * commando's, later echte machinecode. */
static int gfx_spotlight = 0;
static char gfx_spotlight_zoek[24];
static int gfx_spotlight_keuze = 0;
static char gfx_eigen_te_draaien[24];
static int gfx_spotlight_totaal(void)
{
    return AANTAL_PROGRAMMAS + gfx_eigen_aantal();
}
static const char *gfx_spotlight_naam(int slot, char *buf, int max)
{
    if (slot < AANTAL_PROGRAMMAS)
        return gfx_programmas[slot];
    const char *naam = gfx_eigen_naam(slot - AANTAL_PROGRAMMAS);
    int lengte = str_len(naam);
    if (lengte > 10)
        lengte -= 10;                   /* .programma eraf */
    int i = 0;
    while (i < lengte && i < max - 1) {
        buf[i] = naam[i];
        i++;
    }
    buf[i] = '\0';
    return buf;
}
static int gfx_spotlight_past(int slot)
{
    char buf[24];
    const char *naam = gfx_spotlight_naam(slot, buf, sizeof(buf));
    return gfx_bevat_ci(naam, gfx_spotlight_zoek);
}
static int gfx_spotlight_aantal(void)
{
    int aantal = 0;
    for (int i = 0; i < gfx_spotlight_totaal(); i++)
        if (gfx_spotlight_past(i))
            aantal++;
    return aantal;
}
static int gfx_spotlight_slot(int nth)
{
    for (int i = 0; i < gfx_spotlight_totaal(); i++)
        if (gfx_spotlight_past(i) && nth-- == 0)
            return i;
    return -1;
}
static int launchpad_past_builtin(int i)
{
    if (gfx_launchpad_categorie == 1)
        return 0;
    if (gfx_launchpad_categorie == 4 &&
        !is_favoriet(gfx_programmas[i]))
        return 0;
    if (gfx_launchpad_categorie == 2 && !gfx_draait[i])
        return 0;
    if (gfx_launchpad_categorie == 3) {
        int gevonden = 0;
        for (int r = 0; r < aantal_recent; r++)
            if (str_equal_ci(recent_namen[r],
                             gfx_programmas[i]))
                gevonden = 1;
        if (!gevonden)
            return 0;
    }
    return gfx_bevat_ci(gfx_programmas[i],
                        gfx_launchpad_zoek);
}
static int launchpad_past_eigen(int i, char *buf, int max)
{
    if (gfx_launchpad_categorie == 2)
        return 0;
    const char *naam = gfx_spotlight_naam(
        AANTAL_PROGRAMMAS + i, buf, max);
    if (gfx_launchpad_categorie == 4 &&
        !is_favoriet(naam))
        return 0;
    if (gfx_launchpad_categorie == 3) {
        int gevonden = 0;
        for (int r = 0; r < aantal_recent; r++)
            if (str_equal_ci(recent_namen[r], naam))
                gevonden = 1;
        if (!gevonden)
            return 0;
    }
    return gfx_bevat_ci(naam, gfx_launchpad_zoek);
}
static const int gfx_sin60[60] = {
    0, 105, 208, 309, 407, 500, 588, 669, 743, 809,
    866, 914, 951, 978, 995, 1000, 995, 978, 951, 914,
    866, 809, 743, 669, 588, 500, 407, 309, 208, 105,
    0, -105, -208, -309, -407, -500, -588, -669, -743, -809,
    -866, -914, -951, -978, -995, -1000, -995, -978, -951, -914,
    -866, -809, -743, -669, -588, -500, -407, -309, -208, -105,
};
static const int gfx_cos60[60] = {
    1000, 995, 978, 951, 914, 866, 809, 743, 669, 588,
    500, 407, 309, 208, 105, 0, -105, -208, -309, -407,
    -500, -588, -669, -743, -809, -866, -914, -951, -978, -995,
    -1000, -995, -978, -951, -914, -866, -809, -743, -669, -588,
    -500, -407, -309, -208, -105, 0, 105, 208, 309, 407,
    500, 588, 669, 743, 809, 866, 914, 951, 978, 995,
};
static int gfx_nu_seconden(void)
{
    struct rtc t;
    rtc_lees(&t);
    return t.hour * 3600 + t.min * 60 + t.sec;
}
static int gfx_stopwatch_seconden(void)
{
    int totaal = gfx_stopwatch_verstreken;
    if (gfx_stopwatch_loopt) {
        int verschil = gfx_nu_seconden() - gfx_stopwatch_start;
        if (verschil < 0)
            verschil += 86400;
        totaal += verschil;
    }
    return totaal;
}
static void gfx_reken_toets(char toets)
{
    if (toets >= '0' && toets <= '9') {
        if (gfx_reken_fout || gfx_reken_nieuw) {
            gfx_reken_waarde = toets - '0';
            gfx_reken_nieuw = 0;
            gfx_reken_fout = 0;
        } else if (gfx_reken_waarde < 100000000 &&
                   gfx_reken_waarde > -100000000) {
            gfx_reken_waarde = gfx_reken_waarde * 10 +
                               (toets - '0') *
                               (gfx_reken_waarde < 0 ? -1 : 1);
        }
        return;
    }
    if (toets == 'C' || toets == 'c') {
        gfx_reken_waarde = 0;
        gfx_reken_bewaard = 0;
        gfx_reken_op = 0;
        gfx_reken_nieuw = 1;
        gfx_reken_fout = 0;
        return;
    }
    if (toets == 'x' || toets == 'X')
        toets = '*';
    if (toets != '+' && toets != '-' && toets != '*' &&
        toets != '/' && toets != '=' && toets != '\n')
        return;
    if (gfx_reken_op && !gfx_reken_nieuw && !gfx_reken_fout) {
        int a = gfx_reken_bewaard, b = gfx_reken_waarde;
        if (gfx_reken_op == '+')
            gfx_reken_waarde = a + b;
        else if (gfx_reken_op == '-')
            gfx_reken_waarde = a - b;
        else if (gfx_reken_op == '*')
            gfx_reken_waarde = a * b;
        else if (b == 0)
            gfx_reken_fout = 1;
        else
            gfx_reken_waarde = a / b;
    }
    if (toets == '=' || toets == '\n') {
        gfx_reken_op = 0;
        gfx_reken_nieuw = 1;
    } else if (!gfx_reken_fout) {
        gfx_reken_bewaard = gfx_reken_waarde;
        gfx_reken_op = toets;
        gfx_reken_nieuw = 1;
    }
}
static void gfx_spel_nieuw(void)
{
    struct rtc t;
    rtc_lees(&t);
    gfx_spel_geheim =
        (t.sec * 7 + t.min * 3 + t.hour + gfx_spel_pogingen) % 10 + 1;
    gfx_spel_pogingen = 0;
    gfx_spel_laatste = 0;
    gfx_spel_feedback = 0;
}
#define VENSTER_W venster_w
#define VENSTER_H venster_h

static void gfx_onderbalk(const char *open_app)
{
    /* Zwevende pill in plaats van zwarte balk (les 15) */
    for (int rij = 0; rij < 40; rij++) {
        int r = 26 + rij / 3, g = 42 + rij / 2, b = 78 - rij / 3;
        gfx_vlak(0, 440 + rij, GFX_BREED, 1,
                 (u32)((r << 16) | (g << 8) | b));
    }
    gfx_rond_vlak(42, 443, 556, 34, 12, 0x00081018);
    gfx_rond_vlak(40, 441, 560, 34, 12, 0x00182844);
    if (gfx_werkplek) {
        gfx_tekst(320, 448, "WERKPLEK: OVERZICHT - PROGRAMMA'S - UITERLIJK - LOGBOEK", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "ESC OF KLIK BUITEN = TERUG NAAR BUREAUBLAD", 1, 0x0090a8c8);
    } else if (gfx_centrum) {
        gfx_tekst(320, 448, "BEDIENINGSPANEEL: KLIK EEN SCHAKELAAR OF PROGRAMMA", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "ESC OF KLIK BUITEN = TERUG NAAR BUREAUBLAD", 1, 0x0090a8c8);
    } else if (gfx_studio) {
        gfx_tekst(320, 448, "STUDIO: KLIK EEN PROGRAMMA - DRAAI VOERT UIT", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "ESC OF KLIK BUITEN = TERUG NAAR BUREAUBLAD", 1, 0x0090a8c8);
    } else if (gfx_bibliotheek) {
        gfx_tekst(320, 448, "MIJN PROGRAMMA'S: KLIK KAART = STUDIO", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "ESC OF KLIK BUITEN = TERUG NAAR BUREAUBLAD", 1, 0x0090a8c8);
    } else if (gfx_winkel) {
        gfx_tekst(320, 448, "WINKEL: INSTALLEER - DRAAI - VERWIJDER", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "ESC OF KLIK BUITEN = TERUG NAAR BUREAUBLAD", 1, 0x0090a8c8);
    } else if (gfx_monitor) {
        gfx_tekst(320, 448, "MONITOR: KLIK RIJ = WISSEL - STOP = STOPPEN", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "ESC OF KLIK BUITEN = TERUG NAAR BUREAUBLAD", 1, 0x0090a8c8);
    } else if (gfx_spotlight) {
        gfx_tekst(320, 448, "SPOTLIGHT: TYP EEN NAAM - ENTER START", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "PIJLTJES KIEZEN - ESC OF KLIK BUITEN = TERUG", 1, 0x0090a8c8);
    } else if (gfx_missie) {
        gfx_tekst(320, 448, "MISSION CONTROL: KLIK EEN VENSTER OM TE WISSELEN", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "ESC OF KLIK BUITEN = TERUG NAAR BUREAUBLAD", 1, 0x0090a8c8);
    } else if (gfx_meldingen) {
        gfx_tekst(320, 448, "MELDINGEN: WIS MAAKT ALLES LEEG", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "ESC OF KLIK BUITEN = TERUG NAAR BUREAUBLAD", 1, 0x0090a8c8);
    } else if (gfx_launchpad) {
        gfx_tekst(320, 448, "TYP ZOEKEN - ALLES/MIJN/DRAAIT/RECENT/FAVORIET", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "ENTER START EERSTE - ESC = TERUG NAAR BUREAUBLAD", 1, 0x0090a8c8);
    } else if (open_app && str_equal_ci(open_app, "NOTITIES")) {
        gfx_tekst(320, 448, "TYP IN NOTITIES - BACKSPACE WIST", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "SLEEP TITELBALK = VERPLAATS - ESC = TEKST", 1, 0x0090a8c8);
    } else if (open_app && str_equal_ci(open_app, "TAKEN")) {
        gfx_tekst(320, 448, "KLIK TAAK = AFVINKEN - TYP + ENTER = NIEUW", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "SLEEP TITELBALK = VERPLAATS - ESC = TEKST", 1, 0x0090a8c8);
    } else if (open_app && str_equal_ci(open_app, "BOODSCHAPPEN")) {
        gfx_tekst(320, 448, "KLIK ITEM = GEKOCHT - TYP + ENTER = NIEUW", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "SLEEP TITELBALK = VERPLAATS - ESC = TEKST", 1, 0x0090a8c8);
    } else if (open_app && str_equal_ci(open_app, "INSTELLINGEN")) {
        gfx_tekst(320, 448, "KLIK OP EEN RIJ OM TE WIJZIGEN", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "BEWAAR OP SCHIJF - ESC TERUG NAAR TEKST", 1, 0x0090a8c8);
    } else if (open_app && str_equal_ci(open_app, "BESTANDEN")) {
        gfx_tekst(320, 448, "KLIK MAP = OPENEN - KLIK BESTAND = LEZEN", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "SLEEP TITELBALK = VERPLAATS - ESC = TEKST", 1, 0x0090a8c8);
    } else if (open_app && str_equal_ci(open_app, "MUZIEK")) {
        gfx_tekst(320, 448, "KLIK EEN LIEDJE - ALISSA SPEELT HET", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "SLEEP TITELBALK = VERPLAATS - ESC = TEKST", 1, 0x0090a8c8);
    } else if (open_app && str_equal_ci(open_app, "REKEN")) {
        gfx_tekst(320, 448, "KLIK OF TYP CIJFERS EN + - X / =", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "C WIST ALLES - ESC = TEKST", 1, 0x0090a8c8);
    } else if (open_app && str_equal_ci(open_app, "KLOK")) {
        gfx_tekst(320, 448, "KLOK LOOPT MEE - KLIK START/STOP OF RESET", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "SLEEP TITELBALK = VERPLAATS - ESC = TEKST", 1, 0x0090a8c8);
    } else if (open_app && str_equal_ci(open_app, "TEKEN")) {
        gfx_tekst(320, 448, "KIES KLEUR - HOUD MUISKNOP IN OM TE TEKENEN", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "WIS MAAKT LEEG - ESC = TEKST", 1, 0x0090a8c8);
    } else if (open_app && str_equal_ci(open_app, "SPEL")) {
        gfx_tekst(320, 448, "KLIK EEN GETAL - ALISSA ZEGT HOGER OF LAGER", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "SLEEP TITELBALK = VERPLAATS - ESC = TEKST", 1, 0x0090a8c8);
    } else if (open_app && str_equal_ci(open_app, "GEWICHT")) {
        gfx_tekst(320, 448, "STAVEN = METINGEN - RODE LIJN = DOEL 85,0", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "TYP GEWICHT + ENTER - ESC = TEKST", 1, 0x0090a8c8);
    } else if (open_app && str_equal_ci(open_app, "ALISSA")) {
        gfx_tekst(320, 448, "TYP JE VRAAG + ENTER - OF KLIK EEN WOORD", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "SLEEP TITELBALK = VERPLAATS - ESC = TEKST", 1, 0x0090a8c8);
    } else if (open_app && (str_equal_ci(open_app, "KALENDER") ||
                            str_equal_ci(open_app, "AGENDA"))) {
        gfx_tekst(320, 448, "KLIK < > = MAAND - KLIK DAG = KIEZEN", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "SLEEP TITELBALK = VERPLAATS - ESC = TEKST", 1, 0x0090a8c8);
    } else if (open_app) {
        gfx_tekst(320, 448, "ROOD SLUIT - GEEL MINIMALISEERT - GROEN GROOT", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "SLEEP TITELBALK = VERPLAATS - TOETS = TEKST", 1, 0x0090a8c8);
    } else {
        gfx_tekst(320, 448, "KLIK DOCK/KAART OF PROGRAMMA'S IN MENUBALK", 1, 0x0090a8c8);
        gfx_tekst(320, 460, "TOETS = TERUG NAAR TEKST", 1, 0x0090a8c8);
    }
}

static void gfx_melding(const char *tekst)
{
    gfx_rond_vlak(62, 443, 520, 32, 10, 0x00081018);
    gfx_rond_vlak(59, 439, 522, 34, 11, GFX_RAND);
    gfx_rond_vlak(60, 440, 520, 32, 10, 0x00f2f2f5);
    gfx_tekst(320, 452, tekst, 1, GFX_TEKST);
}

/* Wacht in het grafische bureaublad: muis bewegen,
 * klikken om apps te openen, venster slepen aan de
 * titelbalk, typen in de Notities-app (AZERTY), of
 * Esc/een toets om terug te gaan naar tekst. */
/* Eén kwaststip (2x2 cellen) op het tekenvel zetten
 * en meteen op het scherm tonen. */
static void gfx_teken_stip(int cx, int cy)
{
    for (int dy = 0; dy < 2; dy++)
        for (int dx = 0; dx < 2; dx++) {
            int px = cx + dx, py = cy + dy;
            if (px >= 0 && px < TEKEN_BREED &&
                py >= 0 && py < TEKEN_HOOG) {
                gfx_teken_vel[py * TEKEN_BREED + px] =
                    (u8)gfx_teken_kleur;
                gfx_vlak(venster_x + 24 + px * 6,
                         venster_y + 84 + py * 6, 6, 6,
                         gfx_teken_kleuren[gfx_teken_kleur]);
            }
        }
}

static void gfx_muis_lus(void)
{
    muis_x = 320;
    muis_y = 240;
    int heeft_muis = muis_start();
    if (!heeft_muis)
        gfx_tekst(320, 448, "GEEN MUIS GEVONDEN", 1, 0x0090a8c8);
    else
        gfx_onderbalk(0);
    if (heeft_muis)
        muis_cursor_teken();

    u8 pakket[3];
    int idx = 0;
    const char *open_app = (gfx_launchpad || gfx_missie ||
                            gfx_spotlight || gfx_monitor ||
                            gfx_winkel || gfx_bibliotheek ||
                            gfx_studio || gfx_centrum || gfx_meldingen ||
                            gfx_werkplek)
                               ? 0 : gfx_start_app;
    if (open_app) {
        gfx_app_venster(open_app);
        gfx_onderbalk(open_app);
        if (heeft_muis)
            muis_cursor_teken();
    }
    int sleept = 0, sleep_dx = 0, sleep_dy = 0;
    int teken_vorige_x = -1, teken_vorige_y = -1;
    int shift = 0, uitgebreid = 0;
    for (;;) {
        u8 status = inb(0x64);
        if (!(status & 1)) {
            /* Klok-app loopt live mee: elke seconde
             * opnieuw tekenen (analoge klok + stopwatch). */
            static int laatste_sec = -1;
            if (open_app && str_equal_ci(open_app, "KLOK")) {
                int nu = gfx_nu_seconden();
                if (nu != laatste_sec) {
                    laatste_sec = nu;
                    muis_cursor_wis();
                    gfx_bureaublad_teken();
                    gfx_app_venster(open_app);
                    gfx_onderbalk(open_app);
                    if (heeft_muis)
                        muis_cursor_teken();
                }
            }
            if (later_naam[0] && later_due >= 0) {
                /* Later draaien (les 16): zodra de tijd
                 * om is in het grafische bureaublad,
                 * draait het programma meteen. */
                int nu = gfx_nu_seconden();
                int verschil = nu - later_due;
                if (verschil < -43200)
                    verschil += 86400;
                if (verschil >= 0) {
                    kopieer_tekst(gfx_eigen_te_draaien,
                                  later_naam,
                                  sizeof(gfx_eigen_te_draaien));
                    later_naam[0] = '\0';
                    later_due = -1;
                    break;
                }
            }
            continue;
        }
        u8 data = inb(0x60);
        if (!(status & 0x20)) {             /* toetsenbord */
            if (data == 0xe0) {             /* uitgebreide toets */
                uitgebreid = 1;
                continue;
            }
            if (uitgebreid) {
                uitgebreid = 0;
                if (gfx_launchpad &&
                    (data == 0x4b || data == 0x4d)) {
                    gfx_launchpad_categorie =
                        (gfx_launchpad_categorie +
                         (data == 0x4d ? 1 : 4)) % 5;
                    muis_cursor_wis();
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                    if (heeft_muis)
                        muis_cursor_teken();
                    continue;
                }
                if (open_app && !gfx_launchpad &&
                    (data == 0x4b || data == 0x4d ||
                     data == 0x48 || data == 0x50)) {
                    /* Venster plakken (les 6): pijltjes
                     * links/rechts/omlaag/omhoog. */
                    if (data == 0x4b)
                        venster_plak_zet(0);
                    else if (data == 0x4d)
                        venster_plak_zet(2);
                    else if (data == 0x50)
                        venster_plak_zet(1);
                    else
                        venster_zet_groot(1);
                    muis_cursor_wis();
                    gfx_bureaublad_teken();
                    gfx_app_venster(open_app);
                    gfx_onderbalk(open_app);
                    if (heeft_muis)
                        muis_cursor_teken();
                    continue;
                }
                if (gfx_spotlight &&
                    (data == 0x48 || data == 0x50)) {
                    int aantal = gfx_spotlight_aantal();
                    if (aantal > 6)
                        aantal = 6;
                    if (data == 0x48 && gfx_spotlight_keuze > 0)
                        gfx_spotlight_keuze--;
                    if (data == 0x50 &&
                        gfx_spotlight_keuze < aantal - 1)
                        gfx_spotlight_keuze++;
                    muis_cursor_wis();
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                    if (heeft_muis)
                        muis_cursor_teken();
                }
                continue;
            }
            if (data == 0x2a || data == 0x36) {
                shift = 1;
                continue;
            }
            if (data == 0xaa || data == 0xb6) {
                shift = 0;
                continue;
            }
            if (data & 0x80)                /* losgelaten */
                continue;
            if (data == 0x01) {             /* Esc = terug */
                if (gfx_launchpad || gfx_missie ||
                    gfx_spotlight || gfx_monitor ||
                    gfx_winkel || gfx_bibliotheek ||
                    gfx_studio || gfx_centrum ||
                    gfx_meldingen || gfx_werkplek) {
                    gfx_launchpad = 0;
                    gfx_werkplek = 0;
                    gfx_meldingen = 0;
                    gfx_missie = 0;
                    gfx_spotlight = 0;
                    gfx_monitor = 0;
                    gfx_winkel = 0;
                    gfx_bibliotheek = 0;
                    gfx_studio = 0;
                    gfx_centrum = 0;
                    muis_cursor_wis();
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                    if (heeft_muis)
                        muis_cursor_teken();
                    continue;
                }
                break;
            }
            if (gfx_launchpad) {
                /* Zoeken in Launchpad (les 5): typen
                 * filtert ingebouwde en eigen
                 * programma's, Enter start de eerste. */
                char c = 0;
                if (shift && data < 128 && azerty_be_shift[data])
                    c = azerty_be_shift[data];
                else if (data < 58)
                    c = azerty_be[data];
                int lengte = str_len(gfx_launchpad_zoek);
                if (c == '\b') {
                    if (lengte > 0)
                        gfx_launchpad_zoek[--lengte] = '\0';
                } else if (c == '\n') {
                    for (int i = 0; i < AANTAL_PROGRAMMAS; i++)
                        if (launchpad_past_builtin(i)) {
                            gfx_launchpad = 0;
                            open_app = gfx_programmas[i];
                            muis_cursor_wis();
                            gfx_bureaublad_teken();
                            gfx_app_venster(open_app);
                            gfx_onderbalk(open_app);
                            if (heeft_muis)
                                muis_cursor_teken();
                            goto launchpad_toets_klaar;
                        }
                    for (int i = 0; i < gfx_eigen_aantal(); i++) {
                        char buf[24];
                        if (launchpad_past_eigen(
                                i, buf, sizeof(buf))) {
                            kopieer_tekst(
                                gfx_eigen_te_draaien, buf,
                                sizeof(gfx_eigen_te_draaien));
                            gfx_launchpad = 0;
                            break;
                        }
                    }
                    continue;
                } else if (c >= ' ' && c < 127 &&
                           lengte <
                               (int)sizeof(gfx_launchpad_zoek) - 1) {
                    gfx_launchpad_zoek[lengte] = c;
                    gfx_launchpad_zoek[lengte + 1] = '\0';
                } else {
                    continue;
                }
                muis_cursor_wis();
                gfx_bureaublad_teken();
                gfx_onderbalk(0);
                if (heeft_muis)
                    muis_cursor_teken();
                launchpad_toets_klaar:
                continue;
            }
            if (gfx_spotlight) {
                /* Typen in Spotlight (AZERTY): letters
                 * filteren de programma's, Enter start
                 * de gekozen, Esc sluit (hierboven). */
                char c = 0;
                if (shift && data < 128 && azerty_be_shift[data])
                    c = azerty_be_shift[data];
                else if (data < 58)
                    c = azerty_be[data];
                int lengte = str_len(gfx_spotlight_zoek);
                if (c == '\b') {
                    if (lengte > 0)
                        gfx_spotlight_zoek[--lengte] = '\0';
                    gfx_spotlight_keuze = 0;
                } else if (c == '\n') {
                    int slot = gfx_spotlight_slot(
                        gfx_spotlight_keuze);
                    if (slot >= 0) {
                        gfx_spotlight = 0;
                        if (slot < AANTAL_PROGRAMMAS) {
                            open_app = gfx_programmas[slot];
                            muis_cursor_wis();
                            gfx_bureaublad_teken();
                            gfx_app_venster(open_app);
                            gfx_onderbalk(open_app);
                            if (heeft_muis)
                                muis_cursor_teken();
                            continue;
                        }
                        char buf[24];
                        kopieer_tekst(
                            gfx_eigen_te_draaien,
                            gfx_spotlight_naam(slot, buf,
                                               sizeof(buf)),
                            sizeof(gfx_eigen_te_draaien));
                        break;  /* draait in tekst, zie grafisch() */
                    }
                    continue;
                } else if (c >= ' ' && c < 127 &&
                           lengte <
                               (int)sizeof(gfx_spotlight_zoek) - 1) {
                    gfx_spotlight_zoek[lengte] = c;
                    gfx_spotlight_zoek[lengte + 1] = '\0';
                    gfx_spotlight_keuze = 0;
                } else {
                    continue;
                }
                muis_cursor_wis();
                gfx_bureaublad_teken();
                gfx_onderbalk(0);
                if (heeft_muis)
                    muis_cursor_teken();
                continue;
            }
            if (open_app && (str_equal_ci(open_app, "NOTITIES") ||
                             str_equal_ci(open_app, "TAKEN") ||
                             str_equal_ci(open_app, "KALENDER") ||
                             str_equal_ci(open_app, "BOODSCHAPPEN") ||
                             str_equal_ci(open_app, "REKEN") ||
                             str_equal_ci(open_app, "ALISSA") ||
                             str_equal_ci(open_app, "GEWICHT") ||
                             str_equal_ci(open_app, "AGENDA"))) {
                /* Typen in de grafische Notities-, Taken-
                 * of Agenda-app.
                 * De tekst komt in dezelfde notitie als
                 * het commando 'notitie <tekst>', dus
                 * 'bewaar' neemt hem ook mee op schijf. */
                char c = 0;
                if (shift && azerty_be_shift[data])
                    c = azerty_be_shift[data];
                else if (data < 58)
                    c = azerty_be[data];
                if (str_equal_ci(open_app, "GEWICHT")) {
                    /* Typen in de Gewicht-app: Enter noteert
                     * de meting in dezelfde lijst als
                     * 'gewicht 91,1', dus 'bewaar' neemt
                     * hem mee op schijf. */
                    int lengte = str_len(gfx_gewicht_invoer);
                    if (c == '\b') {
                        if (lengte > 0)
                            gfx_gewicht_invoer[--lengte] = '\0';
                        gfx_gewicht_fout = 0;
                    } else if (c == '\n') {
                        int tienden;
                        char datum[12];
                        if (lengte > 0 &&
                            gewicht_parse(gfx_gewicht_invoer,
                                          &tienden, datum)) {
                            gewicht_noteer(tienden, datum);
                            gfx_gewicht_invoer[0] = '\0';
                            gfx_gewicht_fout = 0;
                        } else if (lengte > 0) {
                            gfx_gewicht_fout = 1;
                        }
                    } else if (c >= ' ' && c < 127 &&
                               lengte <
                                   (int)sizeof(gfx_gewicht_invoer) - 1) {
                        gfx_gewicht_invoer[lengte] = c;
                        gfx_gewicht_invoer[lengte + 1] = '\0';
                        gfx_gewicht_fout = 0;
                    }
                } else if (str_equal_ci(open_app, "ALISSA")) {
                    /* Typen in de Alissa-chat: Enter stelt
                     * de vraag en Alissa antwoordt meteen. */
                    int lengte = str_len(gfx_chat_invoer);
                    if (c == '\b') {
                        if (lengte > 0)
                            gfx_chat_invoer[--lengte] = '\0';
                    } else if (c == '\n') {
                        if (lengte > 0) {
                            gfx_chat_vraag_stel(gfx_chat_invoer);
                            gfx_chat_invoer[0] = '\0';
                        }
                    } else if (c >= ' ' && c < 127 &&
                               lengte < (int)sizeof(gfx_chat_invoer) - 1) {
                        gfx_chat_invoer[lengte] = c;
                        gfx_chat_invoer[lengte + 1] = '\0';
                    }
                } else if (str_equal_ci(open_app, "REKEN")) {
                    /* Typen in de Rekenmachine-app (AZERTY):
                     * cijfers, + - x / en Enter als =. */
                    if (c == '\b')
                        gfx_reken_toets('C');
                    else if (c)
                        gfx_reken_toets(c);
                } else if (str_equal_ci(open_app, "TAKEN")) {
                    /* Typen in de grafische Taken-app:
                     * Enter zet de invoer als nieuwe taak
                     * in dezelfde lijst als 'taak <tekst>',
                     * dus 'bewaar' neemt hem mee op schijf. */
                    int lengte = str_len(gfx_taak_invoer);
                    if (c == '\b') {
                        if (lengte > 0)
                            gfx_taak_invoer[--lengte] = '\0';
                    } else if (c == '\n') {
                        if (lengte > 0 && aantal_taken < MAX_TAKEN) {
                            kopieer_tekst(taken_lijst[aantal_taken],
                                          gfx_taak_invoer,
                                          sizeof(taken_lijst[aantal_taken]));
                            taken_klaar[aantal_taken] = 0;
                            aantal_taken++;
                            gfx_taak_invoer[0] = '\0';
                        }
                    } else if (c >= ' ' && c < 127 &&
                               lengte < (int)sizeof(gfx_taak_invoer) - 1) {
                        gfx_taak_invoer[lengte] = c;
                        gfx_taak_invoer[lengte + 1] = '\0';
                    }
                } else if (str_equal_ci(open_app, "BOODSCHAPPEN")) {
                    /* Typen in de grafische Boodschappen-app:
                     * Enter zet de invoer in dezelfde lijst
                     * als 'koop <tekst>', dus 'bewaar' neemt
                     * hem mee op schijf. */
                    int lengte = str_len(gfx_koop_invoer);
                    if (c == '\b') {
                        if (lengte > 0)
                            gfx_koop_invoer[--lengte] = '\0';
                    } else if (c == '\n') {
                        if (lengte > 0 &&
                            aantal_boodschappen < MAX_BOODSCHAPPEN) {
                            kopieer_tekst(
                                boodschappen_lijst[aantal_boodschappen],
                                gfx_koop_invoer,
                                sizeof(boodschappen_lijst[0]));
                            boodschappen_gekocht[aantal_boodschappen] = 0;
                            aantal_boodschappen++;
                            gfx_koop_invoer[0] = '\0';
                        }
                    } else if (c >= ' ' && c < 127 &&
                               lengte < (int)sizeof(gfx_koop_invoer) - 1) {
                        gfx_koop_invoer[lengte] = c;
                        gfx_koop_invoer[lengte + 1] = '\0';
                    }
                } else if (str_equal_ci(open_app, "KALENDER") ||
                           str_equal_ci(open_app, "AGENDA")) {
                    /* Typen in de grafische Agenda-app:
                     * Enter zet de invoer als nieuwe afspraak
                     * in dezelfde lijst als 'agenda <tekst>',
                     * dus 'bewaar' neemt hem mee op schijf. */
                    int lengte = str_len(gfx_agenda_invoer);
                    if (c == '\b') {
                        if (lengte > 0)
                            gfx_agenda_invoer[--lengte] = '\0';
                    } else if (c == '\n') {
                        if (lengte > 0 && aantal_agenda < MAX_AGENDA) {
                            kopieer_tekst(agenda_lijst[aantal_agenda],
                                          gfx_agenda_invoer,
                                          sizeof(agenda_lijst[aantal_agenda]));
                            aantal_agenda++;
                            gfx_agenda_invoer[0] = '\0';
                        }
                    } else if (c >= ' ' && c < 127 &&
                               lengte < (int)sizeof(gfx_agenda_invoer) - 1) {
                        gfx_agenda_invoer[lengte] = c;
                        gfx_agenda_invoer[lengte + 1] = '\0';
                    }
                } else {
                    int lengte = heeft_notitie ? str_len(notitie_tekst) : 0;
                    if (c == '\b') {
                        if (lengte > 0)
                            notitie_tekst[--lengte] = '\0';
                        heeft_notitie = lengte > 0;
                    } else if (c == '\n') {
                        c = ' ';            /* nieuwe regel = spatie */
                    }
                    if (c >= ' ' && c < 127 &&
                        lengte < (int)sizeof(notitie_tekst) - 1) {
                        notitie_tekst[lengte] = c;
                        notitie_tekst[lengte + 1] = '\0';
                        heeft_notitie = 1;
                    }
                }
                if (c) {
                    muis_cursor_wis();
                    gfx_bureaublad_teken();
                    gfx_app_venster(open_app);
                    gfx_onderbalk(open_app);
                    if (heeft_muis)
                        muis_cursor_teken();
                }
                continue;
            }
            if (gfx_winkel || gfx_bibliotheek || gfx_studio ||
                gfx_centrum || gfx_meldingen || gfx_werkplek)
                continue;   /* alleen klikken en Esc hier */
            if (!open_app && !gfx_launchpad && !gfx_missie &&
                !gfx_spotlight && !gfx_monitor) {
                /* Snelstart (les 15): cijfertoets 1-4 op
                 * het bureaublad start meteen dat
                 * programma, eigen of ingebouwd. */
                int nummer = 0;
                if (data >= 0x02 && data <= 0x05)
                    nummer = data - 0x01;
                else if (data == 0x4f) nummer = 1;
                else if (data == 0x50) nummer = 2;
                else if (data == 0x51) nummer = 3;
                else if (data == 0x4b) nummer = 4;
                if (nummer >= 1 && nummer <= 4 &&
                    snelstart_namen[nummer - 1][0]) {
                    const char *doel =
                        snelstart_namen[nummer - 1];
                    int ingebouwd = -1;
                    for (int i = 0; i < AANTAL_PROGRAMMAS; i++)
                        if (str_equal_ci(doel, gfx_programmas[i]))
                            ingebouwd = i;
                    if (ingebouwd >= 0) {
                        open_app = gfx_programmas[ingebouwd];
                        gfx_draait[ingebouwd] = 1;
                        muis_cursor_wis();
                        gfx_bureaublad_teken();
                        gfx_app_venster(open_app);
                        gfx_onderbalk(open_app);
                        if (heeft_muis)
                            muis_cursor_teken();
                        continue;
                    }
                    kopieer_tekst(gfx_eigen_te_draaien, doel,
                                  sizeof(gfx_eigen_te_draaien));
                    break;
                }
            }
            break;                          /* andere toets = terug */
        }
        if (idx == 0 && !(data & 0x08))
            continue;                       /* pakket opnieuw syncen */
        pakket[idx++] = data;
        if (idx < 3)
            continue;
        idx = 0;
        int dx = pakket[1];
        if (pakket[0] & 0x10)
            dx -= 256;
        int dy = pakket[2];
        if (pakket[0] & 0x20)
            dy -= 256;
        int nieuw_x = muis_x + dx;
        int nieuw_y = muis_y - dy;          /* muis-y is omgekeerd */
        if (nieuw_x < 0) nieuw_x = 0;
        if (nieuw_x > GFX_BREED - 1) nieuw_x = GFX_BREED - 1;
        if (nieuw_y < 0) nieuw_y = 0;
        if (nieuw_y > GFX_HOOG - 1) nieuw_y = GFX_HOOG - 1;
        int knoppen = pakket[0] & 0x07;
        int klik = (knoppen & 1) && !(muis_knoppen & 1);
        int los = !(knoppen & 1) && (muis_knoppen & 1);
        if (nieuw_x != muis_x || nieuw_y != muis_y) {
            muis_cursor_wis();
            muis_x = nieuw_x;
            muis_y = nieuw_y;
            if (sleept && open_app && !venster_groot) {
                /* Venster volgt de muis, binnen het scherm
                 * en boven het dock. */
                int vx = muis_x - sleep_dx;
                int vy = muis_y - sleep_dy;
                if (vx < 0) vx = 0;
                if (vx > GFX_BREED - VENSTER_W)
                    vx = GFX_BREED - VENSTER_W;
                if (vy < 26) vy = 26;
                if (vy > 368 - VENSTER_H) vy = 368 - VENSTER_H;
                if (vx != venster_x || vy != venster_y) {
                    venster_x = vx;
                    venster_y = vy;
                    gfx_bureaublad_teken();
                    gfx_app_venster(open_app);
                    gfx_onderbalk(open_app);
                }
            }
            if ((knoppen & 1) && open_app &&
                str_equal_ci(open_app, "TEKEN") &&
                muis_x >= venster_x + 24 &&
                muis_x < venster_x + 24 + TEKEN_BREED * 6 &&
                muis_y >= venster_y + 84 &&
                muis_y < venster_y + 84 + TEKEN_HOOG * 6) {
                /* Tekenen terwijl de knop ingedrukt blijft:
                 * kwast van 2x2 cellen, meteen zichtbaar. */
                int cx = (muis_x - (venster_x + 24)) / 6;
                int cy = (muis_y - (venster_y + 84)) / 6;
                if (teken_vorige_x < 0) {
                    teken_vorige_x = cx;
                    teken_vorige_y = cy;
                }
                /* Lijn tussen vorige en nieuwe plek, zodat
                 * snel slepen geen stippen achterlaat. */
                int stappen = cx - teken_vorige_x;
                if (stappen < 0) stappen = -stappen;
                int stappen_y = cy - teken_vorige_y;
                if (stappen_y < 0) stappen_y = -stappen_y;
                if (stappen_y > stappen) stappen = stappen_y;
                for (int i = 0; i <= stappen; i++) {
                    int px = teken_vorige_x, py = teken_vorige_y;
                    if (stappen > 0) {
                        px += (cx - teken_vorige_x) * i / stappen;
                        py += (cy - teken_vorige_y) * i / stappen;
                    }
                    gfx_teken_stip(px, py);
                }
                teken_vorige_x = cx;
                teken_vorige_y = cy;
            }
            {
                /* Dock-vergroting (les 3): icoon onder
                 * de muis wordt groter met naamlabel. */
                int hover = -1;
                if (!gfx_launchpad && !gfx_missie &&
                    !gfx_spotlight && !gfx_monitor &&
                    !gfx_winkel && !gfx_bibliotheek &&
                    !gfx_studio && !gfx_centrum &&
                    !gfx_meldingen && !gfx_werkplek && !sleept &&
                    muis_y >= 368 && muis_y < 436 &&
                    muis_x >= 43 && muis_x < 595)
                    hover = (muis_x - 43) / 46;
                if (hover != gfx_dock_hover) {
                    gfx_dock_hover = hover;
                    gfx_bureaublad_teken();
                    if (open_app)
                        gfx_app_venster(open_app);
                    gfx_onderbalk(open_app);
                }
            }
            muis_cursor_teken();
        }
        if (los) {
            sleept = 0;
            teken_vorige_x = -1;
            teken_vorige_y = -1;
        }
        if (klik) {
            const char *naam = gfx_klik_naam(muis_x, muis_y);
            muis_cursor_wis();
            if (!open_app && !gfx_centrum && !gfx_studio &&
                !gfx_bibliotheek && !gfx_winkel &&
                !gfx_monitor && !gfx_spotlight &&
                !gfx_missie && !gfx_launchpad &&
                !gfx_meldingen && !gfx_werkplek &&
                aantal_meldingen > 0 &&
                muis_x >= 512 && muis_x < 628 &&
                muis_y >= 30 && muis_y < 50) {
                gfx_meldingen = 1;
                gfx_bureaublad_teken();
                gfx_onderbalk(0);
            } else if (!open_app && !gfx_centrum && !gfx_studio &&
                !gfx_bibliotheek && !gfx_winkel &&
                !gfx_monitor && !gfx_spotlight &&
                !gfx_missie && !gfx_launchpad &&
                !gfx_meldingen && !gfx_werkplek &&
                widget_mode > 0 &&
                muis_x >= 512 && muis_x < 628 &&
                muis_y >= 54 && muis_y < 74) {
                /* Klik op de widget (les 4): Werkplek */
                gfx_werkplek_tab = uiterlijk[24];
                gfx_werkplek = 1;
                gfx_werkplek_melding[0] = '\0';
                gfx_bureaublad_teken();
                gfx_onderbalk(0);
            } else if (!open_app && !gfx_centrum && !gfx_studio &&
                !gfx_bibliotheek && !gfx_winkel &&
                !gfx_monitor && !gfx_spotlight &&
                !gfx_missie && !gfx_launchpad &&
                !gfx_meldingen && !gfx_werkplek &&
                muis_x >= 12 && muis_x < 12 + MAX_VAST * 41 &&
                muis_y >= 28 && muis_y < 76 &&
                (muis_x - 12) % 41 < 37 &&
                vast_zichtbaar((muis_x - 12) / 41)) {
                /* Klik op een snelkoppeling linksboven:
                 * het eigen programma draait meteen,
                 * in tekst zoals bij Mijn programma's. */
                kopieer_tekst(gfx_eigen_te_draaien,
                              vast_zichtbaar((muis_x - 12) / 41),
                              sizeof(gfx_eigen_te_draaien));
                break;
            } else if (gfx_werkplek) {
                /* Klik in de Werkplek (les 5): tab
                 * wisselen, programma draaien, uiterlijk
                 * omklappen, buiten klikken sluit. */
                if (muis_x < 32 || muis_x >= 608 ||
                    muis_y < 36 || muis_y >= 432) {
                    gfx_werkplek = 0;
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else if (muis_y >= 86 && muis_y < 106 &&
                           muis_x >= 64 && muis_x < 576 &&
                           (muis_x - 64) % 128 < 120) {
                    gfx_werkplek_tab = (muis_x - 64) / 128;
                    gfx_werkplek_melding[0] = '\0';
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else if (gfx_werkplek_tab == 1 &&
                           muis_x >= 64 && muis_x < 576 &&
                           muis_y >= 122 && muis_y < 378 &&
                           (muis_y - 122) % 32 < 28 &&
                           gfx_eigen_naam((muis_y - 122) / 32)) {
                    kopieer_tekst(
                        gfx_eigen_te_draaien,
                        gfx_eigen_naam((muis_y - 122) / 32),
                        sizeof(gfx_eigen_te_draaien));
                    gfx_werkplek = 0;
                    break;
                } else if (gfx_werkplek_tab == 2 &&
                           muis_x >= 64 && muis_x < 576 &&
                           muis_y >= 122 && muis_y < 378 &&
                           (muis_y - 122) % 32 < 28) {
                    int rij = (muis_y - 122) / 32;
                    if (rij == 0)
                        thema_zet((thema_mode + 1) % 3);
                    else if (rij == 1)
                        accent_zet((accent_idx + 1) % 6);
                    else if (rij == 2)
                        achtergrond_thema =
                            (achtergrond_thema + 1) %
                            AANTAL_ACHTERGRONDEN;
                    else if (rij == 3)
                        widget_mode = (widget_mode + 1) % 5;
                    else {
                        int idx = rij == 4 ? 0 : rij == 5 ? 1
                                  : rij == 6 ? 8 : 9;
                        uiterlijk[idx] = (uiterlijk[idx] + 1) %
                            uiterlijk_aantal_opties(idx);
                    }
                    kopieer_tekst(gfx_werkplek_melding,
                        "AANGEPAST - BEWAAR ZET HET OP SCHIJF",
                        sizeof(gfx_werkplek_melding));
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                }
            } else if (gfx_centrum) {
                /* Klik in het Bedieningspaneel (les 4):
                 * schakelaar klapt om, tegel start een
                 * programma, buiten klikken sluit. */
                static const char *snel[] = {
                    "REKEN", "TAKEN", "KALENDER", "ALISSA"
                };
                if (muis_x >= 364 && muis_x < 608 &&
                    muis_y >= 114 && muis_y < 114 + 5 * 36 &&
                    (muis_y - 114) % 36 < 32) {
                    int rij = (muis_y - 114) / 36;
                    if (rij == 0) {
                        static const char *kleuren[] = {
                            "zwart", "blauw", "groen", "cyaan",
                            "rood", "paars", "bruin"
                        };
                        int nu = 0;
                        for (int i = 0; i < 7; i++)
                            if (str_equal_ci(kleur_naam,
                                             kleuren[i]))
                                nu = i;
                        int volgende = (nu + 1) % 7;
                        attr_bg = (u8)(volgende << 4);
                        attr_text = (u8)(attr_bg | 0x0f);
                        attr_soft = (u8)(attr_bg | 0x07);
                        kopieer_tekst(kleur_naam,
                                      kleuren[volgende],
                                      sizeof(kleur_naam));
                        kopieer_tekst(gfx_centrum_melding,
                                      "KLEUR AANGEPAST",
                                      sizeof(gfx_centrum_melding));
                    } else if (rij == 1) {
                        wil_muziek = !wil_muziek;
                        kopieer_tekst(gfx_centrum_melding,
                            wil_muziek ? "MUZIEK STAAT AAN"
                                       : "MUZIEK STAAT UIT",
                            sizeof(gfx_centrum_melding));
                    } else if (rij == 2) {
                        wil_grapjes = !wil_grapjes;
                        kopieer_tekst(gfx_centrum_melding,
                            wil_grapjes ? "GRAPJES STAAN AAN"
                                        : "GRAPJES STAAN UIT",
                            sizeof(gfx_centrum_melding));
                    } else if (rij == 3) {
                        vrouwenstem = !vrouwenstem;
                        kopieer_tekst(gfx_centrum_melding,
                            vrouwenstem ? "STEM: VROUW"
                                        : "STEM: MAN",
                            sizeof(gfx_centrum_melding));
                    } else {
                        /* Achtergrond: volgende van de vier */
                        achtergrond_thema =
                            (achtergrond_thema + 1) %
                            AANTAL_ACHTERGRONDEN;
                        int n = voeg_toe(gfx_centrum_melding, 0,
                                         "ACHTERGROND: ");
                        n = voeg_toe(gfx_centrum_melding, n,
                            achtergrond_titels[achtergrond_thema]);
                        gfx_centrum_melding[n] = '\0';
                    }
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else if (muis_x >= 360 && muis_x < 360 + 4 * 66 &&
                           muis_y >= 310 && muis_y < 352 &&
                           (muis_x - 360) % 66 < 58) {
                    open_app = snel[(muis_x - 360) / 66];
                    gfx_centrum = 0;
                    gfx_bureaublad_teken();
                    gfx_app_venster(open_app);
                    gfx_onderbalk(open_app);
                } else if (muis_x < 348 || muis_x >= 624 ||
                           muis_y < 32 || muis_y >= 364) {
                    gfx_centrum = 0;
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else {
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                }
            } else if (gfx_studio) {
                /* Klik in Alissa Studio (les 2): links een
                 * programma kiezen, DRAAI voert het uit in
                 * tekst, VOORBEELD maakt 'groet' met zet,
                 * $naam en herhaal, TERUG gaat naar Mijn
                 * programma's, buiten klikken sluit. */
                int aantal = gfx_eigen_aantal();
                if (muis_x >= 84 && muis_x < 224 &&
                    muis_y >= 130 && muis_y < 130 + 6 * 36 &&
                    (muis_y - 130) % 36 < 30) {
                    int rij = (muis_y - 130) / 36;
                    if (rij < aantal) {
                        gfx_studio_keuze = rij;
                        gfx_studio_melding[0] = '\0';
                    }
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else if (aantal && muis_x >= 236 &&
                           muis_x < 386 && muis_y >= 330 &&
                           muis_y < 366) {
                    const char *vol = gfx_eigen_naam(
                        gfx_studio_keuze < aantal
                            ? gfx_studio_keuze : 0);
                    char naam[24];
                    int lengte = str_len(vol);
                    if (lengte > 10)
                        lengte -= 10;
                    int j = 0;
                    while (j < lengte && j < 23) {
                        naam[j] = vol[j];
                        j++;
                    }
                    naam[j] = '\0';
                    kopieer_tekst(gfx_eigen_te_draaien, naam,
                                  sizeof(gfx_eigen_te_draaien));
                    gfx_studio = 0;
                    break;  /* draait in tekst */
                } else if (muis_x >= 398 && muis_x < 560 &&
                           muis_y >= 330 && muis_y < 366) {
                    int uitkomst = gfx_studio_voorbeeld();
                    for (int i = 0; i < gfx_eigen_aantal(); i++)
                        if (str_equal_ci(gfx_eigen_naam(i),
                                         "groet.programma"))
                            gfx_studio_keuze = i;
                    kopieer_tekst(gfx_studio_melding,
                        uitkomst == 1
                            ? "GROET GEMAAKT - KLIK DRAAI"
                        : uitkomst == 0
                            ? "GROET STAAT ER AL - KLIK DRAAI"
                            : "VOORBEELD LUKTE NIET, VOL",
                        sizeof(gfx_studio_melding));
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else if (muis_x >= 84 && muis_x < 224 &&
                           muis_y >= 330 && muis_y < 366) {
                    gfx_studio = 0;
                    gfx_bibliotheek = 1;
                    gfx_bibliotheek_melding[0] = '\0';
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else if (muis_x < 64 || muis_x >= 576 ||
                           muis_y < 42 || muis_y >= 422) {
                    gfx_studio = 0;
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else {
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                }
            } else if (gfx_bibliotheek) {
                /* Klik in Mijn programma's: DRAAI voert
                 * het programma uit in tekst, WIS haalt
                 * het weg. Leeg? Dan brengt de knop je
                 * naar de Programmawinkel. Buiten het
                 * venster klikken sluit. */
                int aantal = gfx_eigen_aantal();
                int kaart = -1;
                if (muis_x >= 84 && muis_x < 84 + 2 * 244 &&
                    (muis_x - 84) % 244 < 228 &&
                    muis_y >= 118 && muis_y < 118 + 3 * 88 &&
                    (muis_y - 118) % 88 < 76)
                    kaart = ((muis_y - 118) / 88) * 2 +
                            (muis_x - 84) / 244;
                if (!aantal && muis_x >= 220 && muis_x < 420 &&
                    muis_y >= 300 && muis_y < 334) {
                    gfx_bibliotheek = 0;
                    gfx_winkel = 1;
                    gfx_winkel_melding[0] = '\0';
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else if (kaart >= 0 && kaart < aantal &&
                           kaart < 6) {
                    int cx = 84 + (kaart % 2) * 244;
                    int cy = 118 + (kaart / 2) * 88;
                    const char *vol = gfx_eigen_naam(kaart);
                    char naam[24];
                    int lengte = str_len(vol);
                    if (lengte > 10)
                        lengte -= 10;   /* .programma eraf */
                    int j = 0;
                    while (j < lengte && j < 23) {
                        naam[j] = vol[j];
                        j++;
                    }
                    naam[j] = '\0';
                    if (muis_y >= cy + 46 && muis_y < cy + 70 &&
                        muis_x >= cx + 156 && muis_x < cx + 220) {
                        kopieer_tekst(gfx_eigen_te_draaien,
                                      naam,
                                      sizeof(gfx_eigen_te_draaien));
                        gfx_bibliotheek = 0;
                        break;  /* draait in tekst */
                    }
                    if (muis_y >= cy + 46 && muis_y < cy + 70 &&
                        muis_x >= cx + 64 && muis_x < cx + 148) {
                        gfx_eigen_wis(kaart);
                        int n = 0;
                        for (int k = 0; naam[k]; k++) {
                            char c = naam[k];
                            if (c >= 'a' && c <= 'z')
                                c = (char)(c - 'a' + 'A');
                            gfx_bibliotheek_melding[n++] = c;
                        }
                        gfx_bibliotheek_melding[n] = '\0';
                        n = voeg_toe(gfx_bibliotheek_melding, n,
                                     " GEWIST - BEWAAR = SCHIJF");
                        gfx_bibliotheek_melding[n] = '\0';
                    } else if (!(muis_y >= cy + 46 &&
                                 muis_y < cy + 70)) {
                        /* Kaart zelf klikken: openen in
                         * Alissa Studio (les 2), regel
                         * voor regel in beeld. */
                        gfx_bibliotheek = 0;
                        gfx_studio = 1;
                        gfx_studio_keuze = kaart;
                        gfx_studio_melding[0] = '\0';
                    }
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else if (muis_x < 64 || muis_x >= 576 ||
                           muis_y < 42 || muis_y >= 422) {
                    gfx_bibliotheek = 0;
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else {
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                }
            } else if (gfx_winkel) {
                /* Klik in de Programmawinkel (les 20):
                 * INSTALLEER zet het programma neer,
                 * DRAAI voert het uit in tekst (zoals
                 * Spotlight), VERWIJDER haalt het weg.
                 * Buiten het venster klikken sluit. */
                int kaart = -1;
                if (muis_x >= 84 && muis_x < 84 + 2 * 244 &&
                    (muis_x - 84) % 244 < 228 &&
                    muis_y >= 118 && muis_y < 118 + 3 * 88 &&
                    (muis_y - 118) % 88 < 76)
                    kaart = ((muis_y - 118) / 88) * 2 +
                            (muis_x - 84) / 244;
                if (kaart >= 0) {
                    int cx = 84 + (kaart % 2) * 244;
                    int cy = 118 + (kaart / 2) * 88;
                    int geinstalleerd =
                        gfx_winkel_geinstalleerd(kaart);
                    if (muis_y >= cy + 46 && muis_y < cy + 70 &&
                        geinstalleerd && muis_x >= cx + 156 &&
                        muis_x < cx + 220) {
                        kopieer_tekst(gfx_eigen_te_draaien,
                                      winkel_namen[kaart],
                                      sizeof(gfx_eigen_te_draaien));
                        gfx_winkel = 0;
                        break;  /* draait in tekst, zie grafisch() */
                    }
                    if (muis_y >= cy + 46 && muis_y < cy + 70 &&
                        geinstalleerd && muis_x >= cx + 64 &&
                        muis_x < cx + 148) {
                        gfx_winkel_verwijder(kaart);
                        int n = voeg_toe(gfx_winkel_melding, 0,
                                         winkel_titels[kaart]);
                        n = voeg_toe(gfx_winkel_melding, n,
                                     " VERWIJDERD");
                        gfx_winkel_melding[n] = '\0';
                    } else if (muis_y >= cy + 46 &&
                               muis_y < cy + 70 &&
                               !geinstalleerd &&
                               muis_x >= cx + 116 &&
                               muis_x < cx + 220) {
                        int uitkomst =
                            gfx_winkel_installeer(kaart);
                        int n = voeg_toe(gfx_winkel_melding, 0,
                                         winkel_titels[kaart]);
                        n = voeg_toe(gfx_winkel_melding, n,
                            uitkomst == 1
                                ? " GEINSTALLEERD - KLIK DRAAI"
                            : uitkomst == -2
                                ? " BESTAAT AL ALS EIGEN PROGRAMMA"
                                : " INSTALLEREN LUKTE NIET");
                        gfx_winkel_melding[n] = '\0';
                    }
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else if (muis_x < 64 || muis_x >= 576 ||
                           muis_y < 42 || muis_y >= 422) {
                    gfx_winkel = 0;
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else {
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                }
            } else if (gfx_monitor) {
                /* Klik in de Activiteitenmonitor: rij =
                 * wisselen, STOP = dat programma stoppen
                 * (monitor blijft open), STOP ALLES =
                 * alles stoppen, buiten = terug. */
                if (muis_x >= 248 && muis_x < 392 &&
                    muis_y >= 382 && muis_y < 410) {
                    for (int i = 0; i < AANTAL_PROGRAMMAS; i++)
                        gfx_draait[i] = 0;
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else if (muis_x >= 116 && muis_x < 524 &&
                           muis_y >= 140 &&
                           muis_y < 140 + 6 * 36 &&
                           (muis_y - 140) % 36 < 32) {
                    int rij = (muis_y - 140) / 36;
                    int gekozen = -1, gezien = 0;
                    for (int i = 0; i < AANTAL_PROGRAMMAS; i++)
                        if (gfx_draait[i]) {
                            if (gezien == rij)
                                gekozen = i;
                            gezien++;
                        }
                    if (gekozen >= 0 && muis_x >= 442) {
                        gfx_draait[gekozen] = 0;
                        gfx_bureaublad_teken();
                        gfx_onderbalk(0);
                    } else if (gekozen >= 0) {
                        gfx_monitor = 0;
                        gfx_bureaublad_teken();
                        open_app = gfx_programmas[gekozen];
                        gfx_app_venster(open_app);
                        gfx_onderbalk(open_app);
                    } else {
                        gfx_bureaublad_teken();
                        gfx_onderbalk(0);
                    }
                } else if (muis_x < 100 || muis_x >= 540 ||
                           muis_y < 42 || muis_y >= 422) {
                    gfx_monitor = 0;
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else {
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                }
            } else if (gfx_spotlight) {
                /* Klik in Spotlight: een resultaat start
                 * het programma, buiten het venster
                 * klikken sluit Spotlight weer. */
                int rij = -1;
                if (muis_x >= 116 && muis_x < 524 &&
                    muis_y >= 150 && muis_y < 150 + 6 * 38)
                    rij = (muis_y - 150) / 38;
                int slot = rij >= 0 ? gfx_spotlight_slot(rij) : -1;
                if (slot >= AANTAL_PROGRAMMAS) {
                    char buf[24];
                    kopieer_tekst(
                        gfx_eigen_te_draaien,
                        gfx_spotlight_naam(slot, buf, sizeof(buf)),
                        sizeof(gfx_eigen_te_draaien));
                    gfx_spotlight = 0;
                    break;      /* draait in tekst, zie grafisch() */
                }
                gfx_spotlight = 0;
                gfx_bureaublad_teken();
                if (slot >= 0) {
                    open_app = gfx_programmas[slot];
                    gfx_app_venster(open_app);
                    gfx_onderbalk(open_app);
                } else {
                    open_app = 0;
                    gfx_onderbalk(0);
                }
            } else if (gfx_missie) {
                /* Klik in Mission Control: wissel naar dat
                 * draaiende programma, of terug naar het
                 * bureaublad als je buiten de vensters klikt. */
                int kolom = -1, rij = -1;
                if (muis_x >= 56 && muis_x < 56 + 4 * 136 &&
                    (muis_x - 56) % 136 < 124)
                    kolom = (muis_x - 56) / 136;
                if (muis_y >= 92 && muis_y < 92 + 4 * 82 &&
                    (muis_y - 92) % 82 < 72)
                    rij = (muis_y - 92) / 82;
                int gekozen = -1, gezien = 0;
                if (kolom >= 0 && rij >= 0) {
                    int slot = rij * 4 + kolom;
                    for (int i = 0; i < AANTAL_PROGRAMMAS; i++)
                        if (gfx_draait[i]) {
                            if (gezien == slot)
                                gekozen = i;
                            gezien++;
                        }
                }
                gfx_missie = 0;
                gfx_bureaublad_teken();
                if (gekozen >= 0) {
                    open_app = gfx_programmas[gekozen];
                    gfx_app_venster(open_app);
                    gfx_onderbalk(open_app);
                } else {
                    open_app = 0;
                    gfx_onderbalk(0);
                }
            } else if (gfx_meldingen) {
                if (muis_x >= 250 && muis_x < 390 &&
                    muis_y >= 326 && muis_y < 356) {
                    aantal_meldingen = 0;
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else if (muis_x < 150 || muis_x >= 490 ||
                           muis_y < 68 || muis_y >= 372) {
                    gfx_meldingen = 0;
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else {
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                }
            } else if (gfx_launchpad) {
                /* Klik in Launchpad: categorie kiezen,
                 * ingebouwd programma starten, eigen
                 * programma draaien, of buiten terug. */
                if (muis_y >= 80 && muis_y < 98 &&
                    muis_x >= 64 && muis_x < 584 &&
                    (muis_x - 64) % 104 < 96) {
                    gfx_launchpad_categorie =
                        (muis_x - 64) / 104;
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else if (muis_y >= 340 && muis_y < 432 &&
                           muis_x >= 72 && muis_x < 600 &&
                           (muis_x - 72) % 88 < 80) {
                    int wil = (muis_x - 72) / 88;
                    int gezien = 0, gevonden = 0;
                    for (int i = 0; i < gfx_eigen_aantal(); i++) {
                        char buf[24];
                        if (!launchpad_past_eigen(
                                i, buf, sizeof(buf)))
                            continue;
                        if (gezien == wil) {
                            kopieer_tekst(
                                gfx_eigen_te_draaien, buf,
                                sizeof(gfx_eigen_te_draaien));
                            gevonden = 1;
                            break;
                        }
                        gezien++;
                    }
                    if (gevonden) {
                        gfx_launchpad = 0;
                        break;  /* draait in tekst */
                    }
                    gfx_bureaublad_teken();
                    gfx_onderbalk(0);
                } else {
                    int kolom = -1, rij = -1;
                    if (muis_x >= 72 && muis_x < 72 + 4 * 132 &&
                        (muis_x - 72) % 132 < 100)
                        kolom = (muis_x - 72) / 132;
                    if (muis_y >= 106 && muis_y < 106 + 4 * 58 &&
                        (muis_y - 106) % 58 < 54)
                        rij = (muis_y - 106) / 58;
                    int gekozen = -1;
                    if (kolom >= 0 && rij >= 0) {
                        int wil = rij * 4 + kolom, gezien = 0;
                        for (int i = 0;
                             i < AANTAL_PROGRAMMAS; i++) {
                            if (!launchpad_past_builtin(i))
                                continue;
                            if (gezien == wil)
                                gekozen = i;
                            gezien++;
                        }
                    }
                    gfx_launchpad = 0;
                    gfx_bureaublad_teken();
                    if (gekozen >= 0) {
                        open_app = gfx_programmas[gekozen];
                        gfx_app_venster(open_app);
                        gfx_onderbalk(open_app);
                    } else {
                        open_app = 0;
                        gfx_onderbalk(0);
                    }
                }
            } else if (open_app &&
                muis_y >= venster_y + 7 &&
                muis_y < venster_y + 25 &&
                muis_x >= venster_x + VENSTER_W - 86 &&
                muis_x < venster_x + VENSTER_W - 8 &&
                (muis_x - (venster_x + VENSTER_W - 86)) % 26 < 22) {
                /* Venster plakken: < O > in titelbalk */
                venster_plak_zet(
                    (muis_x - (venster_x + VENSTER_W - 86)) / 26);
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
            } else if (open_app &&
                muis_x >= venster_x + 6 && muis_x < venster_x + 24 &&
                muis_y >= venster_y + 6 && muis_y < venster_y + 26) {
                /* Rode stoplichtknop: programma echt stoppen */
                int idx = gfx_programma_index(open_app);
                if (idx >= 0)
                    gfx_draait[idx] = 0;
                open_app = 0;
                gfx_bureaublad_teken();
                gfx_onderbalk(0);
            } else if (open_app &&
                muis_x >= venster_x + 24 && muis_x < venster_x + 42 &&
                muis_y >= venster_y + 6 && muis_y < venster_y + 26) {
                /* Gele stoplichtknop: minimaliseren, het
                 * programma blijft draaien (stipje in dock,
                 * venster in Mission Control). */
                open_app = 0;
                gfx_bureaublad_teken();
                gfx_onderbalk(0);
            } else if (open_app &&
                muis_x >= venster_x + 42 && muis_x < venster_x + 60 &&
                muis_y >= venster_y + 6 && muis_y < venster_y + 26) {
                /* Groene stoplichtknop: venster groot of
                 * weer klein, zoals op een iMac (les 3). */
                venster_zet_groot(!venster_groot);
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
            } else if (open_app && str_equal_ci(open_app, "TAKEN") &&
                       muis_x >= venster_x + 16 &&
                       muis_x < venster_x + VENSTER_W - 16 &&
                       muis_y >= venster_y + 44 &&
                       muis_y < venster_y + 44 + aantal_taken * 24 &&
                       muis_y < venster_y + 44 + 8 * 24) {
                /* Klik op een taak: afvinken of weer open.
                 * Zelfde lijst als 'klaar <nummer>'. */
                int i = (muis_y - (venster_y + 44)) / 24;
                taken_klaar[i] = !taken_klaar[i];
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
            } else if (open_app &&
                       str_equal_ci(open_app, "BOODSCHAPPEN") &&
                       muis_x >= venster_x + 16 &&
                       muis_x < venster_x + VENSTER_W - 16 &&
                       muis_y >= venster_y + 44 &&
                       muis_y < venster_y + 44 +
                                 aantal_boodschappen * 24 &&
                       muis_y < venster_y + 44 + 8 * 24) {
                /* Klik op een item: gekocht of weer open.
                 * Zelfde lijst als 'gekocht <nummer>'. */
                int i = (muis_y - (venster_y + 44)) / 24;
                boodschappen_gekocht[i] = !boodschappen_gekocht[i];
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
            } else if (open_app &&
                       str_equal_ci(open_app, "BESTANDEN") &&
                       muis_x >= venster_x + 24 &&
                       muis_x < venster_x + 194 &&
                       muis_y >= venster_y + 100 &&
                       muis_y < venster_y + 100 +
                                 gfx_aantal_mappen() * 22) {
                /* Klik op een map: erin gaan, zoals 'ga <map>' */
                gfx_ga_naar_map((muis_y - (venster_y + 100)) / 22);
                gfx_bestand_gekozen = -1;
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
            } else if (open_app &&
                       str_equal_ci(open_app, "BESTANDEN") &&
                       muis_x >= venster_x + 220 &&
                       muis_x < venster_x + VENSTER_W - 24 &&
                       muis_y >= venster_y + 100 &&
                       muis_y < venster_y + 100 +
                                 gfx_aantal_bestanden() * 22) {
                /* Klik op een bestand: inhoud tonen, zoals 'lees' */
                gfx_bestand_gekozen = gfx_bestand_index(
                    (muis_y - (venster_y + 100)) / 22);
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
            } else if (open_app &&
                       str_equal_ci(open_app, "MUZIEK") &&
                       muis_x >= venster_x + 24 &&
                       muis_x < venster_x + VENSTER_W - 24 &&
                       muis_y >= venster_y + 136 &&
                       muis_y < venster_y + 136 + 3 * 46 &&
                       (muis_y - (venster_y + 136)) % 46 < 38) {
                /* Klik op een liedje: Alissa speelt het
                 * meteen via de PC-speaker. */
                gfx_muziek_laatste =
                    (muis_y - (venster_y + 136)) / 46;
                gfx_muziek_status = 1;
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
                muis_cursor_teken();
                speel_liedje(gfx_muziek_laatste);
                gfx_muziek_status = 2;
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
            } else if (open_app &&
                       str_equal_ci(open_app, "REKEN") &&
                       muis_x >= venster_x + 24 &&
                       muis_x < venster_x + VENSTER_W - 24 &&
                       muis_y >= venster_y + 104 &&
                       muis_y < venster_y + 104 + 4 * 42 &&
                       (muis_x - (venster_x + 24)) % 104 < 96 &&
                       (muis_y - (venster_y + 104)) % 42 < 36) {
                /* Klik op een knop van de Rekenmachine */
                static const char knoppen[] = "789/456x123-0C=+";
                int kolom = (muis_x - (venster_x + 24)) / 104;
                int rij = (muis_y - (venster_y + 104)) / 42;
                gfx_reken_toets(knoppen[rij * 4 + kolom]);
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
            } else if (open_app &&
                       str_equal_ci(open_app, "SPEL") &&
                       muis_x >= venster_x + 24 &&
                       muis_x < venster_x + VENSTER_W - 24 &&
                       muis_y >= venster_y + 114 &&
                       muis_y < venster_y + 218 &&
                       (muis_x - (venster_x + 24)) % 84 < 76 &&
                       (muis_y - (venster_y + 114)) % 52 < 44) {
                /* Klik op een cijferknop in de Spel-app */
                if (!gfx_spel_geheim)
                    gfx_spel_nieuw();
                if (gfx_spel_feedback != 3) {
                    int kolom = (muis_x - (venster_x + 24)) / 84;
                    int rij = (muis_y - (venster_y + 114)) / 52;
                    int gok = rij * 5 + kolom + 1;
                    gfx_spel_laatste = gok;
                    gfx_spel_pogingen++;
                    gfx_spel_feedback =
                        gok == gfx_spel_geheim ? 3 :
                        gok < gfx_spel_geheim ? 1 : 2;
                }
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
            } else if (open_app &&
                       str_equal_ci(open_app, "SPEL") &&
                       muis_x >= venster_x + 150 &&
                       muis_x < venster_x + VENSTER_W - 150 &&
                       muis_y >= venster_y + 238 &&
                       muis_y < venster_y + 270) {
                /* Knop NIEUW SPEL */
                gfx_spel_nieuw();
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
            } else if (open_app &&
                       str_equal_ci(open_app, "KLOK") &&
                       muis_y >= venster_y + 238 &&
                       muis_y < venster_y + 270 &&
                       ((muis_x >= venster_x + 24 &&
                         muis_x < venster_x + 224) ||
                        (muis_x >= venster_x + 236 &&
                         muis_x < venster_x + VENSTER_W - 24))) {
                /* Stopwatch-knoppen in de Klok-app */
                if (muis_x < venster_x + 224) {
                    if (gfx_stopwatch_loopt) {
                        gfx_stopwatch_verstreken =
                            gfx_stopwatch_seconden();
                        gfx_stopwatch_loopt = 0;
                    } else {
                        gfx_stopwatch_start = gfx_nu_seconden();
                        gfx_stopwatch_loopt = 1;
                    }
                } else {
                    gfx_stopwatch_loopt = 0;
                    gfx_stopwatch_verstreken = 0;
                }
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
            } else if (open_app &&
                       str_equal_ci(open_app, "TEKEN") &&
                       muis_y >= venster_y + 44 &&
                       muis_y < venster_y + 76 &&
                       ((muis_x >= venster_x + 24 &&
                         muis_x < venster_x + 24 + 8 * 36) ||
                        (muis_x >= venster_x + 340 &&
                         muis_x < venster_x + VENSTER_W - 24))) {
                /* Kleur kiezen of het tekenvel wissen */
                if (muis_x >= venster_x + 340) {
                    for (int i = 0; i < TEKEN_BREED * TEKEN_HOOG; i++)
                        gfx_teken_vel[i] = 0;
                } else {
                    gfx_teken_kleur =
                        (muis_x - (venster_x + 24)) / 36;
                }
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
            } else if (open_app &&
                       str_equal_ci(open_app, "TEKEN") &&
                       muis_x >= venster_x + 24 &&
                       muis_x < venster_x + 24 + TEKEN_BREED * 6 &&
                       muis_y >= venster_y + 84 &&
                       muis_y < venster_y + 84 + TEKEN_HOOG * 6) {
                /* Eerste stip van een lijn (slepen tekent verder) */
                int cx = (muis_x - (venster_x + 24)) / 6;
                int cy = (muis_y - (venster_y + 84)) / 6;
                for (int dy = 0; dy < 2; dy++)
                    for (int dx = 0; dx < 2; dx++) {
                        int px = cx + dx, py = cy + dy;
                        if (px < TEKEN_BREED && py < TEKEN_HOOG)
                            gfx_teken_vel[py * TEKEN_BREED + px] =
                                (u8)gfx_teken_kleur;
                    }
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
            } else if (open_app &&
                       (str_equal_ci(open_app, "KALENDER") ||
                        str_equal_ci(open_app, "AGENDA")) &&
                       muis_y >= venster_y + 44 &&
                       muis_y < venster_y + 72 &&
                       ((muis_x >= venster_x + 24 &&
                         muis_x < venster_x + 68) ||
                        (muis_x >= venster_x + VENSTER_W - 68 &&
                         muis_x < venster_x + VENSTER_W - 24))) {
                /* < en > in de Kalender-app: maand bladeren */
                gfx_kal_blader(muis_x < venster_x + 100 ? -1 : 1);
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
            } else if (open_app &&
                       (str_equal_ci(open_app, "KALENDER") ||
                        str_equal_ci(open_app, "AGENDA")) &&
                       muis_x >= venster_x + 175 &&
                       muis_x < venster_x + 285 &&
                       muis_y >= venster_y + 76 &&
                       muis_y < venster_y + 96) {
                /* Knop VANDAAG in de Kalender-app */
                gfx_kal_naar_vandaag();
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
            } else if (open_app &&
                       (str_equal_ci(open_app, "KALENDER") ||
                        str_equal_ci(open_app, "AGENDA")) &&
                       muis_x >= venster_x + 24 &&
                       muis_x < venster_x + 24 + 7 * 58 &&
                       muis_y >= venster_y + 114 &&
                       muis_y < venster_y + 114 + 6 * 18) {
                /* Klik op een dag in de Kalender-app */
                static const int dagen_pm[] = {
                    31, 28, 31, 30, 31, 30,
                    31, 31, 30, 31, 30, 31
                };
                if (!gfx_kal_maand)
                    gfx_kal_naar_vandaag();
                int dagen = dagen_pm[gfx_kal_maand - 1];
                if (gfx_kal_maand == 2 &&
                    schrikkeljaar(gfx_kal_jaar))
                    dagen = 29;
                int eerste = (weekdag(gfx_kal_jaar,
                                      gfx_kal_maand, 1) + 6) % 7;
                int kolom = (muis_x - (venster_x + 24)) / 58;
                int rij = (muis_y - (venster_y + 114)) / 18;
                int dag = rij * 7 + kolom - eerste + 1;
                if (dag >= 1 && dag <= dagen)
                    gfx_kal_dag = dag;
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
            } else if (open_app &&
                       str_equal_ci(open_app, "INSTELLINGEN") &&
                       muis_x >= venster_x + 24 &&
                       muis_x < venster_x + VENSTER_W - 24 &&
                       muis_y >= venster_y + 80 &&
                       muis_y < venster_y + 80 + 4 * 42 &&
                       (muis_y - (venster_y + 80)) % 42 < 36) {
                /* Klik op een instellingenrij: kleur wordt
                 * de volgende, de rest klapt om. Zelfde
                 * instellingen als in de setup, dus
                 * 'bewaar' neemt ze mee op schijf. */
                static const char *kleuren[] = {
                    "zwart", "blauw", "groen", "cyaan",
                    "rood", "paars", "bruin"
                };
                int rij = (muis_y - (venster_y + 80)) / 42;
                if (rij == 0) {
                    int nu = 0;
                    for (int i = 0; i < 7; i++)
                        if (str_equal_ci(kleur_naam, kleuren[i]))
                            nu = i;
                    int volgende = (nu + 1) % 7;
                    attr_bg = (u8)(volgende << 4);
                    attr_text = (u8)(attr_bg | 0x0f);
                    attr_soft = (u8)(attr_bg | 0x07);
                    kopieer_tekst(kleur_naam, kleuren[volgende],
                                  sizeof(kleur_naam));
                } else if (rij == 1) {
                    wil_muziek = !wil_muziek;
                } else if (rij == 2) {
                    wil_grapjes = !wil_grapjes;
                } else {
                    vrouwenstem = !vrouwenstem;
                }
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
            } else if (open_app &&
                       str_equal_ci(open_app, "ALISSA") &&
                       muis_x >= venster_x + 24 &&
                       muis_x < venster_x + 24 + 4 * 104 &&
                       muis_y >= venster_y + 184 &&
                       muis_y < venster_y + 216 &&
                       (muis_x - (venster_x + 24)) % 104 < 96) {
                /* Klik op een woord: Alissa antwoordt meteen */
                static const char *woorden[] = {
                    "tijd", "datum", "taken", "grap"
                };
                gfx_chat_vraag_stel(
                    woorden[(muis_x - (venster_x + 24)) / 104]);
                gfx_bureaublad_teken();
                gfx_app_venster(open_app);
                gfx_onderbalk(open_app);
            } else if (open_app &&
                       muis_x >= venster_x &&
                       muis_x < venster_x + VENSTER_W &&
                       muis_y >= venster_y &&
                       muis_y < venster_y + 22 &&
                       !venster_groot) {
                /* Titelbalk vastpakken: venster slepen
                 * (een groot venster blijft staan tot je
                 * het met de groene knop weer klein maakt) */
                sleept = 1;
                sleep_dx = muis_x - venster_x;
                sleep_dy = muis_y - venster_y;
            } else if (naam && str_equal_ci(naam, "CENTRUM")) {
                /* Datum/klok rechts in de menubalk:
                 * Bedieningspaneel met schakelaars. */
                gfx_centrum = 1;
                gfx_centrum_melding[0] = '\0';
                open_app = 0;
                gfx_bureaublad_teken();
                gfx_onderbalk(0);
            } else if (naam && str_equal_ci(naam, "BIBLIOTHEEK")) {
                /* MIJN APPS in de menubalk: bibliotheek
                 * met je eigen programma's als kaarten. */
                gfx_bibliotheek = 1;
                gfx_bibliotheek_melding[0] = '\0';
                open_app = 0;
                gfx_bureaublad_teken();
                gfx_onderbalk(0);
            } else if (naam && str_equal_ci(naam, "STUDIO")) {
                /* STUDIO in de menubalk: Alissa Studio
                 * met je programma regel voor regel. */
                gfx_studio = 1;
                gfx_studio_melding[0] = '\0';
                open_app = 0;
                gfx_bureaublad_teken();
                gfx_onderbalk(0);
            } else if (naam && str_equal_ci(naam, "WINKEL")) {
                /* WINKEL in de menubalk: Programmawinkel
                 * om programma's te installeren. */
                gfx_winkel = 1;
                gfx_winkel_melding[0] = '\0';
                open_app = 0;
                gfx_bureaublad_teken();
                gfx_onderbalk(0);
            } else if (naam && str_equal_ci(naam, "MONITOR")) {
                /* MONITOR in de menubalk: Activiteiten-
                 * monitor met draaiende programma's. */
                gfx_monitor = 1;
                open_app = 0;
                gfx_bureaublad_teken();
                gfx_onderbalk(0);
            } else if (naam && str_equal_ci(naam, "ZOEK")) {
                /* ZOEK in de menubalk: Spotlight met
                 * zoekvenster over het bureaublad. */
                gfx_spotlight = 1;
                gfx_spotlight_zoek[0] = '\0';
                gfx_spotlight_keuze = 0;
                open_app = 0;
                gfx_bureaublad_teken();
                gfx_onderbalk(0);
            } else if (naam && str_equal_ci(naam, "MISSIE")) {
                /* MISSIE in de menubalk: Mission Control met
                 * alle draaiende programma's als vensters. */
                gfx_missie = 1;
                open_app = 0;
                gfx_bureaublad_teken();
                gfx_onderbalk(0);
            } else if (naam && str_equal_ci(naam, "PROGRAMMAS")) {
                /* PROGRAMMA'S in de menubalk: Launchpad met
                 * alle programma's als grote iconen. */
                gfx_launchpad = 1;
        gfx_launchpad_zoek[0] = '\0';
                open_app = 0;
                gfx_bureaublad_teken();
                gfx_onderbalk(0);
            } else if (naam && !str_equal_ci(naam, "MENUBALK") &&
                       (!open_app || muis_y >= 368 ||
                        muis_x < venster_x ||
                        muis_x >= venster_x + VENSTER_W ||
                        muis_y < venster_y ||
                        muis_y >= venster_y + VENSTER_H)) {
                /* App openen (of wisselen via het dock).
                 * Eerst bureaublad opnieuw, zodat het oude
                 * venster weg is, dan het nieuwe venster. */
                if (open_app)
                    gfx_bureaublad_teken();
                open_app = naam;
                gfx_app_venster(naam);
                gfx_onderbalk(open_app);
            } else if (!open_app) {
                gfx_melding("GEKLIKT OP BUREAUBLAD - NIKS GEKOZEN");
            }
            muis_cursor_teken();
        }
        muis_knoppen = knoppen;
    }
    muis_cursor_wis();
    muis_stop();
}

static void gfx_bureaublad_teken(void)
{
    static const char *dagen_kort[] = {
        "ZO", "MA", "DI", "WO", "DO", "VR", "ZA"
    };
    static const char *maanden_kort[] = {
        "JAN", "FEB", "MRT", "APR", "MEI", "JUN",
        "JUL", "AUG", "SEP", "OKT", "NOV", "DEC"
    };
    static const int dagen_per_maand[] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };
    struct rtc t;
    rtc_lees(&t);
    char regel[64];
    int n;

    /* Achtergrond zoals een iMac-bureaublad (les 15),
     * te kiezen sinds les 5 van 10: oceaan (diep
     * blauw, teal en paars), zonsondergang (oranje
     * en roze), bos (groen) en metal (zwart met
     * rode gloed). Altijd met gloedbollen en een
     * zachte diagonale lichtband. */
    for (int y = 0; y < GFX_HOOG; y++)
        for (int x = 0; x < GFX_BREED; x++) {
            int r, g, b, dx, dy, gloed;
            if (achtergrond_thema == 1) {   /* zonsondergang */
                r = 62 + y * 96 / GFX_HOOG + x * 22 / GFX_BREED;
                g = 26 + y * 44 / GFX_HOOG;
                b = 78 - y * 42 / GFX_HOOG;
                dx = x - 470; dy = y - 130;
                gloed = 92 - (dx * dx + dy * dy) / 650;
                if (gloed > 0) { r += gloed; g += gloed / 2; }
                dx = x - 130; dy = y - 380;
                gloed = 58 - (dx * dx + dy * dy) / 800;
                if (gloed > 0) { r += gloed; b += gloed / 2; }
                dx = x - 320; dy = y - 240;
                gloed = 36 - (dx * dx + dy * dy) / 1100;
                if (gloed > 0) { r += gloed; g += gloed / 3; }
            } else if (achtergrond_thema == 2) {    /* bos */
                r = 8 + x * 14 / GFX_BREED;
                g = 42 + y * 52 / GFX_HOOG;
                b = 26 + (GFX_BREED - x) * 20 / GFX_BREED;
                dx = x - 130; dy = y - 110;
                gloed = 62 - (dx * dx + dy * dy) / 700;
                if (gloed > 0) { g += gloed; b += gloed / 3; }
                dx = x - 530; dy = y - 370;
                gloed = 50 - (dx * dx + dy * dy) / 800;
                if (gloed > 0) { r += gloed / 2; g += gloed; }
                dx = x - 330; dy = y - 215;
                gloed = 38 - (dx * dx + dy * dy) / 1100;
                if (gloed > 0) { g += gloed; b += gloed / 2; }
            } else if (achtergrond_thema == 3) {    /* metal */
                int grijs = 14 + y * 24 / GFX_HOOG +
                            x * 10 / GFX_BREED;
                r = grijs; g = grijs; b = grijs + 4;
                dx = x - 530; dy = y - 370;
                gloed = 74 - (dx * dx + dy * dy) / 750;
                if (gloed > 0) { r += gloed; }
                dx = x - 130; dy = y - 110;
                gloed = 40 - (dx * dx + dy * dy) / 800;
                if (gloed > 0) { r += gloed; g += gloed;
                                  b += gloed; }
                dx = x - 330; dy = y - 215;
                gloed = 26 - (dx * dx + dy * dy) / 1100;
                if (gloed > 0) { r += gloed; }
            } else if (achtergrond_thema == 4) {    /* regenboog */
                static const int rb[6][3] = {
                    { 150, 40, 50 }, { 170, 90, 30 },
                    { 160, 140, 30 }, { 40, 130, 70 },
                    { 40, 90, 160 }, { 100, 60, 150 }
                };
                int band2 = (x + y) * 6 / (GFX_BREED + GFX_HOOG);
                if (band2 > 5) band2 = 5;
                r = rb[band2][0] + y * 30 / GFX_HOOG;
                g = rb[band2][1] + y * 20 / GFX_HOOG;
                b = rb[band2][2] + y * 30 / GFX_HOOG;
                dx = x - 320; dy = y - 220;
                gloed = 34 - (dx * dx + dy * dy) / 1100;
                if (gloed > 0) { r += gloed; g += gloed;
                                  b += gloed; }
            } else if (achtergrond_thema == 5) {    /* nacht */
                r = 6 + y * 10 / GFX_HOOG;
                g = 10 + y * 14 / GFX_HOOG;
                b = 30 + y * 34 / GFX_HOOG;
                if (((x * 37 + y * 91) % 997) < 3) {
                    r += 170; g += 170; b += 150;
                }
                dx = x - 540; dy = y - 90;
                gloed = 90 - (dx * dx + dy * dy) / 260;
                if (gloed > 0) { r += gloed; g += gloed;
                                  b += gloed / 2; }
                dx = x - 140; dy = y - 380;
                gloed = 36 - (dx * dx + dy * dy) / 900;
                if (gloed > 0) { g += gloed / 2; b += gloed; }
            } else {                                /* oceaan */
                r = 14 + x * 26 / GFX_BREED;
                g = 24 + y * 34 / GFX_HOOG;
                b = 58 + (GFX_BREED - x) * 46 / GFX_BREED;
                dx = x - 130; dy = y - 110;
                gloed = 64 - (dx * dx + dy * dy) / 700;
                if (gloed > 0) { g += gloed; b += gloed / 2; }
                dx = x - 530; dy = y - 370;
                gloed = 58 - (dx * dx + dy * dy) / 800;
                if (gloed > 0) { r += gloed; b += gloed / 2; }
                dx = x - 330; dy = y - 215;
                gloed = 40 - (dx * dx + dy * dy) / 1100;
                if (gloed > 0) { r += gloed / 3; g += gloed / 2;
                                  b += gloed; }
            }
            int band = x + y * 2;
            if (band > 620 && band < 760) {
                int extra = 14 - (band - 690 < 0
                                  ? 690 - band : band - 690) / 6;
                if (extra > 0) { r += extra; g += extra;
                                 b += extra; }
            }
            if (r > 255) r = 255;
            if (g > 255) g = 255;
            if (b > 255) b = 255;
            gfx_fb[y * GFX_BREED + x] =
                (u32)((r << 16) | (g << 8) | b);
        }

    /* Patroon over de achtergrond (les 5 van 30):
     * stippen, strepen of raster, zacht lichter. */
    if (uiterlijk[14]) {
        int stap = uiterlijk[42] == 1 ? 18
                 : uiterlijk[42] == 2 ? 44 : 30;
        for (int y = 27; y < 440; y++)
            for (int x = 0; x < GFX_BREED; x++) {
                int raak = uiterlijk[14] == 1
                    ? (x % stap < 2 && y % stap < 2)
                    : uiterlijk[14] == 2
                    ? ((x + y) % (stap + 6) < 2)
                    : (x % (stap + 6) == 0 ||
                       y % (stap + 6) == 0);
                if (raak)
                    gfx_fb[y * GFX_BREED + x] =
                        uiterlijk[41] == 1 ? 0x00ffffff
                        : uiterlijk[41] == 2 ? GFX_ACCENT
                        : uiterlijk[41] == 3 ? 0x00ffe060
                        : gfx_lichter(
                              gfx_fb[y * GFX_BREED + x],
                              22);
            }
    }

    /* Menubalk bovenaan, zoals macOS: licht met
     * kleurverloop en het echte Coldmania-logo
     * (dik zwart hexagram met klavertjevier). */
    for (int rij = 0; rij < 26; rij++) {
        int r, g, b;
        if (thema_mode == 1) {          /* donker */
            int licht = 46 - rij / 2;
            r = licht; g = licht + 4; b = licht + 14;
        } else if (thema_mode == 2) {   /* metal */
            int licht = 34 - rij / 2;
            r = licht + 18; g = licht; b = licht + 2;
        } else {                        /* licht */
            int licht = 246 - rij;
            r = licht; g = licht; b = licht + 4;
        }
        if (uiterlijk[4] == 1) {
            u32 licht_accent = gfx_lichter(GFX_ACCENT, 110);
            r = (int)((licht_accent >> 16) & 0xff);
            g = (int)((licht_accent >> 8) & 0xff);
            b = (int)(licht_accent & 0xff);
        } else if (uiterlijk[4] == 2) {
            r = 34 - rij / 2; g = r + 4; b = r + 14;
        } else if (uiterlijk[4] == 3) {
            r = 246 - rij; g = r; b = r + 4;
        }
        gfx_vlak(0, rij, GFX_BREED, 1,
                 (u32)((r << 16) | (g << 8) | b));
    }
    gfx_vlak(0, 26, GFX_BREED, 1,
             thema_mode ? GFX_ACCENT : 0x009a9aa8);
    /* Licht tegeltje achter het logo, zodat het echte
     * zwarte logo ook in donker/metal zichtbaar blijft */
    if (uiterlijk[30]) {                /* menulogo */
        gfx_rond_vlak(6, 3, 22, 20, 6, 0x00eef0f4);
        gfx_logo_teken(17, 13, 10, 1, 0x00111111,
                       0x00eef0f4);
    }
    gfx_tekst_links(34, 6, "GEERT", 2, GFX_TEKST);
    /* Menulabels (les 14 van 30): namen in de
     * menubalk aan of uit; klikzones blijven. */
    if (uiterlijk[23]) {
    gfx_tekst_links(97, 10, "MIJN APPS", 1, GFX_ACCENT);
    gfx_tekst_links(158, 10, "WINKEL", 1, GFX_ACCENT);
    gfx_lijn(210, 15, 215, 8, 1, GFX_ACCENT);
    gfx_lijn(215, 8, 219, 19, 1, GFX_ACCENT);
    gfx_lijn(219, 19, 224, 13, 1, GFX_ACCENT);
    gfx_tekst_links(228, 10, "MONITOR", 1, GFX_ACCENT);
    gfx_tekst_links(282, 10, "PROGRAMMA'S", 1, GFX_ACCENT);
    gfx_tekst_links(364, 10, "MISSIE", 1, GFX_ACCENT);
    gfx_schijf(416, 11, 5, GFX_ACCENT);
    gfx_schijf(416, 11, 3, GFX_BALK);
    gfx_lijn(420, 15, 424, 19, 1, GFX_ACCENT);
    gfx_tekst_links(428, 10, "ZOEK", 1, GFX_ACCENT);
    gfx_tekst_links(462, 10, "STUDIO", 1, GFX_ACCENT);
    }
    if (t.month >= 1 && t.month <= 12) {
        /* Datumstijl (les 8 van 30): kort, lang of
         * cijfers. Klokformaat (les 7): 24 of 12 uur. */
        static const char *dagen_vol[] = {
            "ZONDAG", "MAANDAG", "DINSDAG", "WOENSDAG",
            "DONDERDAG", "VRIJDAG", "ZATERDAG"
        };
        static const char *maanden_vol[] = {
            "JANUARI", "FEBRUARI", "MAART", "APRIL",
            "MEI", "JUNI", "JULI", "AUGUSTUS",
            "SEPTEMBER", "OKTOBER", "NOVEMBER", "DECEMBER"
        };
        if (uiterlijk[17] == 1) {
            n = voeg_toe(regel, 0,
                dagen_vol[weekdag(t.year, t.month, t.day)]);
            n = voeg_toe(regel, n, " ");
            n = voeg_getal_toe(regel, n, t.day);
            n = voeg_toe(regel, n, " ");
            n = voeg_toe(regel, n, maanden_vol[t.month - 1]);
        } else if (uiterlijk[17] == 2) {
            n = voeg_twee_toe(regel, 0, t.day);
            n = voeg_toe(regel, n, "/");
            n = voeg_twee_toe(regel, n, t.month);
            n = voeg_toe(regel, n, "/");
            n = voeg_getal_toe(regel, n, t.year);
        } else {
            n = voeg_toe(regel, 0,
                dagen_kort[weekdag(t.year, t.month, t.day)]);
            n = voeg_toe(regel, n, " ");
            n = voeg_getal_toe(regel, n, t.day);
            n = voeg_toe(regel, n, " ");
            n = voeg_toe(regel, n, maanden_kort[t.month - 1]);
        }
        n = voeg_toe(regel, n, "  ");
        if (uiterlijk[16] == 1) {
            int uur12 = t.hour % 12;
            if (!uur12) uur12 = 12;
            n = voeg_getal_toe(regel, n, uur12);
        } else
            n = voeg_twee_toe(regel, n, t.hour);
        n = voeg_toe(regel, n, ":");
        n = voeg_twee_toe(regel, n, t.min);
        if (uiterlijk[6]) {
            n = voeg_toe(regel, n, ":");
            n = voeg_twee_toe(regel, n, t.sec);
        }
        if (uiterlijk[16] == 1)
            n = voeg_toe(regel, n, t.hour < 12 ? " AM" : " PM");
        int pill_w = gfx_tekst_breedte(regel, 1) + 18;
        if (uiterlijk[31]) {            /* klokpil */
            gfx_rond_vlak(GFX_BREED - pill_w - 8, 4,
                          pill_w, 18, 9, 0x00ffffff);
            gfx_rond_vlak(GFX_BREED - pill_w - 7, 5,
                          pill_w - 2, 16, 8, 0x00e8ecf4);
        }
        gfx_tekst_links(GFX_BREED -
                        gfx_tekst_breedte(regel, 1) - 17,
                        10, regel, 1,
                        uiterlijk[31] ? 0x00182838
                                      : GFX_TEKST);
    }

    if (gfx_studio) {
        /* Alissa Studio (nieuwe reeks les 2 van 10):
         * frosted venster zoals op een iMac, links je
         * programma's, rechts het gekozen programma
         * regel voor regel in een donker codevenster,
         * met het echte Coldmania-logo en regenboog. */
        for (int y = 27; y < 440; y++)
            for (int x = 0; x < GFX_BREED; x++) {
                u32 kleur = gfx_fb[y * GFX_BREED + x];
                int r = (int)((kleur >> 16) & 0xff) / 3 + 6;
                int g = (int)((kleur >> 8) & 0xff) / 3 + 10;
                int b = (int)(kleur & 0xff) / 3 + 20;
                gfx_fb[y * GFX_BREED + x] =
                    (u32)((r << 16) | (g << 8) | b);
            }
        gfx_rond_vlak(68, 49, 512, 380, 16, 0x00040810);
        gfx_rond_vlak(63, 41, 514, 382, 17, GFX_RAND);
        gfx_rond_vlak(64, 42, 512, 380, 16, 0x00eef1f6);
        gfx_rond_vlak(64, 42, 512, 52, 16, 0x00f8fafc);
        gfx_vlak(64, 78, 512, 16, 0x00f8fafc);
        {
            static const u32 strip[] = {
                0x00e04040, 0x00e08030, 0x00e0c040,
                0x0040c060, 0x0040a0e0, 0x007040c0
            };
            for (int i = 0; i < 6; i++)
                gfx_vlak(64 + i * 86, 94, i == 5 ? 82 : 86,
                         4, strip[i]);
        }
        gfx_logo_teken(96, 68, 17, 2, 0x00111111, 0x00f8fafc);
        gfx_tekst(322, 49, "ALISSA STUDIO", 3, 0x00ffffff);
        gfx_tekst(320, 48, "ALISSA STUDIO", 3, GFX_TEKST);
        int aantal = gfx_eigen_aantal();
        if (gfx_studio_keuze >= aantal)
            gfx_studio_keuze = aantal ? aantal - 1 : 0;
        if (gfx_studio_melding[0]) {
            gfx_rond_vlak(150, 102, 340, 16, 8, 0x00dff2df);
            gfx_tekst_max(320, 106, gfx_studio_melding,
                          56, 1, 0x001c5c2e);
        } else {
            gfx_tekst(320, 104,
                      "VARIABELEN, HERHAAL, ALS, VRAAG, ZOLANG, DRAAI",
                      1, GFX_ZACHT);
        }
        /* Links: je programma's als pillen */
        gfx_tekst_links(84, 120, "JOUW PROGRAMMA'S", 1,
                        GFX_ZACHT);
        if (!aantal) {
            gfx_tekst_links(84, 140, "NOG GEEN", 1, GFX_TEKST);
            gfx_tekst_links(84, 154, "PROGRAMMA.", 1, GFX_TEKST);
            gfx_tekst_links(84, 176, "KLIK VOORBEELD", 1,
                            GFX_ZACHT);
            gfx_tekst_links(84, 190, "EN ALISSA MAAKT", 1,
                            GFX_ZACHT);
            gfx_tekst_links(84, 204, "GROET VOOR JE.", 1,
                            GFX_ZACHT);
        }
        for (int i = 0; i < aantal && i < 6; i++) {
            int py = 130 + i * 36;
            int gekozen = i == gfx_studio_keuze;
            gfx_rond_vlak(84, py, 140, 30, 10,
                          gekozen ? GFX_ACCENT : 0x00ffffff);
            const char *vol = gfx_eigen_naam(i);
            char naam[24];
            int lengte = str_len(vol);
            if (lengte > 10)
                lengte -= 10;
            int j = 0;
            while (j < lengte && j < 23) {
                naam[j] = vol[j];
                j++;
            }
            naam[j] = '\0';
            gfx_tekst_max(154, py + 11, naam, 20, 1,
                          gekozen ? 0x00ffffff : GFX_TEKST);
        }
        /* Rechts: donker codevenster met regels */
        gfx_rond_vlak(236, 120, 324, 196, 12, 0x00081018);
        gfx_rond_vlak(236, 118, 324, 196, 12, 0x00141c2c);
        gfx_schijf(252, 132, 5, 0x00e04040);
        gfx_schijf(268, 132, 5, 0x00e0c040);
        gfx_schijf(284, 132, 5, 0x0040c060);
        const char *regels = aantal
            ? gfx_eigen_inhoud(gfx_studio_keuze)
            : "zet naam = Geert; zeg Hallo $naam; "
              "herhaal 3 zeg Hoera";
        gfx_tekst_links(300, 128,
                        aantal ? "JOUW PROGRAMMA"
                               : "VOORBEELD: GROET",
                        1, 0x0090a8c8);
        {
            char kopie[64];
            kopieer_tekst(kopie, regels, sizeof(kopie));
            int begin = 0, lijn = 0;
            for (int i = 0; lijn < 7; i++) {
                if (kopie[i] == ';' || kopie[i] == '\0') {
                    char einde = kopie[i];
                    kopie[i] = '\0';
                    const char *regel = kopie + begin;
                    while (*regel == ' ')
                        regel++;
                    if (*regel) {
                        char nr[4];
                        int m = voeg_getal_toe(nr, 0, lijn + 1);
                        nr[m++] = '.';
                        nr[m] = '\0';
                        gfx_tekst_links(252, 152 + lijn * 22,
                                        nr, 1, 0x0040c060);
                        /* Kleur per soort regel (les 9),
                         * zoals in echte codeprogramma's. */
                        char eerste[24];
                        eerste_woord(regel, eerste,
                                     sizeof(eerste));
                        u32 regelkleur = 0x00e8f0ff;
                        if (str_equal_ci(eerste, "zet"))
                            regelkleur = 0x0060b0ff;
                        else if (str_equal_ci(eerste, "zeg"))
                            regelkleur = 0x0060e090;
                        else if (str_equal_ci(eerste, "herhaal"))
                            regelkleur = 0x00ffb060;
                        else if (str_equal_ci(eerste, "als") ||
                                 str_equal_ci(eerste, "anders"))
                            regelkleur = 0x00c090ff;
                        else if (str_equal_ci(eerste, "vraag"))
                            regelkleur = 0x00ff90c0;
                        else if (str_equal_ci(eerste, "zolang"))
                            regelkleur = 0x00ffe060;
                        else if (str_equal_ci(eerste, "draai"))
                            regelkleur = 0x0040e0e0;
                        gfx_tekst_max(282, 152 + lijn * 22,
                                      regel, 44, 1,
                                      regelkleur);
                        lijn++;
                    }
                    if (!einde)
                        break;
                    begin = i + 1;
                }
            }
        }
        /* Knoppen: TERUG - DRAAI - VOORBEELD */
        gfx_rond_vlak(84, 330, 140, 36, 12, 0x00e8e8ee);
        gfx_tekst(154, 344, "TERUG", 1, GFX_TEKST);
        if (aantal) {
            gfx_rond_vlak(236, 330, 150, 36, 12, 0x00208040);
            gfx_tekst(311, 344, "DRAAI", 1, 0x00ffffff);
        }
        gfx_rond_vlak(398, 330, 162, 36, 12, GFX_ACCENT);
        gfx_tekst(479, 344, "VOORBEELD", 1, 0x00ffffff);
        gfx_tekst(320, 396,
                  "DRAAI GROET - PROGRAMMA'S DRAAIEN ELKAAR",
                  1, GFX_ZACHT);
        return;
    }

    if (gfx_bibliotheek) {
        /* Mijn programma's (nieuwe reeks les 1 van 10):
         * frosted venster over het bureaublad met al
         * je eigen en geinstalleerde programma's als
         * kleurrijke kaarten, het echte Coldmania-logo
         * en een regenboogstrip onder de kop. DRAAI
         * voert uit in tekst, WIS haalt weg. */
        for (int y = 27; y < 440; y++)
            for (int x = 0; x < GFX_BREED; x++) {
                u32 kleur = gfx_fb[y * GFX_BREED + x];
                int r = (int)((kleur >> 16) & 0xff) / 3 + 8;
                int g = (int)((kleur >> 8) & 0xff) / 3 + 14;
                int b = (int)(kleur & 0xff) / 3 + 18;
                gfx_fb[y * GFX_BREED + x] =
                    (u32)((r << 16) | (g << 8) | b);
            }
        gfx_rond_vlak(68, 49, 512, 380, 16, 0x00040810);
        gfx_rond_vlak(63, 41, 514, 382, 17, GFX_RAND);
        gfx_rond_vlak(64, 42, 512, 380, 16, 0x00eef1f6);
        gfx_rond_vlak(64, 42, 512, 52, 16, 0x00f8fafc);
        gfx_vlak(64, 78, 512, 16, 0x00f8fafc);
        /* Regenboogstrip, zoals een kleurrijk dock */
        {
            static const u32 strip[] = {
                0x00e04040, 0x00e08030, 0x00e0c040,
                0x0040c060, 0x0040a0e0, 0x007040c0
            };
            for (int i = 0; i < 6; i++)
                gfx_vlak(64 + i * 86, 94, i == 5 ? 82 : 86,
                         4, strip[i]);
        }
        gfx_logo_teken(96, 68, 17, 2, 0x00111111, 0x00f8fafc);
        gfx_tekst(322, 49, "MIJN PROGRAMMA'S", 3, 0x00ffffff);
        gfx_tekst(320, 48, "MIJN PROGRAMMA'S", 3, GFX_TEKST);
        int aantal = gfx_eigen_aantal();
        if (gfx_bibliotheek_melding[0]) {
            gfx_rond_vlak(150, 102, 340, 16, 8, 0x00dff2df);
            gfx_tekst_max(320, 106, gfx_bibliotheek_melding,
                          56, 1, 0x001c5c2e);
        } else {
            n = voeg_getal_toe(regel, 0, aantal);
            n = voeg_toe(regel, n, " VAN JOU - ");
            n = voeg_getal_toe(regel, n,
                               gfx_winkel_aantal_geinstalleerd());
            n = voeg_toe(regel, n, " UIT DE WINKEL - ");
            n = voeg_getal_toe(regel, n, gfx_aantal_draait());
            n = voeg_toe(regel, n, " DRAAIEN NU");
            gfx_tekst(320, 104, regel, 1, GFX_ZACHT);
        }
        if (!aantal) {
            gfx_logo_teken(320, 190, 44, 5, 0x00111111,
                           0x00eef1f6);
            gfx_tekst(320, 248, "NOG GEEN EIGEN PROGRAMMA'S",
                      2, GFX_TEKST);
            gfx_tekst(320, 272,
                      "INSTALLEER ER EEN IN DE WINKEL, OF MAAK",
                      1, GFX_ZACHT);
            gfx_tekst(320, 284,
                      "ER ZELF EEN: MAAK PROGRAMMA OCHTEND ...",
                      1, GFX_ZACHT);
            gfx_rond_vlak(220, 300, 200, 34, 12, GFX_ACCENT);
            gfx_tekst(320, 312, "NAAR DE WINKEL", 1, 0x00ffffff);
            gfx_tekst(320, 396,
                      "BEWAAR ZET JE PROGRAMMA'S OP SCHIJF",
                      1, GFX_ZACHT);
            return;
        }
        {
            int tonen = aantal < 6 ? aantal : 6;
            for (int i = 0; i < tonen; i++) {
                int cx = 84 + (i % 2) * 244;
                int cy = 118 + (i / 2) * 88;
                const char *vol = gfx_eigen_naam(i);
                char naam[24];
                int lengte = str_len(vol);
                if (lengte > 10)
                    lengte -= 10;       /* .programma eraf */
                int j = 0;
                while (j < lengte && j < 23) {
                    char c = vol[j];
                    if (c >= 'a' && c <= 'z')
                        c = (char)(c - 'a' + 'A');
                    naam[j++] = c;
                }
                naam[j] = '\0';
                int uit_winkel = 0;
                for (int w = 0; w < AANTAL_WINKEL; w++)
                    if (str_equal_ci(naam, winkel_titels[w]) &&
                        gfx_winkel_geinstalleerd(w))
                        uit_winkel = 1;
                u32 kleur = icoon_kleur_voor(naam, i);
                gfx_rond_vlak(cx, cy + 2, 228, 76, 12,
                              0x00d4dce8);
                gfx_rond_vlak(cx, cy, 228, 76, 12, 0x00ffffff);
                gfx_rond_vlak(cx + 10, cy + 10, 44, 44, 11,
                              gfx_lichter(kleur, -60));
                gfx_rond_vlak(cx + 10, cy + 9, 44, 44, 11,
                              kleur);
                gfx_rond_vlak(cx + 13, cy + 12, 38, 18, 8,
                              gfx_lichter(kleur, 55));
                char letter[2] = { naam[0], '\0' };
                gfx_tekst(cx + 33, cy + 21, letter, 3,
                          0x00ffffff);
                gfx_tekst(cx + 32, cy + 20, letter, 3,
                          0x00ffffff);
                gfx_tekst_max(cx + 64, cy + 10, naam, 13, 2,
                              GFX_TEKST);
                gfx_tekst_links(cx + 64, cy + 28,
                                uit_winkel
                                    ? "UIT DE PROGRAMMAWINKEL"
                                    : "ZELF GEMAAKT DOOR JOU",
                                1, GFX_ZACHT);
                gfx_rond_vlak(cx + 64, cy + 46, 84, 24, 9,
                              0x00e8e8ee);
                gfx_tekst(cx + 106, cy + 53, "WIS", 1,
                          0x00c03030);
                gfx_rond_vlak(cx + 156, cy + 46, 64, 24, 9,
                              0x00208040);
                gfx_tekst(cx + 188, cy + 53, "DRAAI", 1,
                          0x00ffffff);
            }
            if (aantal > 6) {
                n = voeg_toe(regel, 0, "+ ");
                n = voeg_getal_toe(regel, n, aantal - 6);
                n = voeg_toe(regel, n,
                             " MEER - TYP EIGENPROGRAMMAS");
                gfx_tekst(320, 396, regel, 1, GFX_ZACHT);
            } else {
                gfx_tekst(320, 396,
                          "DRAAI = UITVOEREN - BEWAAR = SCHIJF",
                          1, GFX_ZACHT);
            }
        }
        return;
    }

    if (gfx_winkel) {
        /* Programmawinkel (les 20): frosted venster
         * over het bureaublad, zoals een App Store op
         * een iMac, met het echte Coldmania-logo en
         * een kaart per programma. INSTALLEER zet
         * een echt eigen programma neer, DRAAI voert
         * het uit en VERWIJDER haalt het weer weg. */
        for (int y = 27; y < 440; y++)
            for (int x = 0; x < GFX_BREED; x++) {
                u32 kleur = gfx_fb[y * GFX_BREED + x];
                int r = (int)((kleur >> 16) & 0xff) / 3 + 10;
                int g = (int)((kleur >> 8) & 0xff) / 3 + 6;
                int b = (int)(kleur & 0xff) / 3 + 16;
                gfx_fb[y * GFX_BREED + x] =
                    (u32)((r << 16) | (g << 8) | b);
            }
        gfx_rond_vlak(68, 49, 512, 380, 16, 0x00040810);
        gfx_rond_vlak(63, 41, 514, 382, 17, GFX_RAND);
        gfx_rond_vlak(64, 42, 512, 380, 16, 0x00eef1f6);
        gfx_rond_vlak(64, 42, 512, 52, 16, 0x00f8fafc);
        gfx_vlak(64, 78, 512, 16, 0x00f8fafc);
        gfx_logo_teken(96, 68, 17, 2, 0x00111111, 0x00f8fafc);
        gfx_tekst(322, 49, "PROGRAMMAWINKEL", 3, 0x00ffffff);
        gfx_tekst(320, 48, "PROGRAMMAWINKEL", 3, GFX_TEKST);
        if (gfx_winkel_melding[0]) {
            gfx_rond_vlak(170, 80, 300, 16, 8, 0x00dff2df);
            gfx_tekst_max(320, 84, gfx_winkel_melding, 56, 1,
                          0x001c5c2e);
        } else {
            n = voeg_getal_toe(regel, 0,
                               gfx_winkel_aantal_geinstalleerd());
            n = voeg_toe(regel, n, " VAN ");
            n = voeg_getal_toe(regel, n, AANTAL_WINKEL);
            n = voeg_toe(regel, n,
                         " GEINSTALLEERD - GRATIS, VAN ALISSA");
            gfx_tekst(320, 84, regel, 1, GFX_ZACHT);
        }
        for (int i = 0; i < AANTAL_WINKEL; i++) {
            int cx = 84 + (i % 2) * 244;
            int cy = 118 + (i / 2) * 88;
            u32 kleur = winkel_kleuren[i];
            int geinstalleerd = gfx_winkel_geinstalleerd(i);
            gfx_rond_vlak(cx, cy + 2, 228, 76, 12, 0x00d4dce8);
            gfx_rond_vlak(cx, cy, 228, 76, 12, 0x00ffffff);
            gfx_rond_vlak(cx + 10, cy + 10, 44, 44, 11,
                          gfx_lichter(kleur, -60));
            gfx_rond_vlak(cx + 10, cy + 9, 44, 44, 11, kleur);
            gfx_rond_vlak(cx + 13, cy + 12, 38, 18, 8,
                          gfx_lichter(kleur, 55));
            char letter[2] = { winkel_titels[i][0], '\0' };
            gfx_tekst(cx + 33, cy + 21, letter, 3, 0x00ffffff);
            gfx_tekst(cx + 32, cy + 20, letter, 3, 0x00ffffff);
            gfx_tekst_links(cx + 64, cy + 10, winkel_titels[i],
                            2, GFX_TEKST);
            gfx_tekst_max(cx + 64, cy + 28, winkel_uitleg[i],
                          27, 1, GFX_ZACHT);
            if (geinstalleerd) {
                gfx_rond_vlak(cx + 64, cy + 46, 84, 24, 9,
                              0x00e8e8ee);
                gfx_tekst(cx + 106, cy + 53, "VERWIJDER", 1,
                          0x00c03030);
                gfx_rond_vlak(cx + 156, cy + 46, 64, 24, 9,
                              0x00208040);
                gfx_tekst(cx + 188, cy + 53, "DRAAI", 1,
                          0x00ffffff);
            } else {
                gfx_rond_vlak(cx + 116, cy + 46, 104, 24, 9,
                              GFX_ACCENT);
                gfx_tekst(cx + 168, cy + 53, "INSTALLEER", 1,
                          0x00ffffff);
            }
        }
        gfx_tekst(320, 396,
                  "GEINSTALLEERD = EIGEN PROGRAMMA - BEWAAR = SCHIJF",
                  1, GFX_ZACHT);
        return;
    }

    if (gfx_monitor) {
        /* Activiteitenmonitor (les 19): frosted venster
         * over het bureaublad met echte gegevens:
         * draaiende programma's, hoe vaak gestart en
         * eigen programma's. Klik rij = wisselen,
         * STOP = stoppen, STOP ALLES = alles stoppen. */
        for (int y = 27; y < 440; y++)
            for (int x = 0; x < GFX_BREED; x++) {
                u32 kleur = gfx_fb[y * GFX_BREED + x];
                int r = (int)((kleur >> 16) & 0xff) / 3;
                int g = (int)((kleur >> 8) & 0xff) / 3 + 8;
                int b = (int)(kleur & 0xff) / 3 + 16;
                gfx_fb[y * GFX_BREED + x] =
                    (u32)((r << 16) | (g << 8) | b);
            }
        gfx_rond_vlak(104, 49, 440, 380, 16, 0x00040810);
        gfx_rond_vlak(99, 41, 442, 382, 17, GFX_RAND);
        gfx_rond_vlak(100, 42, 440, 380, 16, 0x00eef1f6);
        gfx_rond_vlak(100, 42, 440, 38, 16, 0x00f8fafc);
        gfx_vlak(100, 66, 440, 14, 0x00f8fafc);
        gfx_logo_teken(126, 61, 13, 1, 0x00111111, 0x00f8fafc);
        gfx_tekst(322, 51, "ACTIVITEITENMONITOR", 2, 0x00ffffff);
        gfx_tekst(320, 50, "ACTIVITEITENMONITOR", 2, GFX_TEKST);
        int draait = gfx_aantal_draait();
        int eigen = gfx_eigen_aantal();
        n = voeg_getal_toe(regel, 0, AANTAL_PROGRAMMAS);
        n = voeg_toe(regel, n, " INGEBOUWDE PROGRAMMA'S - COLDCORE");
        gfx_tekst(320, 70, regel, 1, GFX_ZACHT);
        /* Drie samenvattingskaarten */
        static const char *kaart_kop[3] = {
            "DRAAIT NU", "EIGEN", "LAATST GESTART"
        };
        for (int i = 0; i < 3; i++) {
            int cx = 116 + i * 140;
            gfx_rond_vlak(cx, 89, 128, 42, 10, 0x00d4dce8);
            gfx_rond_vlak(cx, 88, 128, 42, 10, 0x00ffffff);
            gfx_tekst(cx + 64, 93, kaart_kop[i], 1, GFX_ZACHT);
            if (i < 2) {
                n = voeg_getal_toe(regel, 0,
                                   i == 0 ? draait : eigen);
                gfx_tekst(cx + 64, 105, regel, 3,
                          i == 0 && draait ? 0x00208040
                                           : GFX_ACCENT);
            } else {
                gfx_tekst_max(cx + 64, 108,
                              gfx_laatste_programma >= 0
                                  ? gfx_programmas[
                                        gfx_laatste_programma]
                                  : "NOG NIKS",
                              16, 2, GFX_ACCENT);
            }
        }
        if (!draait) {
            gfx_tekst(320, 190, "ER DRAAIT NOG NIKS", 3, GFX_TEKST);
            gfx_tekst(320, 226, "START EEN PROGRAMMA VIA", 2,
                      GFX_ZACHT);
            gfx_tekst(320, 248, "PROGRAMMA'S, SPOTLIGHT OF HET DOCK",
                      2, GFX_ZACHT);
            gfx_tekst(320, 282, "GELE KNOP = BLIJFT DRAAIEN", 1,
                      GFX_ZACHT);
            gfx_tekst(320, 298, "RODE KNOP = ECHT STOPPEN", 1,
                      GFX_ZACHT);
        }
        int rij = 0;
        for (int i = 0; i < AANTAL_PROGRAMMAS && rij < 6; i++) {
            if (!gfx_draait[i])
                continue;
            int y = 140 + rij * 36;
            u32 kleur = gfx_programma_kleuren[i];
            gfx_rond_vlak(116, y + 1, 408, 32, 9, 0x00d4dce8);
            gfx_rond_vlak(116, y, 408, 32, 9, 0x00ffffff);
            gfx_rond_vlak(124, y + 3, 26, 26, 8,
                          gfx_lichter(kleur, -60));
            gfx_rond_vlak(124, y + 2, 26, 26, 8, kleur);
            gfx_rond_vlak(126, y + 4, 22, 10, 5,
                          gfx_lichter(kleur, 55));
            if (str_equal_ci(gfx_programmas[i], "COLDMANIA")) {
                gfx_logo_teken(137, y + 15, 10, 1, 0x00111111,
                               0x00f2f2f5);
            } else {
                char letter[2] = { gfx_programmas[i][0], '\0' };
                gfx_tekst(137, y + 8, letter, 2, 0x00ffffff);
            }
            gfx_tekst_links(160, y + 3, gfx_programmas[i], 2,
                            GFX_TEKST);
            n = voeg_toe(regel, 0, "DRAAIT - ");
            n = voeg_getal_toe(regel, n, gfx_start_aantal[i]);
            n = voeg_toe(regel, n, "X GESTART");
            if (i == gfx_laatste_programma)
                n = voeg_toe(regel, n, " - LAATST");
            gfx_tekst_links(160, y + 21, regel, 1, GFX_ZACHT);
            gfx_rond_vlak(356, y + 6, 74, 20, 8, GFX_ACCENT);
            gfx_tekst(393, y + 11, "WISSEL", 1, 0x00ffffff);
            gfx_rond_vlak(442, y + 6, 70, 20, 8, 0x00e04040);
            gfx_tekst(477, y + 11, "STOP", 1, 0x00ffffff);
            rij++;
        }
        if (draait > 6) {
            n = voeg_toe(regel, 0, "+ ");
            n = voeg_getal_toe(regel, n, draait - 6);
            n = voeg_toe(regel, n,
                          " MEER - GEBRUIK MISSIE OF STOP ALLES");
            gfx_tekst(320, 358, regel, 1, GFX_ZACHT);
        } else if (eigen) {
            n = voeg_toe(regel, 0, "EIGEN PROGRAMMA'S: ");
            for (int i = 0; i < eigen && i < 3; i++) {
                if (i)
                    n = voeg_toe(regel, n, ", ");
                const char *vol = gfx_eigen_naam(i);
                int lengte = str_len(vol) - 10;
                for (int j = 0; j < lengte && n < 60; j++) {
                    char c = vol[j];
                    if (c >= 'a' && c <= 'z')
                        c = (char)(c - 'a' + 'A');
                    regel[n++] = c;
                    regel[n] = '\0';
                }
            }
            if (eigen > 3)
                n = voeg_toe(regel, n, ", ...");
            gfx_tekst_max(320, 358, regel, 68, 1, GFX_ZACHT);
        } else {
            gfx_tekst(320, 358,
                      "EIGEN PROGRAMMA: MAAK PROGRAMMA OCHTEND ...",
                      1, GFX_ZACHT);
        }
        gfx_rond_vlak(248, 383, 144, 28, 9,
                      draait ? 0x00b03030 : 0x009aa4b4);
        gfx_rond_vlak(248, 382, 144, 28, 9,
                      draait ? 0x00e04040 : 0x00b8c0cc);
        gfx_tekst(320, 389, "STOP ALLES", 2, 0x00ffffff);
        return;
    }

    if (gfx_spotlight) {
        /* Spotlight (les 18): zoekvenster over het
         * bureaublad, zoals op een iMac. De achtergrond
         * wordt donkerder, het venster is frosted met
         * ronde hoeken, een zoekpil en resultaten met
         * iconen. Eigen programma's staan er ook in. */
        for (int y = 27; y < 440; y++)
            for (int x = 0; x < GFX_BREED; x++) {
                u32 kleur = gfx_fb[y * GFX_BREED + x];
                int r = (int)((kleur >> 16) & 0xff) / 3;
                int g = (int)((kleur >> 8) & 0xff) / 3 + 6;
                int b = (int)(kleur & 0xff) / 3 + 14;
                gfx_fb[y * GFX_BREED + x] =
                    (u32)((r << 16) | (g << 8) | b);
            }
        gfx_rond_vlak(104, 60, 440, 348, 16, 0x00040810);
        gfx_rond_vlak(99, 53, 442, 350, 17, GFX_RAND);
        for (int rij = 0; rij < 348; rij++) {
            int licht = 248 - rij / 6;
            gfx_rond_vlak(100, 54 + rij, 440, 348 - rij, 16,
                          (u32)((licht << 16) | (licht << 8) |
                                (licht + 4)));
            if (rij > 24)
                break;
        }
        gfx_rond_vlak(100, 78, 440, 324, 16, 0x00eef1f6);
        gfx_tekst(322, 64, "SPOTLIGHT", 2, 0x00ffffff);
        gfx_tekst(320, 63, "SPOTLIGHT", 2, GFX_TEKST);
        /* Zoekpil met vergrootglas */
        gfx_rond_vlak(124, 94, 392, 42, 12, 0x00c9d2e0);
        gfx_rond_vlak(124, 92, 392, 42, 12, 0x00ffffff);
        gfx_schijf(148, 111, 9, GFX_ACCENT);
        gfx_schijf(148, 111, 6, 0x00ffffff);
        gfx_lijn(154, 118, 162, 126, 2, GFX_ACCENT);
        if (gfx_spotlight_zoek[0]) {
            gfx_tekst_max(172, 104, gfx_spotlight_zoek, 24, 2,
                          GFX_TEKST);
            int lengte = str_len(gfx_spotlight_zoek);
            if (lengte < 24)
                gfx_vlak(172 + lengte * 12, 104, 10, 14,
                         GFX_ACCENT);
        } else {
            gfx_tekst_links(172, 104, "ZOEK EEN PROGRAMMA", 2,
                            GFX_ZACHT);
            gfx_vlak(172, 124, 10, 3, GFX_ACCENT);
        }
        int aantal = gfx_spotlight_aantal();
        if (!aantal) {
            gfx_tekst(320, 190, "NIKS GEVONDEN", 3, GFX_TEKST);
            gfx_tekst(320, 226, "PROBEER EEN KORTER WOORD", 1,
                      GFX_ZACHT);
            gfx_tekst(320, 244,
                      "EIGEN PROGRAMMA: MAAK PROGRAMMA OCHTEND",
                      1, GFX_ZACHT);
            gfx_tekst(320, 258, "ZEG HALLO; VANDAAG (IN TEKST)",
                      1, GFX_ZACHT);
        }
        for (int rij = 0; rij < aantal && rij < 6; rij++) {
            int slot = gfx_spotlight_slot(rij);
            int y = 150 + rij * 38;
            int gekozen = rij == gfx_spotlight_keuze;
            if (gekozen) {
                gfx_rond_vlak(116, y, 408, 34, 9,
                              gfx_lichter(GFX_ACCENT, -40));
                gfx_rond_vlak(116, y - 1, 408, 34, 9,
                              GFX_ACCENT);
            }
            u32 kleur = slot < AANTAL_PROGRAMMAS
                            ? gfx_programma_kleuren[slot]
                            : 0x007040c0;
            gfx_rond_vlak(126, y + 3, 28, 28, 8,
                          gfx_lichter(kleur, -60));
            gfx_rond_vlak(126, y + 2, 28, 28, 8, kleur);
            gfx_rond_vlak(128, y + 4, 24, 11, 5,
                          gfx_lichter(kleur, 55));
            char buf[24];
            const char *naam =
                gfx_spotlight_naam(slot, buf, sizeof(buf));
            if (slot < AANTAL_PROGRAMMAS &&
                str_equal_ci(naam, "COLDMANIA")) {
                gfx_logo_teken(140, y + 16, 11, 1, 0x00111111,
                               0x00f2f2f5);
            } else {
                char letter[2] = { naam[0], '\0' };
                if (letter[0] >= 'a' && letter[0] <= 'z')
                    letter[0] = (char)(letter[0] - 'a' + 'A');
                gfx_tekst(140, y + 9, letter, 2, 0x00ffffff);
            }
            gfx_tekst_max(166, y + 4, naam, 24, 2,
                          gekozen ? 0x00ffffff : GFX_TEKST);
            gfx_tekst_links(166, y + 22,
                            slot < AANTAL_PROGRAMMAS
                                ? "INGEBOUWD PROGRAMMA"
                                : "EIGEN PROGRAMMA - DRAAIT IN TEKST",
                            1, gekozen ? 0x00cfe4ff : GFX_ZACHT);
            if (slot < AANTAL_PROGRAMMAS && gfx_draait[slot]) {
                gfx_rond_vlak(452, y + 9, 58, 15, 7, 0x0040c060);
                gfx_tekst(481, y + 13, "DRAAIT", 1, 0x00ffffff);
            }
        }
        gfx_tekst(320, 386,
                  "ENTER OF KLIK START - PIJLTJES KIEZEN - ESC SLUIT",
                  1, GFX_ZACHT);
        return;
    }

    if (gfx_missie) {
        /* Mission Control (les 17): alle draaiende
         * programma's als kleine vensters naast elkaar,
         * zoals op een iMac. Klikken wisselt ernaartoe. */
        gfx_tekst(322, 36, "MISSION CONTROL", 4, 0x000a1428);
        gfx_tekst(320, 34, "MISSION CONTROL", 4, 0x00ffffff);
        int aantal = gfx_aantal_draait();
        if (aantal == 0) {
            gfx_rond_vlak(146, 63, 348, 15, 7, 0x00182844);
            gfx_tekst(320, 67, "NOG GEEN PROGRAMMA'S AAN HET DRAAIEN",
                      1, 0x00c8dcf8);
            gfx_tekst(320, 150, "START ER EEN VIA PROGRAMMA'S", 2,
                      0x00ffffff);
            gfx_tekst(320, 176, "GELE KNOP = BLIJFT DRAAIEN", 2,
                      0x00c8dcf8);
            gfx_tekst(320, 202, "RODE KNOP = ECHT STOPPEN", 2,
                      0x00c8dcf8);
        } else {
            gfx_rond_vlak(136, 63, 368, 15, 7, 0x00182844);
            n = voeg_getal_toe(regel, 0, aantal);
            n = voeg_toe(regel, n, aantal == 1
                ? " PROGRAMMA DRAAIT - KLIK OM TE WISSELEN"
                : " PROGRAMMA'S DRAAIEN - KLIK OM TE WISSELEN");
            gfx_tekst(320, 67, regel, 1, 0x00c8dcf8);
            int slot = 0;
            for (int i = 0; i < AANTAL_PROGRAMMAS; i++) {
                if (!gfx_draait[i])
                    continue;
                int ix = 56 + (slot % 4) * 136;
                int iy = 92 + (slot / 4) * 82;
                u32 kleur = gfx_programma_kleuren[i];
                gfx_rond_vlak(ix + 3, iy + 5, 124, 72, 10,
                              0x00081018);
                gfx_rond_vlak(ix, iy, 124, 72, 10, GFX_KAART);
                gfx_rond_vlak(ix, iy, 124, 22, 10,
                              gfx_lichter(kleur, 30));
                gfx_vlak(ix, iy + 14, 124, 8,
                         gfx_lichter(kleur, 30));
                gfx_schijf(ix + 12, iy + 11, 5, 0x00e04040);
                gfx_schijf(ix + 28, iy + 11, 5, 0x00e0c040);
                gfx_schijf(ix + 44, iy + 11, 5, 0x0040c060);
                if (str_equal_ci(gfx_programmas[i], "COLDMANIA")) {
                    gfx_logo_teken(ix + 30, iy + 46, 18, 2,
                                   0x00111111, GFX_KAART);
                } else {
                    gfx_rond_vlak(ix + 12, iy + 30, 36, 36, 9,
                                  kleur);
                    gfx_rond_vlak(ix + 14, iy + 32, 32, 14, 7,
                                  gfx_lichter(kleur, 55));
                    char letter[2] = { gfx_programmas[i][0], '\0' };
                    gfx_tekst(ix + 30, iy + 40, letter, 2,
                              0x00ffffff);
                }
                gfx_tekst_links(ix + 56, iy + 34,
                                gfx_programmas[i], 1, GFX_TEKST);
                gfx_rond_vlak(ix + 56, iy + 50, 52, 13, 6,
                              0x0040c060);
                gfx_tekst(ix + 82, iy + 54, "DRAAIT", 1,
                          0x00ffffff);
                slot++;
            }
        }
        return;
    }

    if (gfx_meldingen) {
        /* Meldingencentrum (les 8): frosted paneel
         * met echt logo en de laatste meldingen. */
        gfx_rond_vlak(154, 76, 340, 304, 16, 0x00040810);
        gfx_rond_vlak(149, 67, 342, 306, 17, GFX_RAND);
        gfx_rond_vlak(150, 68, 340, 304, 16, 0x00eef1f6);
        gfx_rond_vlak(150, 68, 340, 50, 16, 0x00f8fafc);
        gfx_vlak(150, 100, 340, 18, 0x00f8fafc);
        {
            static const u32 strip[] = {
                0x00e04040, 0x00e08030, 0x00e0c040,
                0x0040c060, 0x0040a0e0, 0x007040c0
            };
            for (int i = 0; i < 6; i++)
                gfx_vlak(150 + i * 57, 118, i == 5 ? 55 : 57,
                         4, strip[i]);
        }
        gfx_logo_teken(184, 93, 17, 2, 0x00111111, 0x00f8fafc);
        gfx_tekst(332, 80, "MELDINGEN", 3, GFX_TEKST);
        if (!aantal_meldingen) {
            gfx_logo_teken(320, 190, 38, 4, 0x00111111,
                           0x00eef1f6);
            gfx_tekst(320, 242, "GEEN MELDINGEN", 2, GFX_TEKST);
            gfx_tekst(320, 266,
                      "ALISSA ZET HIER WAT KLAAR IS", 1,
                      GFX_ZACHT);
        } else {
            for (int i = 0; i < aantal_meldingen; i++) {
                int ry = 138 + i * 34;
                gfx_rond_vlak(170, ry, 300, 28, 10, 0x00ffffff);
                gfx_schijf(188, ry + 14, 7,
                           icoon_kleuren[i & 7]);
                gfx_tekst_max(204, ry + 10,
                              meldingen_lijst[i], 42, 1,
                              GFX_TEKST);
            }
        }
        gfx_rond_vlak(250, 326, 140, 30, 11, 0x00e8e8ee);
        gfx_tekst(320, 337, "WIS ALLES", 1, 0x00c03030);
        return;
    }

    if (gfx_launchpad) {
        /* Launchpad lessen 2, 5 en 10: ingebouwde en
         * eigen programma's samen, zoeken door te
         * typen en categorieen ALLES/MIJN/DRAAIT/
         * RECENT, zoals op een iMac. */
        gfx_logo_teken(70, 48, 20, 2, 0x00111111, 0x00182844);
        gfx_tekst(322, 34, "PROGRAMMA'S", 3, 0x000a1428);
        gfx_tekst(320, 32, "PROGRAMMA'S", 3, 0x00ffffff);
        gfx_rond_vlak(190, 56, 260, 18, 9, 0x00ffffff);
        if (gfx_launchpad_zoek[0]) {
            n = voeg_toe(regel, 0, "ZOEK: ");
            n = voeg_toe(regel, n, gfx_launchpad_zoek);
            gfx_tekst(320, 61, regel, 1, GFX_TEKST);
        } else {
            gfx_tekst(320, 61, "TYP OM TE ZOEKEN", 1, GFX_ZACHT);
        }
        {
            static const char *tabs[] = {
                "ALLES", "MIJN", "DRAAIT", "RECENT",
                "FAVORIET"
            };
            for (int i = 0; i < 5; i++) {
                int tx = 64 + i * 104;
                int actief = gfx_launchpad_categorie == i;
                gfx_rond_vlak(tx, 80, 96, 18, 9,
                              actief ? GFX_ACCENT : 0x00182844);
                gfx_tekst(tx + 48, 85, tabs[i], 1,
                          actief ? 0x00ffffff : 0x00c8dcf8);
            }
        }
        int slot = 0;
        for (int i = 0; i < AANTAL_PROGRAMMAS; i++) {
            if (!launchpad_past_builtin(i))
                continue;
            int ix = 72 + (slot % 4) * 132;
            int iy = 106 + (slot / 4) * 58;
            u32 kleur = gfx_programma_kleuren[i];
            gfx_rond_vlak(ix + 28, iy + 4, 44, 44, 11,
                          0x00081018);
            gfx_rond_vlak(ix + 28, iy, 44, 44, 11,
                          gfx_lichter(kleur, -60));
            gfx_rond_vlak(ix + 28, iy - 1, 44, 44, 11, kleur);
            gfx_rond_vlak(ix + 31, iy + 2, 38, 18, 8,
                          gfx_lichter(kleur, 55));
            if (str_equal_ci(gfx_programmas[i], "COLDMANIA")) {
                gfx_logo_teken(ix + 50, iy + 21, 18, 2,
                               0x00111111, 0x00f2f2f5);
            } else {
                char letter[2] = { gfx_programmas[i][0], '\0' };
                gfx_tekst(ix + 51, iy + 12, letter, 3,
                          gfx_lichter(kleur, -80));
                gfx_tekst(ix + 50, iy + 11, letter, 3,
                          0x00ffffff);
            }
            gfx_tekst(ix + 51, iy + 47, gfx_programmas[i], 1,
                      0x000a1428);
            gfx_tekst(ix + 50, iy + 46, gfx_programmas[i], 1,
                      0x00ffffff);
            if (gfx_draait[i]) {
                gfx_schijf(ix + 70, iy + 3, 6, 0x0040c060);
                gfx_schijf(ix + 70, iy + 3, 3, 0x00ffffff);
                gfx_schijf(ix + 70, iy + 3, 1, 0x0040c060);
            }
            slot++;
        }
        if (!slot && gfx_launchpad_categorie != 1)
            gfx_tekst(320, 150,
                      "GEEN INGEBOUWD PROGRAMMA GEVONDEN", 1,
                      0x00ffffff);
        /* Eigen programma's onderaan (les 2) */
        gfx_rond_vlak(35, 343, 576, 92, 14, 0x00081018);
        gfx_rond_vlak(32, 340, 576, 92, 14, 0x00eef1f6);
        gfx_rond_vlak(32, 340, 576, 24, 14, 0x00f8fafc);
        gfx_vlak(32, 354, 576, 10, 0x00f8fafc);
        gfx_logo_teken(54, 352, 10, 1, 0x00111111, 0x00f8fafc);
        {
            int aantal = gfx_eigen_aantal();
            n = voeg_toe(regel, 0, "MIJN PROGRAMMA'S (");
            n = voeg_getal_toe(regel, n, aantal);
            n = voeg_toe(regel, n, ")");
            if (aantal > 6) {
                n = voeg_toe(regel, n, " - MEER IN MIJN APPS");
            }
            gfx_tekst_links(72, 347, regel, 1, GFX_TEKST);
        }
        {
            int getoond = 0;
            for (int i = 0; i < gfx_eigen_aantal() &&
                            getoond < 6; i++) {
                char naam[24];
                if (!launchpad_past_eigen(i, naam,
                                          sizeof(naam)))
                    continue;
                int ix = 72 + getoond * 88;
                u32 kleur = icoon_kleur_voor(naam, i);
                gfx_rond_vlak(ix + 22, 370, 36, 36, 10,
                              gfx_lichter(kleur, -60));
                gfx_rond_vlak(ix + 22, 369, 36, 36, 10, kleur);
                gfx_rond_vlak(ix + 25, 372, 30, 14, 7,
                              gfx_lichter(kleur, 55));
                char letter[2] = { naam[0], '\0' };
                if (letter[0] >= 'a' && letter[0] <= 'z')
                    letter[0] = (char)(letter[0] - 'a' + 'A');
                gfx_tekst(ix + 41, 380, letter, 2,
                          gfx_lichter(kleur, -80));
                gfx_tekst(ix + 40, 379, letter, 2, 0x00ffffff);
                char label[11];
                int j = 0;
                while (naam[j] && j < 10) {
                    label[j] = naam[j];
                    j++;
                }
                label[j] = '\0';
                gfx_tekst(ix + 40, 410, label, 1, GFX_TEKST);
                if (is_favoriet(naam)) {
                    gfx_schijf(ix + 56, 372, 6, 0x00e0c040);
                    gfx_schijf(ix + 56, 372, 2, 0x00ffffff);
                }
                getoond++;
            }
            if (!getoond)
                gfx_tekst(320, 386,
                          gfx_eigen_aantal()
                              ? "NIETS GEVONDEN IN MIJN PROGRAMMA'S"
                              : "NOG GEEN EIGEN PROGRAMMA'S - MAAK ER EEN OF KLIK WINKEL",
                          1, GFX_ZACHT);
        }
        return;
    }


    if (gfx_werkplek) {
        /* Werkplek (les 5): frosted paneel zoals op
         * een iMac met vier tabs: overzicht, je
         * programma's, uiterlijk en logboek. Echt
         * Coldmania-logo in de kop. */
        static const char *tabs[] = {
            "OVERZICHT", "PROGRAMMA'S", "UITERLIJK",
            "LOGBOEK"
        };
        for (int y = 27; y < 440; y++)
            for (int x = 0; x < GFX_BREED; x++) {
                u32 kleur = gfx_fb[y * GFX_BREED + x];
                int r = (int)((kleur >> 16) & 0xff) / 3 + 6;
                int g = (int)((kleur >> 8) & 0xff) / 3 + 10;
                int b = (int)(kleur & 0xff) / 3 + 20;
                gfx_fb[y * GFX_BREED + x] =
                    (u32)((r << 16) | (g << 8) | b);
            }
        gfx_rond_vlak(37, 44, 576, 396, 16, 0x00040810);
        gfx_rond_vlak(31, 35, 578, 398, 17, GFX_RAND);
        gfx_rond_vlak(32, 36, 576, 396, 16, GFX_KAART);
        gfx_rond_vlak(32, 36, 576, 44, 16, GFX_BALK);
        gfx_vlak(32, 64, 576, 16, GFX_BALK);
        gfx_rond_vlak(48, 44, 28, 28, 8, 0x00eef0f4);
        gfx_logo_teken(62, 58, 13, 1, 0x00111111,
                       0x00eef0f4);
        gfx_tekst_links(88, 50, "WERKPLEK", 2, GFX_TEKST);
        gfx_tekst_links(88, 68,
                        "ALLES OVER JE PROGRAMMA'S EN UITERLIJK",
                        1, GFX_ZACHT);
        for (int i = 0; i < 4; i++) {
            int tx = 64 + i * 128;
            int actief = i == gfx_werkplek_tab;
            gfx_rond_vlak(tx, 86, 120, 20, 10,
                          actief ? GFX_ACCENT : GFX_BALK);
            gfx_tekst(tx + 60, 92, tabs[i], 1,
                      actief ? 0x00ffffff : GFX_TEKST);
        }
        if (gfx_werkplek_tab == 0) {
            const char *labels[8] = {
                "PROGRAMMA'S DRAAIEN", "EIGEN PROGRAMMA'S",
                "FAVORIETEN", "RECENT GEBRUIKT", "THEMA",
                "ACCENTKLEUR", "ACHTERGROND", "WIDGET"
            };
            for (int i = 0; i < 8; i++) {
                int ry = 122 + i * 32;
                gfx_rond_vlak(64, ry, 512, 28, 10, GFX_BALK);
                gfx_tekst_links(80, ry + 10, labels[i], 1,
                                GFX_TEKST);
                n = 0;
                if (i == 0)
                    n = voeg_getal_toe(regel, 0,
                                       gfx_aantal_draait());
                else if (i == 1)
                    n = voeg_getal_toe(regel, 0,
                                       gfx_eigen_aantal());
                else if (i == 2)
                    n = voeg_getal_toe(regel, 0,
                                       aantal_favoriet);
                else if (i == 3)
                    n = voeg_getal_toe(regel, 0,
                                       aantal_recent);
                else if (i == 4)
                    n = voeg_toe(regel, 0,
                                 thema_titels[thema_mode]);
                else if (i == 5)
                    n = voeg_toe(regel, 0,
                                 accent_namen[accent_idx]);
                else if (i == 6)
                    n = voeg_toe(regel, 0,
                        achtergrond_titels[achtergrond_thema]);
                else
                    n = voeg_toe(regel, 0,
                                 widget_titels[widget_mode]);
                gfx_tekst_links(440, ry + 10, regel, 1,
                                GFX_ACCENT);
            }
        } else if (gfx_werkplek_tab == 1) {
            int aantal = gfx_eigen_aantal();
            if (aantal == 0)
                gfx_tekst(320, 200,
                          "NOG GEEN EIGEN PROGRAMMA'S", 2,
                          GFX_ZACHT);
            for (int i = 0; i < aantal && i < 8; i++) {
                char naam[24];
                const char *vol = gfx_eigen_naam(i);
                int nl = str_len(vol);
                if (nl > 10)
                    nl -= 10;       /* .programma eraf */
                int nj = 0;
                while (nj < nl && nj < 23) {
                    naam[nj] = vol[nj];
                    nj++;
                }
                naam[nj] = '\0';
                const char *inhoud = gfx_eigen_inhoud(i);
                int ry = 122 + i * 32;
                int regels = 1;
                for (int j = 0; inhoud && inhoud[j]; j++)
                    if (inhoud[j] == ';')
                        regels++;
                gfx_rond_vlak(64, ry, 512, 28, 10, GFX_BALK);
                gfx_rond_vlak(76, ry + 4, 20, 20, 6,
                              icoon_kleur_voor(naam, i));
                gfx_tekst_links(108, ry + 10, naam, 1,
                                GFX_TEKST);
                if (is_favoriet(naam))
                    gfx_schijf(240, ry + 14, 5, 0x00f0c020);
                if (groep_van(naam))
                    gfx_tekst_links(258, ry + 10,
                                    groep_van(naam), 1,
                                    GFX_ZACHT);
                n = voeg_getal_toe(regel, 0, regels);
                n = voeg_toe(regel, n, " REGELS - KLIK = DRAAI");
                gfx_tekst_links(400, ry + 10, regel, 1,
                                GFX_ACCENT);
            }
        } else if (gfx_werkplek_tab == 2) {
            const char *labels[8] = {
                "THEMA", "ACCENTKLEUR", "ACHTERGROND",
                "WIDGET", "HOEKEN", "SCHADUW",
                "CURSOR", "VERGROTING"
            };
            for (int i = 0; i < 8; i++) {
                int ry = 122 + i * 32;
                gfx_rond_vlak(64, ry, 512, 28, 10, GFX_BALK);
                gfx_tekst_links(80, ry + 10, labels[i], 1,
                                GFX_TEKST);
                if (i == 0)
                    n = voeg_toe(regel, 0,
                                 thema_titels[thema_mode]);
                else if (i == 1)
                    n = voeg_toe(regel, 0,
                                 accent_namen[accent_idx]);
                else if (i == 2)
                    n = voeg_toe(regel, 0,
                        achtergrond_titels[achtergrond_thema]);
                else if (i == 3)
                    n = voeg_toe(regel, 0,
                                 widget_titels[widget_mode]);
                else
                    n = voeg_toe(regel, 0,
                        uiterlijk_opties[i == 4 ? 0 :
                            i == 5 ? 1 : i == 6 ? 8 : 9]
                        [uiterlijk[i == 4 ? 0 :
                            i == 5 ? 1 : i == 6 ? 8 : 9]]);
                gfx_tekst_links(320, ry + 10, regel, 1,
                                GFX_ACCENT);
                gfx_tekst_links(470, ry + 10,
                                "KLIK = VOLGENDE", 1,
                                GFX_ZACHT);
            }
            gfx_tekst(320, 392,
                      "BEWAAR ZET JE KEUZE OP SCHIJF", 1,
                      GFX_ZACHT);
        } else {
            if (aantal_log == 0)
                gfx_tekst(320, 200, "NOG NIKS IN HET LOGBOEK",
                          2, GFX_ZACHT);
            for (int i = 0; i < aantal_log; i++) {
                int ry = 122 + i * 32;
                gfx_rond_vlak(64, ry, 512, 28, 10, GFX_BALK);
                gfx_tekst_links(80, ry + 10, log_regels[i],
                                1, GFX_TEKST);
            }
            n = voeg_toe(regel, 0, "MELDINGEN: ");
            n = voeg_getal_toe(regel, n, aantal_meldingen);
            gfx_tekst(320, 392, regel, 1, GFX_ZACHT);
        }
        if (gfx_werkplek_melding[0])
            gfx_tekst(320, 404, gfx_werkplek_melding, 1,
                      GFX_ACCENT);
        gfx_tekst(320, 418,
                  "KLIK BUITEN OF ESC = TERUG NAAR BUREAUBLAD",
                  1, GFX_ZACHT);
        return;
    }

    /* Groot Hallo, zoals op het iMac-voorbeeld */
    n = voeg_toe(regel, 0, begroeting_tekst);
    n = voeg_toe(regel, n, " ");
    n = voeg_toe(regel, n, gebruikersnaam);
    if (uiterlijk[32])
        gfx_tekst(322, 36, regel, 4, 0x000a1428);
    /* Begroetingkleur (les 6 van 30) */
    gfx_tekst(320, 34, regel, 4,
              uiterlijk[15] == 1 ? GFX_ACCENT
              : uiterlijk[15] == 2 ? 0x00ffe060
              : uiterlijk[15] == 3 ? 0x00ff90c0
              : 0x00ffffff);
    if (uiterlijk[33]) {                /* alissapil */
        gfx_rond_vlak(196, 63, 248, 15, 7, 0x00182844);
        gfx_tekst(320, 67,
                  "KLIK HIER OM MET ALISSA TE PRATEN", 1,
                  0x00c8dcf8);
    }

    /* Snelkoppelingen linksboven (les 1 van 10):
     * vastgezette eigen programma's als kleurrijke
     * iconen met een wit prikkertje, zoals op een
     * iMac-bureaublad. Klikken draait ze meteen. */
    {
        for (int i = 0; i < MAX_VAST; i++) {
            const char *vast = vast_zichtbaar(i);
            if (!vast)
                break;
            int ix = 12 + i * 41;
            int maat_v = uiterlijk[36] == 1 ? 30
                       : uiterlijk[36] == 2 ? 42 : 36;
            int vx = ix + (36 - maat_v) / 2;
            int vy = 29 + (36 - maat_v) / 2;
            u32 kleur = icoon_kleur_voor(vast, i);
            /* Icoonvorm (les 4 van 30) */
            int vorm = uiterlijk[13] == 2 ? 0
                     : uiterlijk[13] == 1 ? maat_v / 2 : 10;
            gfx_rond_vlak(vx + 2, vy + 3, maat_v, maat_v,
                          vorm, 0x00081018);
            gfx_rond_vlak(vx, vy + 1, maat_v, maat_v, vorm,
                          gfx_lichter(kleur, -60));
            gfx_rond_vlak(vx, vy, maat_v, maat_v, vorm,
                          kleur);
            if (uiterlijk[29])          /* dockglans */
                gfx_rond_vlak(vx + 3, vy + 3, maat_v - 6,
                              14, 7,
                              gfx_lichter(kleur, 55));
            char letter[2] = { vast[0], '\0' };
            gfx_tekst(ix + 19, 40, letter, 2,
                      gfx_lichter(kleur, -80));
            gfx_tekst(ix + 18, 39, letter, 2, 0x00ffffff);
            /* Wit prikkertje: vastgezet op bureaublad */
            if (uiterlijk[37]) {
                gfx_schijf(ix + 33, 32, 5, 0x00ffffff);
                gfx_schijf(ix + 33, 32, 2, kleur);
            }
            if (uiterlijk[38] && is_favoriet(vast)) {
                /* Gele ster: favoriet (les 11) */
                gfx_schijf(ix + 3, 32, 5, 0x00f0c020);
                gfx_schijf(ix + 3, 32, 2, 0x00ffffff);
            }
            char label[8];
            int j = 0;
            while (vast[j] && j < 7) {
                label[j] = vast[j];
                j++;
            }
            label[j] = '\0';
            /* Vastlabels (les 13 van 30) */
            if (uiterlijk[22]) {
                gfx_tekst(ix + 19, 68, label, 1, 0x000a1428);
                gfx_tekst(ix + 18, 67, label, 1, 0x00ffffff);
            }
        }
    }

    if (aantal_meldingen > 0) {
        u32 melding_kleur = uiterlijk[39] == 1 ? GFX_ACCENT
            : uiterlijk[39] == 2 ? 0x00e08030
            : uiterlijk[39] == 3 ? 0x0040c060
                                 : 0x00e04040;
        /* Meldingenstijl (les 11 van 30): pil, balk
         * met rode rand, of compact alleen het aantal. */
        if (uiterlijk[20] == 2) {
            gfx_rond_vlak(584, 30, 44, 20, 10, melding_kleur);
            n = voeg_getal_toe(regel, 0, aantal_meldingen);
            gfx_tekst(606, 36, regel, 1, 0x00ffffff);
        } else if (uiterlijk[20] == 1) {
            gfx_rond_vlak(512, 30, 116, 26, 4, 0x00ffffff);
            gfx_vlak(512, 30, 5, 26, melding_kleur);
            n = voeg_toe(regel, 0, "MELDINGEN ");
            n = voeg_getal_toe(regel, n, aantal_meldingen);
            gfx_tekst(574, 39, regel, 1, 0x00182838);
        } else {
            gfx_rond_vlak(512, 30, 116, 20, 10, 0x00ffffff);
            gfx_schijf(526, 40, 6, melding_kleur);
            n = voeg_toe(regel, 0, "MELDINGEN ");
            n = voeg_getal_toe(regel, n, aantal_meldingen);
            gfx_tekst(578, 36, regel, 1, 0x00182838);
        }
    }

    if (widget_mode > 0) {
        /* Widget rechtsboven (les 4): kleine pil met
         * programma's, taken, gewicht of klok.
         * Klikken opent de Werkplek. */
        /* Widgetstijl (les 12 van 30): pil, kaart
         * met accentstrip, of compact. */
        int widget_h = uiterlijk[21] == 1 ? 32
                     : uiterlijk[21] == 2 ? 16 : 20;
        gfx_rond_vlak(512, 54, 116, widget_h,
                      uiterlijk[21] == 1 ? 8 : 10, GFX_BALK);
        if (uiterlijk[21] == 1)
            gfx_vlak(512, 54, 116, 4, GFX_ACCENT);
        gfx_schijf(526, 54 + widget_h / 2, 6,
                   uiterlijk[40] == 1 ? 0x00e04040
                   : uiterlijk[40] == 2 ? 0x0040c060
                   : uiterlijk[40] == 3 ? 0x00a060e0
                                        : GFX_ACCENT);
        if (widget_mode == 1) {
            n = voeg_toe(regel, 0, "DRAAIT: ");
            n = voeg_getal_toe(regel, n, gfx_aantal_draait());
        } else if (widget_mode == 2) {
            int open = 0;
            for (int i = 0; i < aantal_taken; i++)
                if (!taken_klaar[i])
                    open++;
            n = voeg_toe(regel, 0, "TAKEN OPEN: ");
            n = voeg_getal_toe(regel, n, open);
        } else if (widget_mode == 3) {
            if (aantal_gewichten > 0) {
                int kg = gewichten[aantal_gewichten - 1];
                n = voeg_getal_toe(regel, 0, kg / 10);
                n = voeg_toe(regel, n, ",");
                n = voeg_getal_toe(regel, n, kg % 10);
                n = voeg_toe(regel, n, " KG");
            } else
                n = voeg_toe(regel, 0, "GEEN GEWICHT");
        } else {
            n = voeg_twee_toe(regel, 0, t.hour);
            n = voeg_toe(regel, n, ":");
            n = voeg_twee_toe(regel, n, t.min);
            n = voeg_toe(regel, n, ":");
            n = voeg_twee_toe(regel, n, t.sec);
        }
        gfx_tekst(578, 54 + widget_h / 2 - 4, regel, 1,
                  GFX_TEKST);
    }

    const int links = 24, rechts = 336, kaart_w = 280;

    /* Klok-kaart */
    gfx_kaart(links, 78, kaart_w, 112, "KLOK");
    n = voeg_twee_toe(regel, 0, t.hour);
    n = voeg_toe(regel, n, ":");
    n = voeg_twee_toe(regel, n, t.min);
    n = voeg_toe(regel, n, ":");
    n = voeg_twee_toe(regel, n, t.sec);
    gfx_tekst(links + kaart_w / 2, 112, regel, 4, GFX_ACCENT);
    n = voeg_twee_toe(regel, 0, t.day);
    n = voeg_toe(regel, n, "/");
    n = voeg_twee_toe(regel, n, t.month);
    n = voeg_toe(regel, n, "/");
    n = voeg_getal_toe(regel, n, t.year);
    gfx_tekst(links + kaart_w / 2, 152, regel, 2, GFX_ZACHT);

    /* Kalender-kaart, vandaag blauw gemarkeerd */
    gfx_kaart(rechts, 78, kaart_w, 112, "KALENDER");
    if (t.month >= 1 && t.month <= 12) {
        int dagen = dagen_per_maand[t.month - 1];
        if (t.month == 2 && schrikkeljaar(t.year))
            dagen = 29;
        n = voeg_toe(regel, 0, maanden[t.month - 1]);
        n = voeg_toe(regel, n, " ");
        n = voeg_getal_toe(regel, n, t.year);
        gfx_tekst(rechts + kaart_w / 2, 104, regel, 2, GFX_ACCENT);
        static const char *kop[] = {
            "MA", "DI", "WO", "DO", "VR", "ZA", "ZO"
        };
        for (int i = 0; i < 7; i++)
            gfx_tekst(rechts + 38 + i * 34, 124, kop[i], 1, GFX_ZACHT);
        int kolom = (weekdag(t.year, t.month, 1) + 6) % 7;
        int rij = 0;
        for (int dag = 1; dag <= dagen; dag++) {
            int cx = rechts + 38 + kolom * 34;
            int cy = 140 + rij * 9;
            n = voeg_getal_toe(regel, 0, dag);
            if (dag == t.day) {
                gfx_schijf(cx, cy + 3, 7, GFX_ACCENT);
                gfx_tekst(cx, cy, regel, 1, 0x00ffffff);
            } else {
                gfx_tekst(cx, cy, regel, 1, GFX_TEKST);
            }
            kolom++;
            if (kolom == 7) {
                kolom = 0;
                rij++;
            }
        }
    }

    /* Taken-kaart met echte taken van deze sessie */
    int open_taken = 0, klaar_taken = 0;
    const char *eerste_taak = 0;
    for (int i = 0; i < aantal_taken; i++) {
        if (taken_klaar[i])
            klaar_taken++;
        else {
            open_taken++;
            if (!eerste_taak)
                eerste_taak = taken_lijst[i];
        }
    }
    gfx_kaart(links, 198, kaart_w, 76, "TAKEN");
    n = voeg_getal_toe(regel, 0, open_taken);
    n = voeg_toe(regel, n, open_taken == 1 ? " TAAK OPEN, "
                                           : " TAKEN OPEN, ");
    n = voeg_getal_toe(regel, n, klaar_taken);
    n = voeg_toe(regel, n, " KLAAR");
    gfx_tekst_links(links + 16, 230, regel, 2, GFX_TEKST);
    gfx_tekst_max(links + 16, 252,
                  eerste_taak ? eerste_taak
                              : "Alles klaar. Goed bezig!",
                  40, 1, GFX_ZACHT);

    /* Agenda-kaart */
    int open_boodschappen = 0;
    for (int i = 0; i < aantal_boodschappen; i++)
        if (!boodschappen_gekocht[i])
            open_boodschappen++;
    gfx_kaart(rechts, 198, kaart_w, 76, "AGENDA");
    n = voeg_getal_toe(regel, 0, aantal_agenda);
    n = voeg_toe(regel, n, aantal_agenda == 1 ? " AFSPRAAK"
                                               : " AFSPRAKEN");
    gfx_tekst_links(rechts + 16, 230, regel, 2, GFX_TEKST);
    n = voeg_getal_toe(regel, 0, open_boodschappen);
    n = voeg_toe(regel, n, " boodschappen open");
    if (aantal_agenda > 0) {
        n = voeg_toe(regel, n, " - ");
        n = voeg_toe(regel, n, agenda_lijst[0]);
    }
    gfx_tekst_max(rechts + 16, 252, regel, 40, 1, GFX_ZACHT);

    /* Notities-kaart */
    gfx_kaart(links, 282, kaart_w, 76, "NOTITIES");
    if (heeft_notitie) {
        gfx_tekst_max(links + 16, 314, notitie_tekst, 40, 1, GFX_TEKST);
        if (str_len(notitie_tekst) > 40)
            gfx_tekst_max(links + 16, 326, notitie_tekst + 40,
                          40, 1, GFX_TEKST);
    } else {
        gfx_tekst_links(links + 16, 314, "NOG GEEN NOTITIE.",
                        1, GFX_ZACHT);
        gfx_tekst_links(links + 16, 326, "TYP: NOTITIE TEKST",
                        1, GFX_ZACHT);
    }

    /* Coldmania-kaart met het echte logo; in
     * donker/metal op een licht tegeltje, zodat
     * het zwarte logo zichtbaar blijft */
    gfx_kaart(rechts, 282, kaart_w, 76, "COLDMANIA");
    if (thema_mode)
        gfx_rond_vlak(rechts + 14, 300, 60, 60, 12,
                      0x00eef0f4);
    gfx_logo_teken(rechts + 44, 330, 24, 2, 0x00111111,
                   thema_mode ? 0x00eef0f4 : GFX_KAART);
    gfx_tekst_links(rechts + 76, 312, "COLDMANIA.BE", 2, GFX_ACCENT);
    gfx_tekst_links(rechts + 76, 334, "JOUW SITE, ALS APP",
                    1, GFX_ZACHT);
    gfx_tekst_links(rechts + 76, 346, "VEILIG OPENEN: VEILIG",
                    1, GFX_ZACHT);

    /* Dock onderaan in het midden, zoals macOS */
    {
        static const char *apps[] = {
            "KALEND", "BROWSER", "NOTITIE", "TAKEN",
            "BOODSCH", "MUZIEK", "SPEL", "BESTAND",
            "COLDM", "REKEN", "TEKEN", "HELP"
        };
        static const u32 kleuren[] = {
            0x00e04040, 0x0040a0e0, 0x00e0c040, 0x0040c060,
            0x00e08030, 0x00a060e0, 0x004060e0, 0x0040b0c0,
            0x00f2f2f5, 0x00208040, 0x00e040a0, 0x00808088
        };
        const int dock_x = 35, dock_y = 368, dock_w = 570, dock_h = 68;
        /* Frosted dock met ronde hoeken en schaduw,
         * zoals macOS (les 15). Klikzones onveranderd. */
        gfx_rond_vlak(dock_x + 3, dock_y + 6, dock_w, dock_h, 16,
                      0x00081018);
        if (uiterlijk[28]) {            /* dockrand */
            int dik = uiterlijk[28] == 2 ? 3
                    : uiterlijk[28] == 3 ? 2 : 1;
            gfx_rond_vlak(dock_x - dik, dock_y - dik,
                          dock_w + 2 * dik,
                          dock_h + 2 * dik, 16 + dik,
                          uiterlijk[28] == 3 ? GFX_ACCENT
                                             : GFX_RAND);
        }
        for (int rij = 0; rij < dock_h; rij++) {
            int r, g, b;
            if (thema_mode == 1) {
                int licht = 54 - rij / 2;
                r = licht; g = licht + 4; b = licht + 14;
            } else if (thema_mode == 2) {
                int licht = 42 - rij / 2;
                r = licht + 18; g = licht; b = licht + 2;
            } else {
                int licht = 232 - rij / 2;
                r = licht; g = licht + 4; b = licht + 12;
            }
            gfx_rond_vlak(dock_x, dock_y + rij, dock_w,
                          dock_h - rij, 16,
                          (u32)((r << 16) | (g << 8) | b));
        }
        for (int i = 0; i < 12; i++) {
            int slot_x = dock_x + 8 + i * 46;
            int hover = i == gfx_dock_hover && uiterlijk[9];
            /* Dockgrootte (les 9 van 30) */
            int basis = uiterlijk[18] == 1 ? 30
                      : uiterlijk[18] == 2 ? 42 : 36;
            int maat = hover ? basis + 12 : basis;
            int ix = slot_x + 24 - maat / 2;
            int iy = dock_y + 7 + (36 - maat) / 2;
            if (hover && uiterlijk[44]) {
                /* Naamlabel boven vergroot icoon */
                gfx_rond_vlak(slot_x - 8, dock_y - 34, 64, 18,
                              9, 0x00182844);
                gfx_tekst(slot_x + 24, dock_y - 29, apps[i], 1,
                          0x00ffffff);
            }
            /* Rond icoon met kleurverloop en glans;
             * onder de muis groter (les 3). */
            int vorm = uiterlijk[13] == 2 ? 0
                     : uiterlijk[13] == 1 ? maat / 2 : 11;
            gfx_rond_vlak(ix, iy + 1, maat, maat, vorm,
                          gfx_lichter(kleuren[i], -60));
            gfx_rond_vlak(ix, iy, maat, maat, vorm, kleuren[i]);
            if (uiterlijk[29])          /* dockglans */
                gfx_rond_vlak(ix + 2, iy + 2, maat - 4,
                              hover ? 20 : 15, 8,
                              gfx_lichter(kleuren[i], 55));
            if (i == 8) {                   /* echt Coldmania-logo */
                gfx_logo_teken(slot_x + 24, iy + maat / 2,
                               hover ? 20 : 15, 1,
                               0x00111111, 0x00f2f2f5);
            } else {
                char letter[2] = { apps[i][0], '\0' };
                gfx_tekst(slot_x + 25, iy + maat / 2 - 6,
                          letter, hover ? 3 : 2,
                          gfx_lichter(kleuren[i], -70));
                gfx_tekst(slot_x + 24, iy + maat / 2 - 7,
                          letter, hover ? 3 : 2, 0x00ffffff);
            }
            if (uiterlijk[2])
                gfx_tekst(slot_x + 24, dock_y + 50, apps[i],
                          1,
                          uiterlijk[35] == 1 ? GFX_ACCENT
                          : uiterlijk[35] == 2
                                ? 0x00ffffff
                                : GFX_TEKST);
            if (!uiterlijk[3]) {
            } else if (gfx_draait[i]) {
                /* Draait: helder stipje onder het icoon */
                gfx_schijf(slot_x + 24, dock_y + 63, 3, 0x0040c060);
                gfx_schijf(slot_x + 24, dock_y + 63, 1, 0x00ffffff);
            } else {
                gfx_schijf(slot_x + 24, dock_y + 63, 2, 0x0060606c);
            }
        }
    }

    if (gfx_centrum) {
        /* Bedieningspaneel (les 4): frosted paneel
         * rechts over het bureaublad, zoals op een
         * iMac, met het echte Coldmania-logo,
         * schakelaars en snelstart-tegels. */
        static const char *rijen[] = {
            "KLEUR", "MUZIEK", "GRAPJES", "STEM",
            "ACHTERGROND"
        };
        static const u32 rij_kleuren[] = {
            0x0040a0e0, 0x00a060e0, 0x00e0c040, 0x00e040a0,
            0x00e08030
        };
        static const char *snel[] = {
            "REKEN", "TAKEN", "KALEND", "ALISSA"
        };
        static const u32 snel_kleuren[] = {
            0x00208040, 0x0040c060, 0x00e04040, 0x004060e0
        };
        gfx_rond_vlak(354, 40, 276, 332, 18, 0x00040810);
        gfx_rond_vlak(347, 31, 278, 334, 19, GFX_RAND);
        gfx_rond_vlak(348, 32, 276, 332, 18, 0x00eef1f6);
        gfx_rond_vlak(348, 32, 276, 54, 18, 0x00f8fafc);
        gfx_vlak(348, 68, 276, 18, 0x00f8fafc);
        {
            static const u32 strip[] = {
                0x00e04040, 0x00e08030, 0x00e0c040,
                0x0040c060, 0x0040a0e0, 0x007040c0
            };
            for (int i = 0; i < 6; i++)
                gfx_vlak(348 + i * 46, 86, 46, 4, strip[i]);
        }
        gfx_logo_teken(378, 59, 16, 2, 0x00111111,
                       0x00f8fafc);
        gfx_tekst_links(404, 44, "BEDIENINGS-", 2, GFX_TEKST);
        gfx_tekst_links(404, 62, "PANEEL", 2, GFX_TEKST);
        if (gfx_centrum_melding[0]) {
            gfx_rond_vlak(364, 94, 244, 16, 8, 0x00dff2df);
            gfx_tekst(486, 98, gfx_centrum_melding, 1,
                      0x001c5c2e);
        } else {
            n = voeg_getal_toe(regel, 0, gfx_aantal_draait());
            n = voeg_toe(regel, n, " DRAAIEN - ");
            n = voeg_getal_toe(regel, n, gfx_eigen_aantal());
            n = voeg_toe(regel, n, " EIGEN PROGRAMMA'S");
            gfx_tekst(486, 98, regel, 1, GFX_ZACHT);
        }
        for (int i = 0; i < 5; i++) {
            int ry = 114 + i * 36;
            int aan = i == 0 || i == 4 ? 1 : i == 1 ? wil_muziek
                    : i == 2 ? wil_grapjes : vrouwenstem;
            const char *waarde = i == 0 ? kleur_naam
                : i == 4 ? achtergrond_namen[achtergrond_thema]
                : i == 3 ? (vrouwenstem ? "vrouw" : "man")
                : aan ? "aan" : "uit";
            gfx_rond_vlak(364, ry, 244, 32, 12, 0x00ffffff);
            gfx_rond_vlak(372, ry + 4, 24, 24, 7,
                          rij_kleuren[i]);
            gfx_rond_vlak(374, ry + 6, 20, 9, 4,
                          gfx_lichter(rij_kleuren[i], 55));
            {
                char letter[2] = { rijen[i][0], '\0' };
                gfx_tekst(384, ry + 9, letter, 1,
                          0x00ffffff);
            }
            gfx_tekst_links(406, ry + 5, rijen[i], 1,
                            GFX_TEKST);
            gfx_tekst_links(406, ry + 18, waarde, 1,
                            GFX_ZACHT);
            /* Schakelaar: groen aan, grijs uit */
            gfx_rond_vlak(548, ry + 7, 48, 18, 9,
                          aan ? 0x0040c060 : 0x00b8bcc6);
            gfx_schijf(aan ? 587 : 557, ry + 16, 7,
                       0x00ffffff);
        }
        gfx_tekst_links(364, 298, "SNEL STARTEN", 1,
                        GFX_ZACHT);
        for (int i = 0; i < 4; i++) {
            int tx = 360 + i * 66;
            gfx_rond_vlak(tx, 310, 58, 42, 12,
                          snel_kleuren[i]);
            gfx_rond_vlak(tx + 3, 313, 52, 16, 8,
                          gfx_lichter(snel_kleuren[i], 55));
            {
                char letter[2] = { snel[i][0], '\0' };
                gfx_tekst(tx + 29, 316, letter, 2,
                          0x00ffffff);
            }
            gfx_tekst(tx + 29, 338, snel[i], 1,
                      0x00ffffff);
        }
    }

}

/* Gewicht in tienden als tekst, zoals 91,1 */
static int voeg_kg_toe(char *buf, int n, int tienden)
{
    if (tienden < 0) {
        buf[n++] = '-';
        buf[n] = '\0';
        tienden = -tienden;
    }
    n = voeg_getal_toe(buf, n, tienden / 10);
    n = voeg_toe(buf, n, ",");
    n = voeg_getal_toe(buf, n, tienden % 10);
    return n;
}

/* App-venster openen: groot venster in het midden met
 * stoplichtknoppen en de echte gegevens van deze
 * sessie. De rode knop (links bovenaan) sluit weer. */
static void gfx_app_venster(const char *naam)
{
    const int x = venster_x, y = venster_y;
    const int w = VENSTER_W, h = VENSTER_H;
    char regel[64];
    int n;
    struct rtc t;
    rtc_lees(&t);
    gfx_kaart(x, y, w, h, naam);
    {
        /* Venster plakken (les 6): < links, O midden,
         * > rechts, rechtsboven in de titelbalk. */
        static const char *plak_labels[] = { "<", "O", ">" };
        for (int i = 0; i < 3; i++) {
            int px = x + w - 86 + i * 26;
            int actief = !venster_groot && venster_plak == i;
            gfx_rond_vlak(px, y + 7, 22, 18, 7,
                          actief ? 0x0040c060 : 0x00e8e8ee);
            gfx_tekst(px + 11, y + 12, plak_labels[i], 1,
                      actief ? 0x00ffffff : GFX_TEKST);
        }
    }
    recent_voeg_toe(naam);
    {
        int idx = gfx_programma_index(naam);
        if (idx >= 0) {
            if (!gfx_draait[idx])
                gfx_start_aantal[idx]++;
            gfx_draait[idx] = 1;
            gfx_laatste_programma = idx;
        }
    }
    int tx = x + 24, ty = y + 44;

    if (str_equal_ci(naam, "NOTITIES")) {
        /* Typen kan hier rechtstreeks (AZERTY); de tekst
         * is dezelfde notitie als bij 'notitie <tekst>'.
         * 34 tekens per regel past in het venster. */
        if (heeft_notitie) {
            gfx_tekst_max(tx, ty, notitie_tekst, 34, 2, GFX_TEKST);
            if (str_len(notitie_tekst) > 34)
                gfx_tekst_max(tx, ty + 24, notitie_tekst + 34,
                              34, 2, GFX_TEKST);
            /* Cursorblokje achter de tekst */
            int lengte = str_len(notitie_tekst);
            int regel_nr = lengte / 34;
            if (regel_nr < 2)
                gfx_vlak(tx + (lengte % 34) * 12, ty + regel_nr * 24,
                         10, 14, GFX_ACCENT);
        } else {
            gfx_tekst_links(tx, ty, "TYP HIER JE NOTITIE...", 2, GFX_ZACHT);
            gfx_vlak(tx, ty + 24, 10, 14, GFX_ACCENT);
        }
        gfx_tekst_links(tx, y + h - 40,
                        "TYPEN KAN HIER - BACKSPACE WIST - ESC TERUG",
                        1, GFX_ZACHT);
    } else if (str_equal_ci(naam, "TAKEN")) {
        if (aantal_taken == 0)
            gfx_tekst_links(tx, ty, "GEEN TAKEN. ALLES KLAAR!",
                            2, GFX_ZACHT);
        for (int i = 0; i < aantal_taken && i < 8; i++) {
            /* Klikbaar vakje: groen met vinkje als klaar */
            gfx_vlak(tx, ty + i * 24, 16, 16,
                     taken_klaar[i] ? 0x0040c060 : 0x00ffffff);
            gfx_vlak(tx, ty + i * 24, 16, 1, GFX_RAND);
            gfx_vlak(tx, ty + i * 24 + 15, 16, 1, GFX_RAND);
            gfx_vlak(tx, ty + i * 24, 1, 16, GFX_RAND);
            gfx_vlak(tx + 15, ty + i * 24, 1, 16, GFX_RAND);
            if (taken_klaar[i])
                gfx_tekst(tx + 8, ty + i * 24 + 1, "X", 2, 0x00ffffff);
            n = voeg_getal_toe(regel, 0, i + 1);
            n = voeg_toe(regel, n, ". ");
            n = voeg_toe(regel, n, taken_lijst[i]);
            gfx_tekst_max(tx + 26, ty + i * 24, regel, 48, 2,
                          taken_klaar[i] ? GFX_ZACHT : GFX_TEKST);
        }
        if (aantal_taken > 8)
            gfx_tekst_links(tx, ty + 8 * 24,
                            "MEER TAKEN: TYP TAKEN", 1, GFX_ZACHT);
        /* Invoerregel voor een nieuwe taak */
        gfx_vlak(tx, y + h - 66, w - 48, 26, 0x00ffffff);
        gfx_vlak(tx, y + h - 66, w - 48, 1, GFX_RAND);
        gfx_vlak(tx, y + h - 41, w - 48, 1, GFX_RAND);
        gfx_vlak(tx, y + h - 66, 1, 26, GFX_RAND);
        gfx_vlak(tx + w - 49, y + h - 66, 1, 26, GFX_RAND);
        if (aantal_taken >= MAX_TAKEN) {
            gfx_tekst_links(tx + 10, y + h - 60,
                            "TAKENLIJST VOL", 2, GFX_ZACHT);
        } else if (gfx_taak_invoer[0]) {
            gfx_tekst_max(tx + 10, y + h - 60, gfx_taak_invoer,
                          34, 2, GFX_TEKST);
            int lengte = str_len(gfx_taak_invoer);
            if (lengte < 34)
                gfx_vlak(tx + 10 + lengte * 12, y + h - 60,
                         10, 14, GFX_ACCENT);
        } else {
            gfx_tekst_links(tx + 10, y + h - 60,
                            "TYP NIEUWE TAAK + ENTER", 2, GFX_ZACHT);
        }
        gfx_tekst_links(tx, y + h - 32,
                        "KLIK OP EEN TAAK OM AF TE VINKEN",
                        1, GFX_ZACHT);
    } else if (str_equal_ci(naam, "BOODSCHAPPEN")) {
        if (aantal_boodschappen == 0)
            gfx_tekst_links(tx, ty, "LIJST LEEG. NIKS TE KOPEN!",
                            2, GFX_ZACHT);
        for (int i = 0; i < aantal_boodschappen && i < 8; i++) {
            gfx_vlak(tx, ty + i * 24, 16, 16,
                     boodschappen_gekocht[i] ? 0x0040c060
                                              : 0x00ffffff);
            gfx_vlak(tx, ty + i * 24, 16, 1, GFX_RAND);
            gfx_vlak(tx, ty + i * 24 + 15, 16, 1, GFX_RAND);
            gfx_vlak(tx, ty + i * 24, 1, 16, GFX_RAND);
            gfx_vlak(tx + 15, ty + i * 24, 1, 16, GFX_RAND);
            if (boodschappen_gekocht[i])
                gfx_tekst(tx + 8, ty + i * 24 + 1, "X", 2,
                          0x00ffffff);
            n = voeg_getal_toe(regel, 0, i + 1);
            n = voeg_toe(regel, n, ". ");
            n = voeg_toe(regel, n, boodschappen_lijst[i]);
            gfx_tekst_max(tx + 26, ty + i * 24, regel, 48, 2,
                          boodschappen_gekocht[i] ? GFX_ZACHT
                                                   : GFX_TEKST);
        }
        if (aantal_boodschappen > 8)
            gfx_tekst_links(tx, ty + 8 * 24,
                            "MEER: TYP BOODSCHAPPEN", 1, GFX_ZACHT);
        gfx_vlak(tx, y + h - 66, w - 48, 26, 0x00ffffff);
        gfx_vlak(tx, y + h - 66, w - 48, 1, GFX_RAND);
        gfx_vlak(tx, y + h - 41, w - 48, 1, GFX_RAND);
        gfx_vlak(tx, y + h - 66, 1, 26, GFX_RAND);
        gfx_vlak(tx + w - 49, y + h - 66, 1, 26, GFX_RAND);
        if (aantal_boodschappen >= MAX_BOODSCHAPPEN) {
            gfx_tekst_links(tx + 10, y + h - 60,
                            "BOODSCHAPPENLIJST VOL", 2, GFX_ZACHT);
        } else if (gfx_koop_invoer[0]) {
            gfx_tekst_max(tx + 10, y + h - 60, gfx_koop_invoer,
                          34, 2, GFX_TEKST);
            int lengte = str_len(gfx_koop_invoer);
            if (lengte < 34)
                gfx_vlak(tx + 10 + lengte * 12, y + h - 60,
                         10, 14, GFX_ACCENT);
        } else {
            gfx_tekst_links(tx + 10, y + h - 60,
                            "TYP BOODSCHAP + ENTER", 2, GFX_ZACHT);
        }
        gfx_tekst_links(tx, y + h - 32,
                        "KLIK OP EEN ITEM ALS HET GEKOCHT IS",
                        1, GFX_ZACHT);
    } else if (str_equal_ci(naam, "KALENDER") ||
               str_equal_ci(naam, "AGENDA")) {
        /* Kalender-app (les 14 van 20): maandgrid met
         * < en > om te bladeren, VANDAAG om terug te
         * springen en klikken op een dag om die te
         * kiezen. Vandaag is blauw, de gekozen dag
         * groen. Onderaan typ je nog altijd een
         * afspraak in dezelfde agenda als 'agenda'. */
        static const int dagen_pm[] = {
            31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
        };
        static const char *kop[] = {
            "MA", "DI", "WO", "DO", "VR", "ZA", "ZO"
        };
        if (!gfx_kal_maand)
            gfx_kal_naar_vandaag();
        if (!gfx_kal_maand) {       /* klok ongeldig */
            gfx_kal_jaar = 2026;
            gfx_kal_maand = 1;
            gfx_kal_dag = 1;
        }
        int dagen = dagen_pm[gfx_kal_maand - 1];
        if (gfx_kal_maand == 2 && schrikkeljaar(gfx_kal_jaar))
            dagen = 29;
        if (gfx_kal_dag < 1)
            gfx_kal_dag = 1;
        if (gfx_kal_dag > dagen)
            gfx_kal_dag = dagen;
        /* Knoppen < en > en de maand in het midden */
        gfx_vlak(tx, ty, 44, 28, 0x004060e0);
        gfx_tekst(tx + 22, ty + 5, "<", 3, 0x00ffffff);
        gfx_vlak(x + w - 68, ty, 44, 28, 0x004060e0);
        gfx_tekst(x + w - 46, ty + 5, ">", 3, 0x00ffffff);
        n = voeg_toe(regel, 0, maanden[gfx_kal_maand - 1]);
        n = voeg_toe(regel, n, " ");
        n = voeg_getal_toe(regel, n, gfx_kal_jaar);
        gfx_tekst(x + w / 2, ty + 2, regel, 3, GFX_ACCENT);
        /* Knop VANDAAG */
        gfx_vlak(x + 175, ty + 32, 110, 20, 0x0040c060);
        gfx_tekst(x + w / 2, ty + 36, "VANDAAG", 2, 0x00ffffff);
        /* Weekdagen en daggrid */
        for (int i = 0; i < 7; i++)
            gfx_tekst(tx + 29 + i * 58, ty + 56, kop[i], 1,
                      i >= 5 ? 0x00e04040 : GFX_ZACHT);
        int eerste = (weekdag(gfx_kal_jaar, gfx_kal_maand, 1) + 6) % 7;
        for (int dag = 1; dag <= dagen; dag++) {
            int kolom = (eerste + dag - 1) % 7;
            int rij = (eerste + dag - 1) / 7;
            int cx = tx + 29 + kolom * 58;
            int cy = ty + 70 + rij * 18;
            int is_vandaag = gfx_kal_jaar == t.year &&
                             gfx_kal_maand == t.month &&
                             dag == t.day;
            int is_gekozen = dag == gfx_kal_dag;
            n = voeg_getal_toe(regel, 0, dag);
            if (is_gekozen) {
                gfx_schijf(cx, cy + 6, 11, 0x0040c060);
                gfx_tekst(cx, cy, regel, 2, 0x00ffffff);
            } else if (is_vandaag) {
                gfx_schijf(cx, cy + 6, 11, GFX_ACCENT);
                gfx_tekst(cx, cy, regel, 2, 0x00ffffff);
            } else {
                gfx_tekst(cx, cy, regel, 2,
                          kolom >= 5 ? GFX_ZACHT : GFX_TEKST);
            }
        }
        /* Gekozen dag en aantal afspraken */
        n = voeg_toe(regel, 0, "GEKOZEN: ");
        n = voeg_getal_toe(regel, n, gfx_kal_dag);
        n = voeg_toe(regel, n, " ");
        n = voeg_toe(regel, n, maanden[gfx_kal_maand - 1]);
        n = voeg_toe(regel, n, " ");
        n = voeg_getal_toe(regel, n, gfx_kal_jaar);
        n = voeg_toe(regel, n, " - ");
        n = voeg_getal_toe(regel, n, aantal_agenda);
        n = voeg_toe(regel, n, aantal_agenda == 1
                                   ? " AFSPRAAK" : " AFSPRAKEN");
        if (aantal_agenda > 0) {
            n = voeg_toe(regel, n, ": ");
            n = voeg_toe(regel, n, agenda_lijst[0]);
        }
        gfx_tekst_max(tx, y + h - 82, regel, 68, 1, GFX_ZACHT);
        /* Invoerregel voor een nieuwe afspraak */
        gfx_vlak(tx, y + h - 66, w - 48, 26, 0x00ffffff);
        gfx_vlak(tx, y + h - 66, w - 48, 1, GFX_RAND);
        gfx_vlak(tx, y + h - 41, w - 48, 1, GFX_RAND);
        gfx_vlak(tx, y + h - 66, 1, 26, GFX_RAND);
        gfx_vlak(tx + w - 49, y + h - 66, 1, 26, GFX_RAND);
        if (aantal_agenda >= MAX_AGENDA) {
            gfx_tekst_links(tx + 10, y + h - 60,
                            "AGENDA VOL", 2, GFX_ZACHT);
        } else if (gfx_agenda_invoer[0]) {
            gfx_tekst_max(tx + 10, y + h - 60, gfx_agenda_invoer,
                          34, 2, GFX_TEKST);
            int lengte = str_len(gfx_agenda_invoer);
            if (lengte < 34)
                gfx_vlak(tx + 10 + lengte * 12, y + h - 60,
                         10, 14, GFX_ACCENT);
        } else {
            gfx_tekst_links(tx + 10, y + h - 60,
                            "TYP AFSPRAAK + ENTER", 2, GFX_ZACHT);
        }
        gfx_tekst_links(tx, y + h - 32,
                        "KLIK < > MAAND - VANDAAG - KLIK EEN DAG",
                        1, GFX_ZACHT);
    } else if (str_equal_ci(naam, "BESTANDEN")) {
        /* Mappen links, bestanden rechts; klikken opent
         * een map of leest een bestand. Zelfde mappen en
         * bestanden als 'map', 'ga', 'bestand' en 'lees',
         * dus 'bewaar' neemt ze mee op schijf. */
        n = voeg_toe(regel, 0, "MAP: START");
        if (gfx_huidige_map() != 0) {
            n = voeg_toe(regel, n, "/");
            n = voeg_toe(regel, n, gfx_map_naam(gfx_huidige_map()));
        }
        gfx_tekst_links(tx, ty, regel, 2, GFX_ACCENT);
        gfx_tekst_links(tx, ty + 32, "MAPPEN", 1, GFX_ZACHT);
        gfx_tekst_links(tx + 196, ty + 32, "BESTANDEN", 1, GFX_ZACHT);
        for (int i = 0; i < gfx_aantal_mappen() && i < 8; i++) {
            int ry = ty + 56 + i * 22;
            if (i == gfx_huidige_map())
                gfx_vlak(tx - 4, ry - 2, 174, 20, 0x00dceaf8);
            gfx_vlak(tx, ry, 14, 11, 0x00e0c040);
            gfx_tekst_max(tx + 22, ry, gfx_map_naam(i), 24, 2,
                          GFX_TEKST);
        }
        if (gfx_aantal_bestanden() == 0)
            gfx_tekst_links(tx + 196, ty + 56, "GEEN BESTANDEN",
                            2, GFX_ZACHT);
        for (int i = 0; i < gfx_aantal_bestanden() && i < 8; i++) {
            int idx = gfx_bestand_index(i);
            int ry = ty + 56 + i * 22;
            if (idx == gfx_bestand_gekozen)
                gfx_vlak(tx + 192, ry - 2, w - 220, 20, 0x00dceaf8);
            gfx_vlak(tx + 196, ry, 11, 14, 0x00ffffff);
            gfx_vlak(tx + 196, ry, 11, 1, GFX_RAND);
            gfx_vlak(tx + 196, ry + 13, 11, 1, GFX_RAND);
            gfx_tekst_max(tx + 216, ry, gfx_bestand_naam(idx),
                          32, 2, GFX_TEKST);
        }
        /* Inhoud van het gekozen bestand onderaan */
        gfx_vlak(tx, y + h - 78, w - 48, 46, 0x00ffffff);
        gfx_vlak(tx, y + h - 78, w - 48, 1, GFX_RAND);
        gfx_vlak(tx, y + h - 33, w - 48, 1, GFX_RAND);
        if (gfx_bestand_gekozen >= 0) {
            gfx_tekst_max(tx + 10, y + h - 70,
                          gfx_bestand_inhoud(gfx_bestand_gekozen),
                          66, 1, GFX_TEKST);
            if (str_len(gfx_bestand_inhoud(gfx_bestand_gekozen)) > 66)
                gfx_tekst_max(tx + 10, y + h - 56,
                              gfx_bestand_inhoud(gfx_bestand_gekozen) + 66,
                              66, 1, GFX_TEKST);
        } else {
            gfx_tekst_links(tx + 10, y + h - 64,
                            "KLIK OP EEN BESTAND OM TE LEZEN",
                            1, GFX_ZACHT);
        }
        gfx_tekst_links(tx, y + h - 24,
                        "NIEUW: TYP MAP NAAM / BESTAND NAAM TEKST",
                        1, GFX_ZACHT);
    } else if (str_equal_ci(naam, "INSTELLINGEN")) {
        /* Klik op GEERT in de menubalk opent dit. Klik
         * op een rij om te wijzigen; 'bewaar' zet het
         * op schijf, zoals de setup-instellingen. */
        n = voeg_toe(regel, 0, "HALLO, ");
        n = voeg_toe(regel, n, gebruikersnaam);
        n = voeg_toe(regel, n, "!");
        gfx_tekst_links(tx, ty, regel, 2, GFX_ACCENT);
        {
            static const char *labels[] = {
                "KLEUR", "MUZIEK", "GRAPJES", "STEM"
            };
            const char *waarden[4];
            waarden[0] = kleur_naam;
            waarden[1] = wil_muziek ? "JA" : "NEE";
            waarden[2] = wil_grapjes ? "JA" : "NEE";
            waarden[3] = vrouwenstem ? "VROUW" : "MAN";
            for (int i = 0; i < 4; i++) {
                int ry = ty + 36 + i * 42;
                gfx_vlak(tx, ry, w - 48, 36, 0x00ffffff);
                gfx_vlak(tx, ry, w - 48, 1, GFX_RAND);
                gfx_vlak(tx, ry + 35, w - 48, 1, GFX_RAND);
                gfx_tekst_links(tx + 14, ry + 11, labels[i],
                                2, GFX_TEKST);
                gfx_vlak(tx + w - 168, ry + 6, 104, 24,
                         0x0040c060);
                gfx_tekst(tx + w - 116, ry + 11, waarden[i],
                          2, 0x00ffffff);
            }
        }
        gfx_tekst_links(tx, y + h - 32,
                        "KLIK RIJ: WIJZIGEN - TYP BEWAAR OP SCHIJF",
                        1, GFX_ZACHT);
    } else if (str_equal_ci(naam, "COLDMANIA")) {
        gfx_logo_teken(x + 90, y + 150, 70, 4, 0x00111111, GFX_KAART);
        gfx_tekst_links(x + 190, ty + 20, "COLDMANIA.BE", 3, GFX_ACCENT);
        gfx_tekst_links(x + 190, ty + 64, "JOUW SITE, ALS APP",
                        2, GFX_TEKST);
        gfx_tekst_links(x + 190, ty + 96, "LEDEN, TIJDLIJN,",
                        1, GFX_ZACHT);
        gfx_tekst_links(x + 190, ty + 110, "BERICHTEN EN MEER.",
                        1, GFX_ZACHT);
        gfx_tekst_links(tx, y + h - 40,
                        "ECHT OPENEN: TYP VEILIG COLDMANIA.BE",
                        1, GFX_ZACHT);
    } else if (str_equal_ci(naam, "BROWSER")) {
        gfx_vlak(tx, ty, w - 48, 30, 0x00ffffff);
        gfx_vlak(tx, ty, w - 48, 1, GFX_RAND);
        gfx_vlak(tx, ty + 29, w - 48, 1, GFX_RAND);
        gfx_tekst_links(tx + 12, ty + 8, "HTTPS://COLDMANIA.BE",
                        2, GFX_TEKST);
        gfx_tekst_links(tx, ty + 56, "DE BROWSER VAN GEERT,",
                        2, GFX_TEKST);
        gfx_tekst_links(tx, ty + 84, "IN NETSCAPE-STIJL.",
                        2, GFX_TEKST);
        gfx_tekst_links(tx, y + h - 40,
                        "OPENEN: TYP BROWSER OF VEILIG ADRES",
                        1, GFX_ZACHT);
    } else if (str_equal_ci(naam, "KLOK")) {
        /* Analoge klok links, digitale tijd en stopwatch
         * rechts, klikbare knoppen onderaan. De Klok-app
         * tekent elke seconde opnieuw, dus hij loopt live. */
        int cx = x + 118, cy = ty + 88, straal = 76;
        gfx_schijf(cx, cy, straal, 0x00ffffff);
        gfx_schijf(cx, cy, straal - 4, 0x00f2f2f5);
        for (int i = 0; i < 12; i++) {
            int bx = cx + gfx_sin60[i * 5] * (straal - 12) / 1000;
            int by = cy - gfx_cos60[i * 5] * (straal - 12) / 1000;
            gfx_schijf(bx, by, i % 3 == 0 ? 4 : 2, GFX_TEKST);
        }
        int uur_pos = ((t.hour % 12) * 5 + t.min / 12) % 60;
        gfx_lijn(cx, cy,
                 cx + gfx_sin60[uur_pos] * 42 / 1000,
                 cy - gfx_cos60[uur_pos] * 42 / 1000,
                 4, GFX_TEKST);
        gfx_lijn(cx, cy,
                 cx + gfx_sin60[t.min % 60] * 62 / 1000,
                 cy - gfx_cos60[t.min % 60] * 62 / 1000,
                 3, GFX_ACCENT);
        gfx_lijn(cx, cy,
                 cx + gfx_sin60[t.sec % 60] * 68 / 1000,
                 cy - gfx_cos60[t.sec % 60] * 68 / 1000,
                 1, 0x00e04040);
        gfx_schijf(cx, cy, 5, 0x00e04040);
        n = voeg_twee_toe(regel, 0, t.hour);
        n = voeg_toe(regel, n, ":");
        n = voeg_twee_toe(regel, n, t.min);
        n = voeg_toe(regel, n, ":");
        n = voeg_twee_toe(regel, n, t.sec);
        gfx_tekst(x + 330, ty + 24, regel, 5, GFX_ACCENT);
        gfx_tekst(x + 330, ty + 78, "ALISSA HOUDT DE TIJD BIJ",
                  1, GFX_ZACHT);
        int sw = gfx_stopwatch_seconden();
        gfx_tekst(x + 330, ty + 104, "STOPWATCH", 2, GFX_TEKST);
        n = voeg_twee_toe(regel, 0, sw / 3600);
        n = voeg_toe(regel, n, ":");
        n = voeg_twee_toe(regel, n, (sw / 60) % 60);
        n = voeg_toe(regel, n, ":");
        n = voeg_twee_toe(regel, n, sw % 60);
        gfx_tekst(x + 330, ty + 130, regel, 4,
                  gfx_stopwatch_loopt ? 0x00208040 : GFX_TEKST);
        gfx_tekst(x + 330, ty + 168,
                  gfx_stopwatch_loopt ? "LOOPT..." : "STAAT STIL",
                  1, GFX_ZACHT);
        /* Knoppen: START/STOP links, RESET rechts */
        gfx_vlak(x + 24, y + 238, 200, 32,
                 gfx_stopwatch_loopt ? 0x00e04040 : 0x0040c060);
        gfx_tekst(x + 124, y + 247,
                  gfx_stopwatch_loopt ? "STOP" : "START",
                  2, 0x00ffffff);
        gfx_vlak(x + 236, y + 238, w - 260, 32, 0x004060e0);
        gfx_tekst(x + 236 + (w - 260) / 2, y + 247, "RESET",
                  2, 0x00ffffff);
    } else if (str_equal_ci(naam, "TEKEN")) {
        /* Tekenvel met kleurenpalet en WIS-knop. Met
         * 'bewaar' gaat de tekening mee op schijf en
         * staat ze er na herstart weer (les 13 van 20). */
        for (int i = 0; i < 8; i++) {
            int bx = tx + i * 36;
            gfx_vlak(bx, ty, 32, 32, gfx_teken_kleuren[i]);
            gfx_vlak(bx, ty, 32, 1, GFX_RAND);
            gfx_vlak(bx, ty + 31, 32, 1, GFX_RAND);
            gfx_vlak(bx, ty, 1, 32, GFX_RAND);
            gfx_vlak(bx + 31, ty, 1, 32, GFX_RAND);
            if (i == gfx_teken_kleur) {
                gfx_vlak(bx - 2, ty - 2, 36, 3, GFX_ACCENT);
                gfx_vlak(bx - 2, ty + 31, 36, 3, GFX_ACCENT);
                gfx_vlak(bx - 2, ty - 2, 3, 36, GFX_ACCENT);
                gfx_vlak(bx + 31, ty - 2, 3, 36, GFX_ACCENT);
            }
        }
        gfx_vlak(x + 340, ty, w - 364, 32, 0x00e04040);
        gfx_tekst(x + 340 + (w - 364) / 2, ty + 9, "WIS",
                  2, 0x00ffffff);
        for (int py = 0; py < TEKEN_HOOG; py++)
            for (int px = 0; px < TEKEN_BREED; px++)
                gfx_vlak(tx + px * 6, ty + 40 + py * 6, 6, 6,
                         gfx_teken_kleuren[
                             gfx_teken_vel[py * TEKEN_BREED + px]]);
        gfx_vlak(tx, ty + 40, TEKEN_BREED * 6, 1, GFX_RAND);
        gfx_vlak(tx, ty + 40 + TEKEN_HOOG * 6 - 1,
                 TEKEN_BREED * 6, 1, GFX_RAND);
        gfx_tekst_links(tx, y + h - 24,
                        "HOUD MUISKNOP IN EN SLEEP OM TE TEKENEN",
                        1, GFX_ZACHT);
    } else if (str_equal_ci(naam, "ALISSA")) {
        /* Chat met Alissa (les 15 van 20): haar antwoord
         * in een witte ballon, je vraag eronder, klikbare
         * woorden en een invoerregel om te typen. */
        gfx_vlak(tx, ty, w - 48, 88, 0x00ffffff);
        gfx_vlak(tx, ty, w - 48, 1, GFX_RAND);
        gfx_vlak(tx, ty + 87, w - 48, 1, GFX_RAND);
        gfx_vlak(tx, ty, 1, 88, GFX_RAND);
        gfx_vlak(tx + w - 49, ty, 1, 88, GFX_RAND);
        gfx_tekst_links(tx + 12, ty + 8, "ALISSA", 1, GFX_ACCENT);
        {
            /* Antwoord over 3 regels, breken op spaties */
            int pos = 0;
            for (int i = 0; i < 3 && gfx_chat_antwoord[pos]; i++) {
                int rest = str_len(gfx_chat_antwoord + pos);
                int lengte = rest;
                if (rest > 34) {
                    lengte = 34;
                    while (lengte > 0 &&
                           gfx_chat_antwoord[pos + lengte] != ' ')
                        lengte--;
                    if (lengte == 0)
                        lengte = 34;
                }
                gfx_tekst_max(tx + 12, ty + 22 + i * 22,
                              gfx_chat_antwoord + pos,
                              lengte, 2, GFX_TEKST);
                pos += lengte;
                if (gfx_chat_antwoord[pos] == ' ')
                    pos++;
            }
        }
        /* Je laatste vraag, rechts uitgelijnd zoals chat */
        gfx_vlak(tx + 80, ty + 96, w - 128, 36, 0x00dceaf8);
        gfx_vlak(tx + 80, ty + 96, w - 128, 1, GFX_RAND);
        gfx_vlak(tx + 80, ty + 131, w - 128, 1, GFX_RAND);
        if (gfx_chat_vraag[0]) {
            n = voeg_toe(regel, 0, "JIJ: ");
            n = voeg_toe(regel, n, gfx_chat_vraag);
            gfx_tekst_max(tx + 92, ty + 107, regel, 30, 2,
                          GFX_TEKST);
        } else {
            gfx_tekst_links(tx + 92, ty + 107, "JIJ: ...",
                            2, GFX_ZACHT);
        }
        /* Klikbare woorden */
        {
            static const char *woorden[] = {
                "TIJD", "DATUM", "TAKEN", "GRAP"
            };
            for (int i = 0; i < 4; i++) {
                int bx = tx + i * 104;
                gfx_vlak(bx, ty + 140, 96, 32, 0x004060e0);
                gfx_tekst(bx + 48, ty + 149, woorden[i], 2,
                          0x00ffffff);
            }
        }
        /* Invoerregel voor je vraag */
        gfx_vlak(tx, y + h - 66, w - 48, 26, 0x00ffffff);
        gfx_vlak(tx, y + h - 66, w - 48, 1, GFX_RAND);
        gfx_vlak(tx, y + h - 41, w - 48, 1, GFX_RAND);
        gfx_vlak(tx, y + h - 66, 1, 26, GFX_RAND);
        gfx_vlak(tx + w - 49, y + h - 66, 1, 26, GFX_RAND);
        if (gfx_chat_invoer[0]) {
            gfx_tekst_max(tx + 10, y + h - 60, gfx_chat_invoer,
                          34, 2, GFX_TEKST);
            int lengte = str_len(gfx_chat_invoer);
            if (lengte < 34)
                gfx_vlak(tx + 10 + lengte * 12, y + h - 60,
                         10, 14, GFX_ACCENT);
        } else {
            gfx_tekst_links(tx + 10, y + h - 60,
                            "TYP JE VRAAG + ENTER", 2, GFX_ZACHT);
        }
        gfx_tekst_links(tx, y + h - 32,
                        "ALISSA KENT TIJD, DATUM, TAKEN, GRAP...",
                        1, GFX_ZACHT);
    } else if (str_equal_ci(naam, "GEWICHT")) {
        /* Gewicht-app (les 17 van 20): grafiek met een
         * staaf per meting en een rode doellijn op
         * 85,0 kg, zodat Geert zijn verloop van eerste
         * tot laatste meting ziet. Onderaan typ je een
         * nieuwe meting, zoals 'gewicht 91,1'. */
        if (aantal_gewichten == 0) {
            gfx_tekst(x + w / 2, ty + 30, "NOG GEEN METING",
                      3, GFX_ZACHT);
            gfx_tekst(x + w / 2, ty + 66,
                      "TYP JE GEWICHT HIERONDER, BIJV. 91,1",
                      1, GFX_ZACHT);
            gfx_tekst(x + w / 2, ty + 82,
                      "JE DOEL IS 85,0 KG", 2, GFX_ACCENT);
        } else {
            int laag = GEWICHT_DOEL, hoog = GEWICHT_DOEL;
            for (int i = 0; i < aantal_gewichten; i++) {
                if (gewichten[i] < laag)
                    laag = gewichten[i];
                if (gewichten[i] > hoog)
                    hoog = gewichten[i];
            }
            laag -= 10;
            hoog += 10;
            if (hoog - laag < 50)
                hoog = laag + 50;
            const int graf_x = tx, graf_w = w - 48;
            const int graf_top = ty + 30, graf_hoog = 110;
            const int graf_bodem = graf_top + graf_hoog;
            /* Witte grafiekachtergrond met rand */
            gfx_vlak(graf_x, graf_top, graf_w, graf_hoog,
                     0x00ffffff);
            gfx_vlak(graf_x, graf_top, graf_w, 1, GFX_RAND);
            gfx_vlak(graf_x, graf_bodem - 1, graf_w, 1, GFX_RAND);
            gfx_vlak(graf_x, graf_top, 1, graf_hoog, GFX_RAND);
            gfx_vlak(graf_x + graf_w - 1, graf_top, 1,
                     graf_hoog, GFX_RAND);
            /* Staven: blauw, laatste groen */
            int slot = graf_w / aantal_gewichten;
            if (slot < 4)
                slot = 4;
            int staaf = slot - 2;
            if (staaf > 30)
                staaf = 30;
            if (staaf < 2)
                staaf = 2;
            for (int i = 0; i < aantal_gewichten; i++) {
                int sh = (gewichten[i] - laag) * graf_hoog /
                         (hoog - laag);
                if (sh < 3)
                    sh = 3;
                int sx = graf_x + i * slot +
                         (slot - staaf) / 2;
                u32 kleur = i == aantal_gewichten - 1
                                ? 0x0040c060 : GFX_ACCENT;
                gfx_vlak(sx, graf_bodem - sh, staaf, sh, kleur);
            }
            /* Rode doellijn op 85,0 kg, gestreept */
            int doel_y = graf_bodem -
                         (GEWICHT_DOEL - laag) * graf_hoog /
                             (hoog - laag);
            for (int dx = 0; dx < graf_w - 8; dx += 12)
                gfx_vlak(graf_x + 4 + dx, doel_y, 7, 2,
                         0x00e04040);
            gfx_tekst_links(graf_x, graf_top - 14,
                            "RODE LIJN = DOEL 85,0 KG", 1,
                            0x00e04040);
            /* Eerste en laatste datum onder de grafiek */
            gfx_tekst_links(graf_x, graf_bodem + 4,
                            gewicht_datums[0], 1, GFX_ZACHT);
            gfx_tekst_links(graf_x + graf_w - 60,
                            graf_bodem + 4,
                            gewicht_datums[aantal_gewichten - 1],
                            1, GFX_ZACHT);
            /* Samenvatting: laatste meting en nog te gaan */
            int laatste = gewichten[aantal_gewichten - 1];
            n = voeg_kg_toe(regel, 0, laatste);
            n = voeg_toe(regel, n, " KG");
            if (laatste > GEWICHT_DOEL) {
                n = voeg_toe(regel, n, " - NOG ");
                n = voeg_kg_toe(regel, n,
                                laatste - GEWICHT_DOEL);
                n = voeg_toe(regel, n, " KG TOT DOEL");
            } else {
                n = voeg_toe(regel, n, " - DOEL BEREIKT!");
            }
            gfx_tekst(x + w / 2, ty + 160, regel, 2,
                      laatste > GEWICHT_DOEL ? GFX_TEKST
                                             : 0x00208040);
            if (aantal_gewichten > 1) {
                int verschil = laatste - gewichten[0];
                n = voeg_toe(regel, 0, "VAN ");
                n = voeg_kg_toe(regel, n, gewichten[0]);
                n = voeg_toe(regel, n, " NAAR ");
                n = voeg_kg_toe(regel, n, laatste);
                n = voeg_toe(regel, n, " KG: ");
                n = voeg_kg_toe(regel, n,
                                verschil <= 0 ? -verschil
                                              : verschil);
                n = voeg_toe(regel, n,
                             verschil <= 0 ? " KG ERAF"
                                           : " KG ERBIJ");
                gfx_tekst(x + w / 2, ty + 178, regel, 1,
                          GFX_ZACHT);
            }
        }
        /* Invoerregel voor een nieuwe meting */
        gfx_vlak(tx, y + h - 66, w - 48, 26, 0x00ffffff);
        gfx_vlak(tx, y + h - 66, w - 48, 1, GFX_RAND);
        gfx_vlak(tx, y + h - 41, w - 48, 1, GFX_RAND);
        gfx_vlak(tx, y + h - 66, 1, 26, GFX_RAND);
        gfx_vlak(tx + w - 49, y + h - 66, 1, 26, GFX_RAND);
        if (gfx_gewicht_fout) {
            gfx_tekst_links(tx + 10, y + h - 60,
                            "DAT SNAP IK NIET: TYP 91,1",
                            2, 0x00e04040);
        } else if (gfx_gewicht_invoer[0]) {
            gfx_tekst_max(tx + 10, y + h - 60,
                          gfx_gewicht_invoer, 34, 2, GFX_TEKST);
            int lengte = str_len(gfx_gewicht_invoer);
            if (lengte < 34)
                gfx_vlak(tx + 10 + lengte * 12, y + h - 60,
                         10, 14, GFX_ACCENT);
        } else {
            gfx_tekst_links(tx + 10, y + h - 60,
                            "TYP GEWICHT + ENTER: 91,1",
                            2, GFX_ZACHT);
        }
        gfx_tekst_links(tx, y + h - 32,
                        "OUD KAN OOK: 94,3 03-09-2026 - BEWAAR = SCHIJF",
                        1, GFX_ZACHT);
    } else if (str_equal_ci(naam, "HELP")) {
        static const char *regels[] = {
            "MONITOR/MISSIE: DRAAIEND, KLIK = WISSEL",
            "GROENE KNOP: VENSTER GROOT OF KLEIN",
            "SLEEP TITELBALK: VENSTER VERPLAATSEN",
            "NOTITIES: TYPEN KAN IN HET VENSTER",
            "TAKEN: KLIK VINKT AF, TYP + ENTER NIEUW",
            "KALENDER: < > MAAND, KLIK DAG, TYP AFSPRAAK",
            "BOODSCH: KLIK = GEKOCHT, TYP + ENTER",
            "BESTAND: KLIK MAP OF BESTAND OM TE LEZEN",
            "WERKPLEK: OVERZICHT, UITERLIJK, LOGBOEK",
            "SPEL: KLIK EEN GETAL VAN 1 TOT 10",
            "MUZIEK: KLIK EEN LIEDJE OM TE SPELEN",
            "REKEN: KLIK OF TYP CIJFERS EN + - X / =",
            "KLOK: ANALOGE KLOK + STOPWATCH START/STOP",
            "TEKEN: KLEUR KIEZEN, SLEEP, BEWAAR = SCHIJF",
            "ALISSA: KLIK HALLO, TYP OF KLIK EEN WOORD",
            "ZOEK = SPOTLIGHT - MONITOR = STOPPEN",
            "KLIK KLOK RECHTS = BEDIENINGSPANEEL",
            "CODE: VERDUBBEL, WORTEL, TELB, ALSNUL",
            "VAST OCHTEND: SNELKOPPELING LINKSBOVEN",
            "KAARTTITEL/DOCKRAND/MENULOGO: UITERLIJK",
            "RODE KNOP SLUIT - ESC TERUG NAAR TEKST",
            "TYP HELP VOOR COMMANDO'S EN BEWAAR."
        };
        for (int i = 0; i < 22; i++)
            gfx_tekst_links(tx, ty - 6 + i * 12, regels[i], 2,
                            GFX_TEKST);
    } else if (str_equal_ci(naam, "MUZIEK")) {
        static const char *liedjes[] = {
            "VADER JACOB", "ODE AAN DE VREUGDE",
            "ALISSA'S LIEDJE"
        };
        gfx_tekst(x + w / 2, ty, "MUZIEK", 4, GFX_ACCENT);
        if (gfx_muziek_status == 1) {
            n = voeg_toe(regel, 0, "SPEELT NU: ");
            n = voeg_toe(regel, n, liedjes[gfx_muziek_laatste]);
            gfx_tekst(x + w / 2, ty + 54, regel, 2, 0x00208040);
        } else if (gfx_muziek_status == 2) {
            n = voeg_toe(regel, 0, "GESPEELD: ");
            n = voeg_toe(regel, n, liedjes[gfx_muziek_laatste]);
            gfx_tekst(x + w / 2, ty + 54, regel, 2, 0x00208040);
        } else {
            gfx_tekst(x + w / 2, ty + 54,
                      "KLIK EEN LIEDJE, ALISSA SPEELT", 2, GFX_ZACHT);
        }
        for (int i = 0; i < 3; i++) {
            int by = ty + 92 + i * 46;
            u32 kleur = i == gfx_muziek_laatste &&
                        gfx_muziek_status ? 0x00c8e8c8
                                          : 0x00ffffff;
            gfx_vlak(tx, by, w - 48, 38, kleur);
            gfx_vlak(tx, by, w - 48, 1, GFX_RAND);
            gfx_vlak(tx, by + 37, w - 48, 1, GFX_RAND);
            gfx_vlak(tx, by, 1, 38, GFX_RAND);
            gfx_vlak(tx + w - 49, by, 1, 38, GFX_RAND);
            gfx_tekst(x + w / 2, by + 12, liedjes[i], 2, GFX_TEKST);
        }
        gfx_tekst_links(tx, y + h - 18,
                        "KLIK = SPELEN - OOK: TYP MUZIEK",
                        1, GFX_ZACHT);
    } else if (str_equal_ci(naam, "REKEN")) {
        /* Rekenmachine met klikbare knoppen, zoals
         * 'reken 5+3' maar dan grafisch. */
        gfx_vlak(tx, ty, w - 48, 48, 0x00111820);
        gfx_vlak(tx, ty, w - 48, 1, GFX_RAND);
        gfx_vlak(tx, ty + 47, w - 48, 1, GFX_RAND);
        if (gfx_reken_fout) {
            gfx_tekst(x + w / 2, ty + 16,
                      "DELEN DOOR NUL KAN NIET!", 2, 0x00ff8080);
        } else {
            n = 0;
            if (gfx_reken_op) {
                n = voeg_getal_toe(regel, n, gfx_reken_bewaard);
                n = voeg_toe(regel, n, " ");
                regel[n++] = gfx_reken_op == '*' ? 'x'
                                                 : gfx_reken_op;
                regel[n] = '\0';
                n = voeg_toe(regel, n, " ");
            }
            n = voeg_getal_toe(regel, n, gfx_reken_waarde);
            gfx_tekst(x + w / 2, ty + 12, regel, 4, 0x00f2f2f5);
        }
        {
            static const char *knoppen[] = {
                "7", "8", "9", "/", "4", "5", "6", "x",
                "1", "2", "3", "-", "0", "C", "=", "+"
            };
            for (int i = 0; i < 16; i++) {
                int bx = tx + (i % 4) * 104;
                int by = ty + 60 + (i / 4) * 42;
                u32 kleur = (i % 4 == 3) ? 0x00e08030
                          : i == 13 ? 0x00e04040
                          : i == 14 ? 0x0040c060
                                    : 0x00ffffff;
                gfx_vlak(bx, by, 96, 36, kleur);
                gfx_vlak(bx, by, 96, 1, GFX_RAND);
                gfx_vlak(bx, by + 35, 96, 1, GFX_RAND);
                gfx_vlak(bx, by, 1, 36, GFX_RAND);
                gfx_vlak(bx + 95, by, 1, 36, GFX_RAND);
                gfx_tekst(bx + 48, by + 9, knoppen[i], 3,
                          kleur == 0x00ffffff ? GFX_TEKST
                                              : 0x00ffffff);
            }
        }
        gfx_tekst_links(tx, y + h - 18,
                        "KLIK OF TYP - OOK: TYP REKEN 5+3",
                        1, GFX_ZACHT);
    } else if (str_equal_ci(naam, "SPEL")) {
        /* Raad het getal met muisklik, zoals 'spel' */
        if (!gfx_spel_geheim)
            gfx_spel_nieuw();
        gfx_tekst(x + w / 2, ty, "RAAD HET GETAL", 3, GFX_ACCENT);
        if (gfx_spel_feedback == 3) {
            n = voeg_toe(regel, 0, "JUIST! HET WAS ");
            n = voeg_getal_toe(regel, n, gfx_spel_geheim);
            n = voeg_toe(regel, n, " - ");
            n = voeg_getal_toe(regel, n, gfx_spel_pogingen);
            n = voeg_toe(regel, n,
                         gfx_spel_pogingen == 1 ? " POGING"
                                                : " POGINGEN");
            gfx_tekst(x + w / 2, ty + 40, regel, 2, 0x00208040);
        } else if (gfx_spel_feedback == 1) {
            gfx_tekst(x + w / 2, ty + 40, "HOGER!", 3, GFX_TEKST);
        } else if (gfx_spel_feedback == 2) {
            gfx_tekst(x + w / 2, ty + 40, "LAGER!", 3, GFX_TEKST);
        } else {
            gfx_tekst(x + w / 2, ty + 40,
                      "ALISSA DENKT AAN 1 TOT 10", 2, GFX_ZACHT);
        }
        for (int i = 0; i < 10; i++) {
            int bx = tx + (i % 5) * 84;
            int by = ty + 70 + (i / 5) * 52;
            u32 kleur = 0x00ffffff;
            if (gfx_spel_laatste == i + 1)
                kleur = gfx_spel_feedback == 3 ? 0x0040c060
                                               : 0x00e0c040;
            gfx_vlak(bx, by, 76, 44, kleur);
            gfx_vlak(bx, by, 76, 1, GFX_RAND);
            gfx_vlak(bx, by + 43, 76, 1, GFX_RAND);
            gfx_vlak(bx, by, 1, 44, GFX_RAND);
            gfx_vlak(bx + 75, by, 1, 44, GFX_RAND);
            n = voeg_getal_toe(regel, 0, i + 1);
            gfx_tekst(bx + 38, by + 13, regel, 3,
                      gfx_spel_laatste == i + 1 &&
                      gfx_spel_feedback == 3 ? 0x00ffffff
                                             : GFX_TEKST);
        }
        gfx_vlak(x + 150, y + 238, w - 300, 32, 0x004060e0);
        gfx_tekst(x + w / 2, y + 247, "NIEUW SPEL", 2, 0x00ffffff);
        gfx_tekst_links(tx, y + h - 24,
                        "KLIK EEN GETAL - OOK: TYP SPEL",
                        1, GFX_ZACHT);
    } else {                                /* rest */
        gfx_tekst(x + w / 2, ty + 40, naam, 4, GFX_ACCENT);
    }
}

static int gfx_bureaublad(void)
{
    u16 vbe_id = vbe_lees(0);
    if (vbe_id < 0xb0c0 || vbe_id > 0xb0c6)
        return 0;                           /* geen Bochs-VBE */
    u32 fb = vga_framebuffer();
    if (!fb)
        return 0;
    gfx_fb = (volatile u32 *)fb;
    vga_bewaar();
    vbe_schrijf(4, 0x00);                   /* eerst uit */
    vbe_schrijf(1, GFX_BREED);
    vbe_schrijf(2, GFX_HOOG);
    vbe_schrijf(3, 32);                     /* 32-bit kleur */
    vbe_schrijf(4, 0x41);                   /* aan + framebuffer */
    gfx_bureaublad_teken();
    gfx_muis_lus();
    vbe_schrijf(4, 0x00);                   /* grafisch uit */
    vga_herstel();                          /* tekstmodus terug */
    return 1;
}

static void grafisch(void)
{
    if (gfx_bureaublad()) {
        if (gfx_eigen_te_draaien[0]) {
            /* Eigen programma gekozen in Spotlight:
             * het draait in tekst, zodat je ziet wat
             * elke regel doet. */
            char naam[24];
            kopieer_tekst(naam, gfx_eigen_te_draaien,
                          sizeof(naam));
            gfx_eigen_te_draaien[0] = '\0';
            clear_screen();
            teken_menubalk();
            cursor_x = 0;
            cursor_y = 2;
            eigen_programma_draai(naam);
            return;
        }
        clear_screen();
        teken_menubalk();
        cursor_x = 0;
        cursor_y = 2;
        print("Dat was het grafische bureaublad, ");
        print(gebruikersnaam);
        print(":\n640x480, menubalk, vensters met\n");
        print("stoplichtknoppen en dock, zoals een iMac.\n");
        print("De muis werkt: klikken op dock of kaart\n");
        print("opent de app; sleep de titelbalk om het\n");
        print("venster te verplaatsen, typ in\n");
        print("Notities/Taken/Agenda/Boodschappen,\n");
        print("klik een taak of boodschap af, open in\n");
        print("Bestanden een map en lees een bestand,\n");
        print("klik GEERT in de menubalk voor\n");
        print("Instellingen (kleur, muziek, grapjes,\n");
        print("stem), speel in Spel raad-het-getal\n");
        print("met muisklik op de cijferknoppen en\n");
        print("klik in Muziek een liedje om te spelen\n");
        print("en reken in Reken met klikbare knoppen,\n");
        print("en de Klok toont een analoge klok met\n");
        print("stopwatch (START/STOP en RESET klikken),\n");
        print("en in Teken kies je een kleur en sleep je\n");
        print("met de muisknop ingedrukt om te tekenen,\n");
        print("en in Kalender blader je met < en > door\n");
        print("de maanden en klik je een dag aan,\n");
        print("en klik op Hallo om met Alissa te\n");
        print("praten: typ een vraag of klik een woord,\n");
        print("en typ 'grafiek' voor je gewichten als\n");
        print("staven met een rode doellijn op 85,0 kg.\n");
        print("Klik op de datum/klok rechts boven voor\n");
        print("het Bedieningspaneel (centrum): kleur,\n");
        print("muziek, grapjes, stem, achtergrond en\n");
        print("snel starten.\n");
        print("Klik STUDIO om een programma regel voor\n");
        print("regel te zien, met zet/herhaal/als/zolang\n");
        print("in kleur per soort regel.\n");
        print("Linksboven staan je snelkoppelingen:\n");
        print("klik er een aan en je eigen programma\n");
        print("draait meteen. Vastzetten kan in tekst\n");
        print("met 'vast ochtend' (maximaal 4).\n");
        print("Launchpad toont je eigen programma's onderaan,\n");
        print("zoeken kan door te typen, categorieen zijn\n");
        print("ALLES, MIJN, DRAAIT en RECENT. Dock-iconen\n");
        print("worden groter onder je muis. Venster plakken\n");
        print("kan met < O > rechtsboven of pijltjes.\n");
        print("Klik MIJN APPS voor je eigen programma's\n");
        print("als kaarten, of WINKEL in de menubalk om\n");
        print("te installeren, te draaien en te verwijderen.\n");
        print("rode knop sluit, Esc terug naar tekst.\n");
        return;
    }
    print("Grafisch lukt hier niet (geen framebuffer),\n");
    print(gebruikersnaam);
    print(". Typ 'bureaublad' voor de iMac-look\n");
    print("in tekstmodus, of 'logo' voor het logo.\n");
}

/* Snelkoppelingen (nieuwe reeks les 1 van 10):
 * 'vast ochtend' zet een eigen programma linksboven
 * op het grafische bureaublad, klikken draait het.
 * 'vast' toont de lijst en 'vast wis ochtend' haalt
 * er een weg. 'bewaar' zet ze mee op schijf. */
static void vast_commando(const char *arg)
{
    char woord[24];
    const char *rest = eerste_woord(arg, woord, sizeof(woord));
    if (!*woord || str_equal_ci(woord, "lijst")) {
        int zichtbaar = 0;
        print("Snelkoppelingen op je bureaublad:\n");
        for (int i = 0; i < aantal_vast; i++) {
            if (!vast_eigen_bestaat(vast_namen[i]))
                continue;
            print("  ");
            print(vast_namen[i]);
            print("\n");
            zichtbaar++;
        }
        if (!zichtbaar)
            print("  nog geen, ");
        else
            print("Klik er een aan in 'grafisch', ");
        print(gebruikersnaam);
        print(".\n");
        print("Vastzetten: vast <eigen programma>\n");
        print("Weghalen: vast wis <naam> (maximaal 4)\n");
        print("'bewaar' zet ze op schijf.\n");
        return;
    }
    if (str_equal_ci(woord, "wis")) {
        char naam[24];
        eerste_woord(rest, naam, sizeof(naam));
        if (!*naam) {
            aantal_vast = 0;
            print("Alle snelkoppelingen weg, ");
            print(gebruikersnaam);
            print(". 'bewaar' zet het op schijf.\n");
            return;
        }
        int idx = vast_index(naam);
        if (idx < 0) {
            print("'");
            print(naam);
            print("' staat niet vast op je bureaublad, ");
            print(gebruikersnaam);
            print(".\n");
            return;
        }
        for (int i = idx; i + 1 < aantal_vast; i++)
            kopieer_tekst(vast_namen[i], vast_namen[i + 1],
                          sizeof(vast_namen[i]));
        aantal_vast--;
        print("Snelkoppeling '");
        print(naam);
        print("' weg. 'bewaar' zet het op schijf.\n");
        return;
    }
    if (!vast_eigen_bestaat(woord)) {
        print("Sorry ");
        print(gebruikersnaam);
        print(", eigen programma '");
        print(woord);
        print("' ken ik nog niet.\n");
        print("Maak er eerst een, bijvoorbeeld:\n");
        print("  maak programma ochtend zeg Hallo; vandaag\n");
        print("Of installeer er een met 'winkel'.\n");
        return;
    }
    if (vast_index(woord) >= 0) {
        print("'");
        print(woord);
        print("' staat al vast op je bureaublad, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    if (aantal_vast >= MAX_VAST) {
        print("Je bureaublad is vol, ");
        print(gebruikersnaam);
        print(": maximaal 4 snelkoppelingen.\n");
        print("Haal er eerst een weg: vast wis <naam>\n");
        return;
    }
    kopieer_tekst(vast_namen[aantal_vast++], woord,
                  sizeof(vast_namen[0]));
    print("'");
    print(woord);
    print("' staat nu vast linksboven op je\n");
    print("bureaublad. Klik het aan in 'grafisch'\n");
    print("om het meteen te draaien. 'bewaar' zet\n");
    print("de snelkoppeling op schijf.\n");
}

/* Icoonkleur (les 4), opstartprogramma (les 7),
 * meldingen (les 8) en recente programma's (les 9). */
static void icoon_commando(const char *arg)
{
    char naam[24];
    const char *rest = eerste_woord(arg, naam, sizeof(naam));
    if (!*naam || str_equal_ci(naam, "lijst")) {
        print("Icoonkleuren van je eigen programma's:\n");
        if (!aantal_icoon)
            print("  nog geen gekozen, Alissa kiest zelf\n");
        for (int i = 0; i < aantal_icoon; i++) {
            print("  ");
            print(icoon_namen[i]);
            print(" - ");
            print(icoon_kleurnamen[icoon_kleur_idx[i] & 7]);
            print("\n");
        }
        print("Kiezen: icoon ochtend rood\n");
        print("Kleuren: rood oranje geel groen blauw\n");
        print("paars roze zwart. Weg: icoon wis ochtend\n");
        print("'bewaar' zet het op schijf.\n");
        return;
    }
    if (str_equal_ci(naam, "wis")) {
        char weg[24];
        eerste_woord(rest, weg, sizeof(weg));
        if (!*weg) {
            aantal_icoon = 0;
            print("Alle icoonkleuren terug naar standaard.\n");
            return;
        }
        int idx = icoon_index(weg);
        if (idx < 0) {
            print("Voor '");
            print(weg);
            print("' was geen kleur gekozen.\n");
            return;
        }
        for (int i = idx; i + 1 < aantal_icoon; i++) {
            kopieer_tekst(icoon_namen[i], icoon_namen[i + 1],
                          sizeof(icoon_namen[i]));
            icoon_kleur_idx[i] = icoon_kleur_idx[i + 1];
        }
        aantal_icoon--;
        print("Icoonkleur van '");
        print(weg);
        print("' terug naar standaard.\n");
        return;
    }
    char kleur[24];
    eerste_woord(rest, kleur, sizeof(kleur));
    if (!vast_eigen_bestaat(naam)) {
        print("Eigen programma '");
        print(naam);
        print("' ken ik nog niet, ");
        print(gebruikersnaam);
        print(".\nMaak of installeer het eerst.\n");
        return;
    }
    int idx = -1;
    for (int i = 0; i < 8; i++)
        if (str_equal_ci(kleur, icoon_kleurnamen[i]))
            idx = i;
    if (idx < 0) {
        print("Kleur '");
        print(kleur);
        print("' ken ik niet. Kies: rood oranje\n");
        print("geel groen blauw paars roze zwart.\n");
        return;
    }
    int plek = icoon_index(naam);
    if (plek < 0) {
        if (aantal_icoon >= MAX_ICOON) {
            print("Maximaal 12 icoonkleuren, ");
            print(gebruikersnaam);
            print(". Wis er eerst een.\n");
            return;
        }
        plek = aantal_icoon++;
        kopieer_tekst(icoon_namen[plek], naam,
                      sizeof(icoon_namen[plek]));
    }
    icoon_kleur_idx[plek] = idx;
    print("Icoon van '");
    print(naam);
    print("' is nu ");
    print(icoon_kleurnamen[idx]);
    print(".\nZie Launchpad, Mijn programma's en je\n");
    print("snelkoppeling. 'bewaar' zet het op schijf.\n");
}
static void opstart_commando(const char *arg)
{
    char naam[24];
    eerste_woord(arg, naam, sizeof(naam));
    if (!*naam || str_equal_ci(naam, "lijst")) {
        if (opstart_naam[0]) {
            print("Opstartprogramma: ");
            print(opstart_naam);
            print("\nDat draait meteen na het opstarten.\n");
        } else {
            print("Nog geen opstartprogramma, ");
            print(gebruikersnaam);
            print(".\n");
        }
        print("Zetten: opstart ochtend\n");
        print("Uitzetten: opstart wis\n");
        print("'bewaar' zet het op schijf.\n");
        return;
    }
    if (str_equal_ci(naam, "wis")) {
        opstart_naam[0] = '\0';
        print("Opstartprogramma uit. 'bewaar' zet het\n");
        print("op schijf.\n");
        return;
    }
    if (!vast_eigen_bestaat(naam)) {
        print("Eigen programma '");
        print(naam);
        print("' ken ik nog niet, ");
        print(gebruikersnaam);
        print(".\nMaak of installeer het eerst.\n");
        return;
    }
    kopieer_tekst(opstart_naam, naam, sizeof(opstart_naam));
    print("'");
    print(naam);
    print("' draait voortaan meteen na het\n");
    print("opstarten. 'bewaar' zet het op schijf.\n");
}
static void meldingen_commando(const char *arg)
{
    if (str_equal_ci(arg, "wis")) {
        aantal_meldingen = 0;
        print("Alle meldingen weg, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    if (str_equal_ci(arg, "lijst")) {
        print("Meldingen:\n");
        if (!aantal_meldingen)
            print("  geen meldingen\n");
        for (int i = 0; i < aantal_meldingen; i++) {
            print("  ");
            print(meldingen_lijst[i]);
            print("\n");
        }
        print("Wissen: meldingen wis\n");
        return;
    }
    gfx_meldingen = 1;
    grafisch();
    gfx_meldingen = 0;
}
static void recent_commando(const char *arg)
{
    if (*arg && arg[0] >= '1' && arg[0] <= '6' &&
        !arg[1]) {
        int i = arg[0] - '1';
        if (i >= aantal_recent) {
            print("Zoveel recente programma's zijn er\n");
            print("nog niet, ");
            print(gebruikersnaam);
            print(".\n");
            return;
        }
        char naam[24];
        kopieer_tekst(naam, recent_namen[i], sizeof(naam));
        const char *app = gfx_programma_zoek(naam);
        if (app) {
            gfx_start_app = app;
            grafisch();
            gfx_start_app = 0;
        } else {
            eigen_programma_draai(naam);
        }
        return;
    }
    print("Laatst gebruikte programma's:\n");
    if (!aantal_recent)
        print("  nog geen, start er een met 'start reken'\n");
    for (int i = 0; i < aantal_recent; i++) {
        print("  ");
        print_number(i + 1);
        print(". ");
        print(recent_namen[i]);
        print("\n");
    }
    print("Starten: recent 1\n");
    print("In Launchpad: klik RECENT.\n");
}

/* Programma starten (les 16): 'programma' toont de
 * lijst, 'start reken' start een programma in zijn
 * eigen grafische venster en 'programma's' opent het
 * Launchpad met alle iconen. */
static void programma_lijst(void)
{
    print("Programma's die Geert kan draaien:\n");
    for (int i = 0; i < AANTAL_PROGRAMMAS; i += 2) {
        print("  ");
        print(gfx_programmas[i]);
        if (i + 1 < AANTAL_PROGRAMMAS) {
            print("   ");
            print(gfx_programmas[i + 1]);
        }
        print("\n");
    }
    print("Typ 'start reken' om er een te starten,\n");
    print("of 'programma's' voor alle iconen in beeld.\n");
    print("In het grafische bureaublad kan het ook:\n");
    print("klik PROGRAMMA'S in de menubalk.\n");
    print("Gele knop minimaliseert (blijft draaien),\n");
    print("rode knop stopt en de groene knop maakt het\n");
    print("venster groot of weer klein. 'groot reken'\n");
    print("start een programma meteen groot. 'missie'\n");
    print("toont alles wat\n");
    print("draait, 'draait' de lijst, 'stop reken' stopt.\n");
    print("Beheren kan met 'monitor' of MONITOR in de\n");
    print("menubalk: wisselen of stoppen per programma.\n");
    print("Zoeken kan met 'spotlight' of ZOEK in de\n");
    print("menubalk. Eigen programma: 'maak programma\n");
    print("ochtend zeg Hallo; vandaag', dan 'draai\n");
    print("ochtend'. 'eigenprogrammas' toont ze.\n");
    print("In de Programmawinkel ('winkel' of WINKEL\n");
    print("in de menubalk) installeer je kant-en-klare\n");
    print("programma's zoals ochtend en gezondheid.\n");
    print("Je eigen programma's bij elkaar zie je met\n");
    print("'bibliotheek' of MIJN APPS in de menubalk.\n");
    print("Klik op de datum/klok rechts boven voor\n");
    print("het Bedieningspaneel ('centrum'): kleur,\n");
    print("muziek, grapjes, stem en achtergrond als\n");
    print("schakelaars en programma's om te starten.\n");
    print("Achtergrond kiezen kan ook in tekst:\n");
    print("'achtergrond metal' (oceaan, zonsondergang,\n");
    print("bos of metal). Een woord meegeven aan je\n");
    print("eigen programma kan met 'draai groet\n");
    print("Alissa': in het programma is dat $1.\n");
    print("In Alissa Studio ('studio' of STUDIO) zie je\n");
    print("een programma regel voor regel; nieuw zijn\n");
    print("variabelen (zet naam = Geert, zeg Hallo\n");
    print("$naam), herhaal 3 zeg Hoera en kiezen:\n");
    print("als $1 = ja zeg Goed; anders zeg Jammer.\n");
    print("Rekenen kan ook: zet score = 5 + 3 en\n");
    print("als $score > 5 zeg Goed; anders zeg Jammer.\n");
    print("Vragen: vraag naam Hoe heet je?; zeg Hallo $naam\n");
    print("Doorgaan: zet score = 0; zolang $score < 3\n");
    print("zet score = $score + 1 (maximaal 10 keer).\n");
    print("Snelkoppeling op je bureaublad: 'vast\n");
    print("ochtend' zet je eigen programma linksboven\n");
    print("in 'grafisch'; klikken draait het meteen.\n");
    print("'vast' toont ze, 'vast wis ochtend' haalt\n");
    print("er een weg en 'bewaar' zet ze op schijf.\n");
    print("Launchpad toont nu ook je eigen programma's\n");
    print("onderaan. Typ daar om te zoeken en klik\n");
    print("ALLES, MIJN, DRAAIT of RECENT. In het dock\n");
    print("wordt het icoon onder je muis groter.\n");
    print("Icoonkleur: 'icoon ochtend rood'. Venster\n");
    print("plakken: < O > rechtsboven of pijltjes.\n");
    print("Opstarten met programma: 'opstart ochtend'.\n");
    print("Meldingen: 'meldingen'. Laatst gebruikt:\n");
    print("'recent' en 'recent 1' om te starten.\n");
}

static void programma_start(const char *arg)
{
    if (!*arg) {
        programma_lijst();
        return;
    }
    const char *app = gfx_programma_zoek(arg);
    if (!app) {
        for (int i = 0; i < gfx_eigen_aantal(); i++) {
            char buf[24];
            const char *vol = gfx_eigen_naam(i);
            int lengte = str_len(vol);
            if (lengte > 10)
                lengte -= 10;
            int j = 0;
            while (j < lengte && j < 23) {
                buf[j] = vol[j];
                j++;
            }
            buf[j] = '\0';
            if (str_equal_ci(arg, buf)) {
                eigen_programma_draai(arg);
                return;
            }
        }
        print("Sorry ");
        print(gebruikersnaam);
        print(", programma '");
        print(arg);
        print("' ken ik nog niet.\n");
        programma_lijst();
        return;
    }
    print("Alissa start ");
    print(app);
    print(" voor je, ");
    print(gebruikersnaam);
    print(".\n");
    gfx_start_app = app;
    grafisch();
    gfx_start_app = 0;
}

/* Draaiende programma's (les 17): 'draait' toont de
 * lijst, 'stop <naam>' stopt er een (of 'stop alles')
 * en 'missie' opent Mission Control in grafisch. */
static void programma_draait(void)
{
    int aantal = gfx_aantal_draait();
    if (aantal == 0) {
        print("Er draait nog geen programma, ");
        print(gebruikersnaam);
        print(". Typ 'start reken' of 'programma's'.\n");
        return;
    }
    print("Deze programma's draaien:\n");
    for (int i = 0; i < AANTAL_PROGRAMMAS; i++)
        if (gfx_draait[i]) {
            print("  ");
            print(gfx_programmas[i]);
            print("\n");
        }
    print("Typ 'missie' om te wisselen, of\n");
    print("'stop <naam>' om er een te stoppen.\n");
}

static void programma_stop(const char *arg)
{
    if (!*arg) {
        programma_draait();
        return;
    }
    if (str_equal_ci(arg, "alles")) {
        int aantal = gfx_aantal_draait();
        for (int i = 0; i < AANTAL_PROGRAMMAS; i++)
            gfx_draait[i] = 0;
        print("Alissa heeft ");
        print_number(aantal);
        print(aantal == 1 ? " programma gestopt.\n"
                          : " programma's gestopt.\n");
        return;
    }
    int idx = gfx_programma_index(arg);
    if (idx < 0) {
        print("Sorry ");
        print(gebruikersnaam);
        print(", programma '");
        print(arg);
        print("' ken ik nog niet.\n");
        programma_lijst();
        return;
    }
    if (!gfx_draait[idx]) {
        print(gfx_programmas[idx]);
        print(" draaide al niet, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    gfx_draait[idx] = 0;
    print("Alissa heeft ");
    print(gfx_programmas[idx]);
    print(" gestopt.\n");
}

/* Klein logo in tekstmodus, voor het opstartscherm en
 * als grafisch niet lukt: unicursal hexagram in een
 * doorlopende lijn (punt boven en onder, punten links
 * en rechts) met gevuld klavertjevier in het midden.
 * Geen vierkant, geen cirkel. In tekstmodus op donkere
 * achtergrond zijn de lijnen licht en het klavertje
 * zwart op een licht blokje, anders zie je het niet. */
static void teken_logo_tekst(int x, int y, u8 attr)
{
    static const char *logo[] = {
        "     #     ",
        "    # #    ",
        "## ## ## ##",
        " #### #### ",
        " ## ### ## ",
        " #### #### ",
        "## ## ## ##",
        "    # #    ",
        "     #     ",
    };
    for (int rij = 0; rij < 9; rij++)
        for (int kol = 0; kol < 11; kol++)
            if (logo[rij][kol] == '#')
                put_at(x + kol, y + rij, (char)0xdb, attr);
    /* Gevuld zwart klavertjevier: vier blaadjes */
    put_at(x + 4, y + 3, (char)0x0f, 0x70);
    put_at(x + 6, y + 3, (char)0x0f, 0x70);
    put_at(x + 4, y + 5, (char)0x0f, 0x70);
    put_at(x + 6, y + 5, (char)0x0f, 0x70);
}

static void logo(void)
{
    if (gfx_logo()) {
        clear_screen();
        teken_menubalk();
        cursor_x = 0;
        cursor_y = 2;
        print("Dat was het Coldmania-logo in echte pixels,\n");
        print(gebruikersnaam);
        print(": 640x480 grafisch, hexagram met klavertje.\n");
        print("Typ 'grafisch' voor het grafische\n");
        print("bureaublad met vensters en dock.\n");
        print("Daar werkt ook de muis: klikken opent\n");
        print("de app in een venster.\n");
        return;
    }
    /* Terugval: logo in tekstmodus */
    clear_screen();
    teken_menubalk();
    teken_logo_tekst(34, 4, attr_text);
    print_centered(14, "C O L D M A N I A", attr_text);
    print_centered(16, "Grafisch lukt hier niet, dus in tekstmodus.",
                   attr_soft);
    print_centered(24, "Druk op een toets om terug te gaan", attr_soft);
    wacht_op_toets();
    clear_screen();
    teken_menubalk();
    cursor_x = 0;
    cursor_y = 2;
    print("Terug bij Alissa, ");
    print(gebruikersnaam);
    print(". Waarmee kan ik helpen?\n");
}

/* Zoek een RTL8139 of Intel e1000 op de PCI-bus, zet de
 * kaart aan en lees het MAC-adres uit. */
static struct netwerkkaart zoek_netwerkkaart(void)
{
    struct netwerkkaart kaart;
    kaart.gevonden = 0;
    kaart.is_rtl = 0;
    kaart.naam = "";
    kaart.bus = kaart.slot = 0;
    kaart.bar0 = 0;
    kaart.irq = 0;
    kaart.mac_ok = 0;
    for (int i = 0; i < 6; i++)
        kaart.mac[i] = 0;

    for (int bus = 0; bus < 256 && !kaart.gevonden; bus++) {
        for (int slot = 0; slot < 32; slot++) {
            u32 id = pci_read32(bus, slot, 0, 0x00);
            if (id == 0xffffffffu)
                continue;
            u16 vendor = (u16)(id & 0xffff);
            u16 device = (u16)(id >> 16);
            int rtl = (vendor == 0x10ec && device == 0x8139);
            int e1000 = (vendor == 0x8086 &&
                         (device == 0x100e || device == 0x100f ||
                          device == 0x10d3));
            if (!rtl && !e1000)
                continue;

            kaart.gevonden = 1;
            kaart.is_rtl = rtl;
            kaart.naam = rtl ? "Realtek RTL8139" : "Intel e1000";
            kaart.bus = bus;
            kaart.slot = slot;
            kaart.bar0 = pci_read32(bus, slot, 0, 0x10);
            kaart.irq = (u8)(pci_read32(bus, slot, 0, 0x3c) & 0xff);

            /* Kaart aanzetten: I/O of geheugen + bus mastering */
            u32 commando = pci_read32(bus, slot, 0, 0x04);
            commando |= rtl ? 0x0005u : 0x0006u;
            pci_write32(bus, slot, 0, 0x04, commando);

            if (rtl) {
                u16 io = (u16)(kaart.bar0 & ~3u);
                outb((u16)(io + 0x52), 0x00);      /* stroom aan */
                outb((u16)(io + 0x37), 0x10);      /* reset */
                for (int i = 0; i < 100000; i++)
                    if (!(inb((u16)(io + 0x37)) & 0x10))
                        break;
                for (int i = 0; i < 6; i++)
                    kaart.mac[i] = inb((u16)(io + i));
                kaart.mac_ok = 1;
            } else {
                volatile u32 *mmio =
                    (volatile u32 *)(kaart.bar0 & ~0x0fu);
                u32 ral = mmio[0x5400 / 4];
                u32 rah = mmio[0x5404 / 4];
                if (rah & 0x80000000u) {
                    kaart.mac[0] = (u8)ral;
                    kaart.mac[1] = (u8)(ral >> 8);
                    kaart.mac[2] = (u8)(ral >> 16);
                    kaart.mac[3] = (u8)(ral >> 24);
                    kaart.mac[4] = (u8)rah;
                    kaart.mac[5] = (u8)(rah >> 8);
                    kaart.mac_ok = 1;
                }
            }
            break;
        }
    }
    return kaart;
}

/* --- Internet, les 2: pakketten sturen/ontvangen + DHCP ---
 * RTL8139-driver met polling (nog geen interrupts): de kaart
 * schrijft ontvangen pakketten via DMA in een ringbuffer in
 * het geheugen en leest te versturen pakketten daar ook uit.
 * Daarbovenop bouwen we Ethernet + IPv4 + UDP + DHCP:
 * Discover (broadcast) -> Offer -> Request -> ACK, zodat
 * Geert echt een IP-adres krijgt van het netwerk (in QEMU
 * is dat het user-networking van QEMU zelf, meestal
 * 10.0.2.15). Les 3 (ARP + DNS) en les 4 (TCP + browser)
 * staan hieronder. */
#define RTL_RX_SIZE 8192
static u8 rtl_rx_buf[RTL_RX_SIZE + 16 + 1536]
    __attribute__((aligned(16)));
static u8 rtl_tx_buf[4][1536] __attribute__((aligned(16)));
static int rtl_tx_desc = 0;
static int rtl_rx_offset = 0;

/* Verkregen via DHCP (blijft bewaard tijdens de sessie) */
static u8 dhcp_ip[4], dhcp_mask[4], dhcp_router[4];
static u8 dhcp_dns[4], dhcp_server[4];
static int dhcp_aangeboden = 0;  /* Offer ontvangen */
static int dhcp_ok = 0;          /* ACK ontvangen: IP is van ons */

/* Actieve RTL8139 (bewaard, zodat 'dns' na 'internet' de
 * kaart niet opnieuw hoeft te resetten en DHCP te herhalen) */
static u16 net_io = 0;
static u8 net_mac[6];
static int net_actief = 0;

static void zet16be(u8 *p, u16 waarde)
{
    p[0] = (u8)(waarde >> 8);
    p[1] = (u8)waarde;
}

static void zet32be(u8 *p, u32 waarde)
{
    p[0] = (u8)(waarde >> 24);
    p[1] = (u8)(waarde >> 16);
    p[2] = (u8)(waarde >> 8);
    p[3] = (u8)waarde;
}

static u16 lees16be(const u8 *p)
{
    return (u16)((p[0] << 8) | p[1]);
}

/* IPv4-header-checksum (ones' complement) */
static u16 ip_checksum(const u8 *data, int lengte)
{
    u32 som = 0;
    for (int i = 0; i + 1 < lengte; i += 2)
        som += (u32)((data[i] << 8) | data[i + 1]);
    if (lengte & 1)
        som += (u32)(data[lengte - 1] << 8);
    while (som >> 16)
        som = (som & 0xffff) + (som >> 16);
    return (u16)~som;
}

static void print_ip(const u8 ip[4])
{
    for (int i = 0; i < 4; i++) {
        if (i)
            put_char('.');
        print_number(ip[i]);
    }
}

static void print_mac(const u8 mac[6])
{
    for (int i = 0; i < 6; i++) {
        if (i)
            put_char(':');
        print_hex2(mac[i]);
    }
}

/* RTL8139 klaarzetten voor verzenden en ontvangen */
static void rtl_init(u16 io)
{
    outb((u16)(io + 0x52), 0x00);          /* stroom aan */
    outb((u16)(io + 0x37), 0x10);          /* reset */
    for (int i = 0; i < 100000; i++)
        if (!(inb((u16)(io + 0x37)) & 0x10))
            break;

    /* Ontvangst-ringbuffer in het geheugen (DMA) */
    outl((u16)(io + 0x30), (u32)rtl_rx_buf);
    rtl_rx_offset = 0;
    rtl_tx_desc = 0;

    outw((u16)(io + 0x3c), 0x0000);        /* geen interrupts: polling */
    /* Ontvangst: alle pakketten + broadcast/multicast/eigen MAC,
     * ringbuffer van 8K met wrap, DMA-burst onbeperkt */
    outl((u16)(io + 0x44), 0x0000078fu);
    outw((u16)(io + 0x3e), 0xffff);        /* oude statussen wissen */
    outb((u16)(io + 0x37), 0x0c);          /* ontvanger + zender aan */
}

/* Eén Ethernet-pakket versturen; geeft 1 als de kaart meldt
 * dat het echt verzonden is (TOK-bit in de TX-status). */
static int rtl_stuur(u16 io, const u8 *frame, int lengte)
{
    if (lengte > 1536)
        return 0;
    int desc = rtl_tx_desc;
    for (int i = 0; i < lengte; i++)
        rtl_tx_buf[desc][i] = frame[i];
    if (lengte < 60) {                     /* Ethernet-minimum */
        for (int i = lengte; i < 60; i++)
            rtl_tx_buf[desc][i] = 0;
        lengte = 60;
    }
    outl((u16)(io + 0x20 + desc * 4), (u32)rtl_tx_buf[desc]);
    /* Lengte schrijven start het verzenden (OWN-bit = 0) */
    outl((u16)(io + 0x10 + desc * 4), (u32)lengte);
    rtl_tx_desc = (desc + 1) & 3;

    for (int i = 0; i < 1000000; i++) {
        u32 status = inl((u16)(io + 0x10 + desc * 4));
        if (status & 0x8000u)              /* TOK: verzonden */
            return 1;
        if (status & 0x4000u)              /* TUN: te traag gevoed */
            return 0;
    }
    return 0;
}

/* Kijk of dit ontvangen pakket het DHCP-antwoord is dat we
 * zoeken; zo ja, bewaar IP/masker/router/DNS/server. */
static int dhcp_parse(const u8 *frame, int lengte, int verwacht,
                      u32 xid)
{
    if (lengte < 14 + 20 + 8 + 240)
        return 0;
    if (lees16be(frame + 12) != 0x0800)    /* geen IPv4 */
        return 0;
    const u8 *ip = frame + 14;
    int ihl = (ip[0] & 0x0f) * 4;
    if (ihl < 20 || ip[9] != 17)           /* geen UDP */
        return 0;
    const u8 *udp = ip + ihl;
    if (lees16be(udp + 2) != 68)           /* niet naar DHCP-client */
        return 0;
    int udp_lengte = lees16be(udp + 4);
    if (udp_lengte < 8 + 240)
        return 0;
    const u8 *dhcp = udp + 8;
    int dhcp_lengte = udp_lengte - 8;
    if (dhcp[0] != 2)                      /* geen BOOTREPLY */
        return 0;
    if (dhcp[4] != (u8)(xid >> 24) || dhcp[5] != (u8)(xid >> 16) ||
        dhcp[6] != (u8)(xid >> 8) || dhcp[7] != (u8)xid)
        return 0;                          /* antwoord op iemand anders */
    if (dhcp[236] != 0x63 || dhcp[237] != 0x82 ||
        dhcp[238] != 0x53 || dhcp[239] != 0x63)
        return 0;                          /* geen DHCP-magic */
    if (!dhcp[16] && !dhcp[17] && !dhcp[18] && !dhcp[19])
        return 0;                          /* geen IP aangeboden */

    int type = 0;
    u8 mask[4] = {0, 0, 0, 0}, router[4] = {0, 0, 0, 0};
    u8 dns[4] = {0, 0, 0, 0}, server[4] = {0, 0, 0, 0};
    int i = 240;
    while (i < dhcp_lengte) {
        u8 code = dhcp[i++];
        if (code == 0)
            continue;                      /* opvulling */
        if (code == 255)
            break;                         /* einde opties */
        if (i >= dhcp_lengte)
            break;
        int opt_lengte = dhcp[i++];
        if (i + opt_lengte > dhcp_lengte)
            break;
        const u8 *waarde = dhcp + i;
        if (code == 53 && opt_lengte >= 1)
            type = waarde[0];
        else if (code == 1 && opt_lengte >= 4)
            for (int j = 0; j < 4; j++) mask[j] = waarde[j];
        else if (code == 3 && opt_lengte >= 4)
            for (int j = 0; j < 4; j++) router[j] = waarde[j];
        else if (code == 6 && opt_lengte >= 4)
            for (int j = 0; j < 4; j++) dns[j] = waarde[j];
        else if (code == 54 && opt_lengte >= 4)
            for (int j = 0; j < 4; j++) server[j] = waarde[j];
        i += opt_lengte;
    }
    if (type != verwacht)
        return 0;

    for (int j = 0; j < 4; j++) {
        dhcp_ip[j] = dhcp[16 + j];         /* yiaddr */
        dhcp_mask[j] = mask[j];
        dhcp_router[j] = router[j];
        dhcp_dns[j] = dns[j];
        if (server[j])
            dhcp_server[j] = server[j];
    }
    return 1;
}

/* Wacht (polling) tot verwerk() een ontvangen pakket
 * herkent als het antwoord dat we zoeken (geeft dan 1).
 * DHCP, ARP en DNS gebruiken allemaal deze ringbuffer. */
static int rtl_wacht(u16 io, int timeout_ms,
                     int (*verwerk)(const u8 *frame, int lengte))
{
    for (int gewacht = 0; gewacht < timeout_ms; gewacht += 10) {
        /* Leeg de ontvangst-ringbuffer zolang er pakketten zijn */
        while (!(inb((u16)(io + 0x37)) & 0x01)) {  /* BUFE = leeg */
            u8 *pakket = rtl_rx_buf + rtl_rx_offset;
            int lengte = pakket[2] | (pakket[3] << 8);
            /* lengte telt de 4 CRC-bytes mee; kop is 4 bytes */
            if (lengte < 4 || lengte > 1536 + 4)
                return 0;                  /* ringbuffer in de war */
            int gevonden = verwerk(pakket + 4, lengte - 4);
            rtl_rx_offset = (rtl_rx_offset + lengte + 4 + 3) & ~3;
            if (rtl_rx_offset >= RTL_RX_SIZE)
                rtl_rx_offset -= RTL_RX_SIZE;
            outw((u16)(io + 0x38),
                 (u16)(rtl_rx_offset - 16));  /* CAPR bijwerken */
            outw((u16)(io + 0x3e), 0x0001);   /* ROK wissen */
            if (gevonden)
                return 1;
        }
        wacht_ms(10);
    }
    return 0;
}

static int dhcp_verwacht_type;
static u32 dhcp_verwacht_xid;

static int dhcp_verwerk(const u8 *frame, int lengte)
{
    return dhcp_parse(frame, lengte, dhcp_verwacht_type,
                      dhcp_verwacht_xid);
}

/* Wacht (polling) op een DHCP-antwoord van het gevraagde type */
static int dhcp_wacht(u16 io, int verwacht, u32 xid, int timeout_ms)
{
    dhcp_verwacht_type = verwacht;
    dhcp_verwacht_xid = xid;
    return rtl_wacht(io, timeout_ms, dhcp_verwerk);
}

/* DHCP Discover (type 1) of Request (type 3) broadcasten */
static int dhcp_stuur(u16 io, const u8 mac[6], int type, u32 xid)
{
    u8 frame[512];
    for (int i = 0; i < 512; i++)
        frame[i] = 0;

    /* Ethernet: broadcast, van ons MAC, IPv4 */
    for (int i = 0; i < 6; i++) {
        frame[i] = 0xff;
        frame[6 + i] = mac[i];
    }
    zet16be(frame + 12, 0x0800);

    /* DHCP-payload eerst bouwen (300 bytes, zoals gebruikelijk) */
    u8 *dhcp = frame + 14 + 20 + 8;
    dhcp[0] = 1;                           /* BOOTREQUEST */
    dhcp[1] = 1;                           /* Ethernet */
    dhcp[2] = 6;                           /* MAC-lengte */
    zet32be(dhcp + 4, xid);
    zet16be(dhcp + 10, 0x8000);            /* antwoord als broadcast */
    for (int i = 0; i < 6; i++)
        dhcp[28 + i] = mac[i];             /* chaddr */
    dhcp[236] = 0x63; dhcp[237] = 0x82;    /* DHCP-magic */
    dhcp[238] = 0x53; dhcp[239] = 0x63;
    int o = 240;
    dhcp[o++] = 53; dhcp[o++] = 1; dhcp[o++] = (u8)type;
    if (type == 3) {                       /* Request: dit IP wil ik */
        dhcp[o++] = 50; dhcp[o++] = 4;
        for (int i = 0; i < 4; i++)
            dhcp[o++] = dhcp_ip[i];
        dhcp[o++] = 54; dhcp[o++] = 4;
        for (int i = 0; i < 4; i++)
            dhcp[o++] = dhcp_server[i];
    }
    dhcp[o++] = 55; dhcp[o++] = 4;         /* vraag om deze opties */
    dhcp[o++] = 1; dhcp[o++] = 3; dhcp[o++] = 6; dhcp[o++] = 51;
    dhcp[o++] = 255;                       /* einde opties */
    int dhcp_lengte = 300;

    /* IPv4: van 0.0.0.0 naar broadcast 255.255.255.255 */
    u8 *ip = frame + 14;
    ip[0] = 0x45;                          /* IPv4, 20 bytes kop */
    zet16be(ip + 2, (u16)(20 + 8 + dhcp_lengte));
    zet16be(ip + 4, 0x4745);               /* identificatie "GE" */
    ip[8] = 64;                            /* TTL */
    ip[9] = 17;                            /* UDP */
    for (int i = 0; i < 4; i++)
        ip[16 + i] = 0xff;
    zet16be(ip + 10, ip_checksum(ip, 20));

    /* UDP: poort 68 (client) naar 67 (server), checksum 0 mag */
    u8 *udp = frame + 14 + 20;
    zet16be(udp + 0, 68);
    zet16be(udp + 2, 67);
    zet16be(udp + 4, (u16)(8 + dhcp_lengte));

    return rtl_stuur(io, frame, 14 + 20 + 8 + dhcp_lengte);
}

/* Hele DHCP-dans: Discover -> Offer -> Request -> ACK.
 * Geeft 2 = IP bevestigd, 1 = alleen Offer, 0 = geen antwoord,
 * -1 = pakket kon niet eens verstuurd worden. */
static int dhcp_doe(u16 io, const u8 mac[6])
{
    dhcp_aangeboden = 0;
    dhcp_ok = 0;
    for (int i = 0; i < 4; i++)
        dhcp_ip[i] = dhcp_mask[i] = dhcp_router[i] =
            dhcp_dns[i] = dhcp_server[i] = 0;
    u32 xid = 0x47454552u ^ mac[5];        /* "GEER" + MAC-staartje */

    int offer = 0;
    for (int poging = 0; poging < 3 && !offer; poging++) {
        if (!dhcp_stuur(io, mac, 1, xid))
            return -1;
        offer = dhcp_wacht(io, 2, xid, 2000);
    }
    if (!offer)
        return 0;
    dhcp_aangeboden = 1;

    for (int poging = 0; poging < 3; poging++) {
        if (!dhcp_stuur(io, mac, 3, xid))
            return 1;
        if (dhcp_wacht(io, 5, xid, 2000)) {
            dhcp_ok = 1;
            return 2;
        }
    }
    return 1;
}

/* --- Internet, les 3: ARP + DNS (namen opzoeken) ---
 * Een naam zoals coldmania.be is voor mensen; computers
 * hebben een IP-adres nodig. DNS is het telefoonboek dat
 * namen naar IP-adressen vertaalt. Om de DNS-server (uit
 * DHCP) een vraag te kunnen sturen, moeten we eerst zijn
 * MAC-adres kennen: dat vragen we met ARP ("Wie heeft dit
 * IP-adres?"). Daarna gaat de DNS-vraag als UDP-pakket
 * naar poort 53 van de DNS-server en verwerken we het
 * antwoord, inclusief de compressie-pointers waarmee DNS
 * namen in antwoorden afkort. Daarna weten we waar een
 * site woont; les 4 (TCP + browser) opent hem echt. */

/* ARP: het MAC-adres bij een IP-adres in ons eigen netwerk */
static u8 arp_doel_ip[4];
static u8 arp_gevonden_mac[6];

static int arp_verwerk(const u8 *frame, int lengte)
{
    if (lengte < 14 + 28)
        return 0;
    if (lees16be(frame + 12) != 0x0806)    /* geen ARP */
        return 0;
    const u8 *arp = frame + 14;
    if (lees16be(arp + 0) != 1 ||          /* Ethernet */
        lees16be(arp + 2) != 0x0800 ||     /* IPv4 */
        arp[4] != 6 || arp[5] != 4 ||      /* MAC- en IP-lengte */
        lees16be(arp + 6) != 2)            /* geen antwoord */
        return 0;
    for (int i = 0; i < 4; i++)
        if (arp[14 + i] != arp_doel_ip[i])
            return 0;                      /* antwoord over iemand anders */
    for (int i = 0; i < 6; i++)
        arp_gevonden_mac[i] = arp[8 + i];  /* MAC van de afzender */
    return 1;
}

/* ARP-vraag broadcasten: "Wie heeft doel_ip? Zeg het aan mij."
 * Geeft 1 en vult mac_uit als er antwoord komt. */
static int arp_zoek(u16 io, const u8 mac[6], const u8 doel_ip[4],
                    u8 mac_uit[6])
{
    u8 frame[42];
    for (int i = 0; i < 42; i++)
        frame[i] = 0;
    for (int i = 0; i < 6; i++) {
        frame[i] = 0xff;                   /* broadcast */
        frame[6 + i] = mac[i];
    }
    zet16be(frame + 12, 0x0806);           /* ARP */
    u8 *arp = frame + 14;
    zet16be(arp + 0, 1);                   /* Ethernet */
    zet16be(arp + 2, 0x0800);              /* IPv4 */
    arp[4] = 6;
    arp[5] = 4;
    zet16be(arp + 6, 1);                   /* vraag (request) */
    for (int i = 0; i < 6; i++)
        arp[8 + i] = mac[i];               /* ons MAC */
    for (int i = 0; i < 4; i++) {
        arp[14 + i] = dhcp_ip[i];          /* ons IP */
        arp[24 + i] = doel_ip[i];          /* gezocht IP */
        arp_doel_ip[i] = doel_ip[i];
    }
    /* arp[18..23] blijft 0: dat MAC zoeken we juist */

    for (int poging = 0; poging < 3; poging++) {
        if (!rtl_stuur(io, frame, 42))
            return 0;
        if (rtl_wacht(io, 1500, arp_verwerk)) {
            for (int i = 0; i < 6; i++)
                mac_uit[i] = arp_gevonden_mac[i];
            return 1;
        }
    }
    return 0;
}

/* DNS-antwoord dat we zoeken en wat eruit komt */
static u16 dns_id;
static u16 dns_poort;
static int dns_rcode;                      /* 0 = geen fout */
static u8 dns_resultaten[8][4];            /* gevonden A-records */
static int dns_aantal;
static int dns_teller = 0;

/* Laatste geslaagde opzoeking bewaren (handig voor TCP later) */
static char dns_laatste_naam[64];
static u8 dns_laatste_ip[4];
static int dns_laatste_ok = 0;

/* Sla een DNS-naam over vanaf offset; geeft de offset net
 * na de naam terug, of -1 als de naam kapot is. Een naam
 * eindigt op een 0-byte of op een compressie-pointer
 * (twee bytes met 11 bovenaan) naar elders in het bericht. */
static int dns_naam_overlaan(const u8 *bericht, int lengte, int offset)
{
    for (;;) {
        if (offset >= lengte)
            return -1;
        u8 label = bericht[offset];
        if (label == 0)
            return offset + 1;
        if ((label & 0xc0) == 0xc0)        /* pointer: naam stopt hier */
            return offset + 2 <= lengte ? offset + 2 : -1;
        if (label & 0xc0)
            return -1;                     /* ongeldig label */
        offset += 1 + label;
        if (offset > lengte)
            return -1;
    }
}

static int dns_verwerk(const u8 *frame, int lengte)
{
    if (lengte < 14 + 20 + 8 + 12)
        return 0;
    if (lees16be(frame + 12) != 0x0800)    /* geen IPv4 */
        return 0;
    const u8 *ip = frame + 14;
    int ihl = (ip[0] & 0x0f) * 4;
    if (ihl < 20 || ip[9] != 17)           /* geen UDP */
        return 0;
    for (int i = 0; i < 4; i++)
        if (ip[12 + i] != dhcp_dns[i])
            return 0;                      /* niet van onze DNS-server */
    const u8 *udp = ip + ihl;
    if (lees16be(udp + 0) != 53 ||         /* niet van DNS-poort */
        lees16be(udp + 2) != dns_poort)    /* niet naar onze poort */
        return 0;
    int udp_lengte = lees16be(udp + 4);
    if (udp_lengte < 8 + 12 || 14 + ihl + udp_lengte > lengte)
        return 0;
    const u8 *dns = udp + 8;
    int dns_lengte = udp_lengte - 8;
    if (lees16be(dns + 0) != dns_id)
        return 0;                          /* antwoord op een andere vraag */
    u16 vlaggen = lees16be(dns + 2);
    if (!(vlaggen & 0x8000))
        return 0;                          /* geen antwoord, maar een vraag */
    dns_rcode = vlaggen & 0x000f;
    dns_aantal = 0;
    if (dns_rcode != 0)
        return 1;                          /* server meldt een fout */

    int vragen = lees16be(dns + 4);
    int antwoorden = lees16be(dns + 6);
    int offset = 12;
    for (int i = 0; i < vragen; i++) {
        offset = dns_naam_overlaan(dns, dns_lengte, offset);
        if (offset < 0 || offset + 4 > dns_lengte)
            return 1;                      /* kapot antwoord, geen IP's */
        offset += 4;                       /* type + klasse */
    }
    for (int i = 0; i < antwoorden; i++) {
        offset = dns_naam_overlaan(dns, dns_lengte, offset);
        if (offset < 0 || offset + 10 > dns_lengte)
            break;
        int type = lees16be(dns + offset);
        int klasse = lees16be(dns + offset + 2);
        int rd_lengte = lees16be(dns + offset + 8);
        offset += 10;
        if (offset + rd_lengte > dns_lengte)
            break;
        if (type == 1 && klasse == 1 && rd_lengte == 4 &&
            dns_aantal < 8) {              /* A-record: een IPv4-adres */
            for (int j = 0; j < 4; j++)
                dns_resultaten[dns_aantal][j] = dns[offset + j];
            dns_aantal++;
        }
        offset += rd_lengte;
    }
    return 1;
}

/* DNS-vraag voor een A-record van naam versturen naar de
 * DNS-server, via het MAC-adres dat ARP ons gaf. */
static int dns_stuur(u16 io, const u8 mac[6], const u8 server_mac[6],
                     const char *naam)
{
    u8 frame[512];
    for (int i = 0; i < 512; i++)
        frame[i] = 0;
    for (int i = 0; i < 6; i++) {
        frame[i] = server_mac[i];
        frame[6 + i] = mac[i];
    }
    zet16be(frame + 12, 0x0800);           /* IPv4 */

    /* DNS-payload: kop + vraag (naam als labels) */
    u8 *dns = frame + 14 + 20 + 8;
    zet16be(dns + 0, dns_id);
    zet16be(dns + 2, 0x0100);              /* vraag, recursie gewenst */
    zet16be(dns + 4, 1);                   /* 1 vraag */
    int o = 12;
    const char *p = naam;
    while (*p) {
        int label_lengte = 0;
        while (p[label_lengte] && p[label_lengte] != '.')
            label_lengte++;
        if (label_lengte == 0 || label_lengte > 63 ||
            o + 1 + label_lengte + 5 > 512 - 42)
            return 0;
        dns[o++] = (u8)label_lengte;
        for (int i = 0; i < label_lengte; i++)
            dns[o++] = (u8)p[i];
        p += label_lengte;
        if (*p == '.')
            p++;
    }
    dns[o++] = 0;                          /* einde van de naam */
    zet16be(dns + o, 1);                   /* type A (IPv4-adres) */
    zet16be(dns + o + 2, 1);               /* klasse IN (internet) */
    o += 4;
    int dns_lengte = o;

    /* IPv4: van ons IP naar de DNS-server */
    u8 *ip = frame + 14;
    ip[0] = 0x45;
    zet16be(ip + 2, (u16)(20 + 8 + dns_lengte));
    zet16be(ip + 4, (u16)(0x4745 + dns_teller));
    ip[8] = 64;                            /* TTL */
    ip[9] = 17;                            /* UDP */
    for (int i = 0; i < 4; i++) {
        ip[12 + i] = dhcp_ip[i];
        ip[16 + i] = dhcp_dns[i];
    }
    zet16be(ip + 10, ip_checksum(ip, 20));

    /* UDP: onze poort naar poort 53, checksum 0 mag bij IPv4 */
    u8 *udp = frame + 14 + 20;
    zet16be(udp + 0, dns_poort);
    zet16be(udp + 2, 53);
    zet16be(udp + 4, (u16)(8 + dns_lengte));

    return rtl_stuur(io, frame, 14 + 20 + 8 + dns_lengte);
}

/* Is dit een geldige naam om op te zoeken? Letters, cijfers,
 * streepjes en punten; geen leeg label, geen punt aan het
 * begin of einde (een slotpunt mag wel en telt niet mee). */
static int dns_naam_geldig(const char *naam, char *schoon, int max)
{
    int lengte = str_len(naam);
    if (lengte > 0 && naam[lengte - 1] == '.')
        lengte--;                          /* slotpunt weghalen */
    if (lengte < 1 || lengte > 253 || lengte >= max)
        return 0;
    int label = 0;
    for (int i = 0; i < lengte; i++) {
        char c = naam[i];
        int letter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        int cijfer = (c >= '0' && c <= '9');
        if (c == '.') {
            if (label == 0 || label > 63 || naam[i - 1] == '-')
                return 0;
            label = 0;
        } else if (letter || cijfer || c == '-') {
            if (label == 0 && c == '-')
                return 0;
            label++;
        } else {
            return 0;
        }
        schoon[i] = c;
    }
    if (label == 0 || label > 63 || naam[lengte - 1] == '-')
        return 0;
    schoon[lengte] = '\0';
    return 1;
}

/* Zorg dat de RTL8139 aanstaat en we een IP hebben (DHCP).
 * Geeft 1 als we klaar zijn om pakketten te sturen. */
static int netwerk_klaar(void)
{
    if (net_actief && dhcp_ok)
        return 1;
    struct netwerkkaart kaart = zoek_netwerkkaart();
    if (!kaart.gevonden) {
        print("Ik zie nog geen netwerkkaart, dus internet\n");
        print("lukt niet. In QEMU zet je er een RTL8139\n");
        print("bij met: -netdev user,id=net0 -device rtl8139,netdev=net0\n");
        return 0;
    }
    if (!kaart.is_rtl) {
        print("Internet kan ik nu alleen met de RTL8139.\n");
        print("Voor de e1000 komt de driver in een latere les.\n");
        return 0;
    }
    net_io = (u16)(kaart.bar0 & ~3u);
    for (int i = 0; i < 6; i++)
        net_mac[i] = kaart.mac[i];
    rtl_init(net_io);
    net_actief = 1;
    print("Eerst een IP-adres vragen via DHCP...\n");
    if (dhcp_doe(net_io, net_mac) != 2) {
        print("Geen IP-adres gekregen via DHCP.\n");
        print("Eerlijk: zonder IP kan ik het internet niet op.\n");
        print("Typ 'internet' om te zien waar het vastloopt.\n");
        return 0;
    }
    print("Mijn IP-adres is ");
    print_ip(dhcp_ip);
    print(", DNS-server is ");
    print_ip(dhcp_dns);
    print(".\n");
    return 1;
}

/* MAC-adres van de volgende stap naar doel_ip: het doel zelf
 * als het in ons netwerk zit, anders de router. */
static int volgende_hop_mac(const u8 doel_ip[4], u8 mac_uit[6],
                            int uitgebreid)
{
    int zelfde_net = 1;
    for (int j = 0; j < 4; j++)
        if ((doel_ip[j] & dhcp_mask[j]) != (dhcp_ip[j] & dhcp_mask[j]))
            zelfde_net = 0;
    const u8 *volgende = zelfde_net ? doel_ip : dhcp_router;
    if (uitgebreid) {
        print("ARP: wie heeft IP-adres ");
        print_ip(volgende);
        print("?\n");
    }
    if (!arp_zoek(net_io, net_mac, volgende, mac_uit))
        return 0;
    if (uitgebreid) {
        print("ARP-antwoord: ");
        print_ip(volgende);
        print(" is MAC-adres ");
        print_mac(mac_uit);
        print(".\n");
    }
    return 1;
}

/* Naam opzoeken via DNS. Netwerk moet al klaar zijn.
 * Geeft 1 en vult ip_uit, of een negatieve foutcode:
 * -1 geen DNS-server, -2 geen ARP, -3 geen antwoord,
 * -4 serverfout (dns_rcode), -5 geen IPv4-adres. */
static int dns_opzoeken(const char *naam, u8 ip_uit[4], int uitgebreid)
{
    if (!dhcp_dns[0] && !dhcp_dns[1] && !dhcp_dns[2] && !dhcp_dns[3])
        return -1;
    u8 server_mac[6];
    if (!volgende_hop_mac(dhcp_dns, server_mac, uitgebreid))
        return -2;

    dns_teller++;
    dns_id = (u16)(0x4745 + dns_teller);
    dns_poort = (u16)(53000 + dns_teller);
    dns_rcode = 0;
    dns_aantal = 0;
    if (uitgebreid) {
        print("DNS-vraag aan ");
        print_ip(dhcp_dns);
        print(": waar woont ");
        print(naam);
        print("?\n");
    }
    int antwoord = 0;
    for (int poging = 0; poging < 3 && !antwoord; poging++) {
        if (!dns_stuur(net_io, net_mac, server_mac, naam))
            return -3;
        antwoord = rtl_wacht(net_io, 2000, dns_verwerk);
    }
    if (!antwoord)
        return -3;
    if (dns_rcode != 0)
        return -4;
    if (dns_aantal == 0)
        return -5;
    for (int j = 0; j < 4; j++)
        ip_uit[j] = dns_resultaten[0][j];
    kopieer_tekst(dns_laatste_naam, naam, sizeof(dns_laatste_naam));
    for (int j = 0; j < 4; j++)
        dns_laatste_ip[j] = ip_uit[j];
    dns_laatste_ok = 1;
    return 1;
}

/* Commando 'dns <naam>' (of 'zoek <naam>'): naam opzoeken */
static void dns_zoek(const char *arg)
{
    char naam[64];
    const char *gevraagd = (arg && *arg) ? arg : "coldmania.be";
    /* Alleen het eerste woord telt als naam */
    char eerste[64];
    int i = 0;
    while (gevraagd[i] && gevraagd[i] != ' ' && i < 63) {
        eerste[i] = gevraagd[i];
        i++;
    }
    eerste[i] = '\0';
    if (!dns_naam_geldig(eerste, naam, sizeof(naam))) {
        print("Dat ziet er niet uit als een geldige naam, ");
        print(gebruikersnaam);
        print(".\nBijvoorbeeld: dns coldmania.be\n");
        return;
    }

    print("Internet les 3: namen opzoeken met DNS.\n");
    if (!netwerk_klaar())
        return;
    u8 ip[4];
    int uitkomst = dns_opzoeken(naam, ip, 1);
    if (uitkomst == -1) {
        print("DHCP gaf geen DNS-server mee, dus ik weet niet\n");
        print("aan wie ik het moet vragen. Eerlijk: geen antwoord.\n");
        return;
    }
    if (uitkomst == -2) {
        print("Geen ARP-antwoord ontvangen.\n");
        print("Eerlijk: zonder MAC-adres kan ik de DNS-server\n");
        print("niet bereiken, dus geen antwoord.\n");
        return;
    }
    if (uitkomst == -3) {
        print("Geen DNS-antwoord ontvangen.\n");
        print("Eerlijk: ik weet niet waar ");
        print(naam);
        print(" woont.\n");
        return;
    }
    if (uitkomst == -4) {
        print("De DNS-server antwoordde met foutcode ");
        print_number(dns_rcode);
        print(".\n");
        if (dns_rcode == 3)
            print("Dat betekent: die naam bestaat niet.\n");
        print("Eerlijk: geen IP-adres gevonden voor ");
        print(naam);
        print(".\n");
        return;
    }
    if (uitkomst == -5) {
        print("De DNS-server antwoordde, maar zonder IPv4-adres\n");
        print("voor ");
        print(naam);
        print(".\nEerlijk: geen IP-adres gevonden.\n");
        return;
    }
    print("Gevonden! ");
    print(naam);
    print(" woont op IP-adres ");
    print_ip(ip);
    print(".\n");
    for (int j = 1; j < dns_aantal; j++) {
        print("Ook gevonden: ");
        print_ip(dns_resultaten[j]);
        print("\n");
    }
    print("Openen kan nu ook: browser ");
    print(naam);
    print("\nOf versleuteld met TLS: veilig ");
    print(naam);
    print("\n");
}

/* --- Internet, les 4: TCP + simpele browser (Netscape-stijl) ---
 * TCP is het gesprek zelf: eerst netjes hallo zeggen
 * (SYN -> SYN-ACK -> ACK), dan data sturen en ontvangen
 * met volgnummers en bevestigingen (ACK), en aan het einde
 * netjes afsluiten (FIN). Daarbovenop praten we HTTP:
 * "GET / HTTP/1.0" en de server stuurt de pagina terug.
 * Eerlijk: alleen http (poort 80). https heeft versleuteling
 * (TLS) nodig en dat is een latere les; sites die naar
 * https doorsturen, zoals coldmania.be, kunnen we dus nog
 * niet echt openen of op aanmelden. Geerts netscape-g past
 * hier niet in (veel te groot, gemaakt voor Linux/Windows),
 * dus dit is onze eigen kleine browser in Netscape-stijl. */

#define TCP_FIN 0x01
#define TCP_SYN 0x02
#define TCP_RST 0x04
#define TCP_PSH 0x08
#define TCP_ACK 0x10

static u8 tcp_server_ip[4];
static u8 tcp_server_mac[6];
static u16 tcp_lokaal_poort;
static u16 tcp_server_poort;
static u32 tcp_seq;              /* volgend nummer dat wij sturen */
static u32 tcp_ack_verwacht;     /* volgend nummer van de server */
static int tcp_verbonden;
static int tcp_reset;
static int tcp_server_gesloten;  /* FIN van de server ontvangen */
static int tcp_teller = 0;
static u8 tcp_frame[1536];

#define HTTP_MAX 8192
static char http_antwoord[HTTP_MAX];
static int http_lengte;
static int http_afgekapt;

static u32 lees32be(const u8 *p)
{
    return ((u32)p[0] << 24) | ((u32)p[1] << 16) |
           ((u32)p[2] << 8) | (u32)p[3];
}

static u32 checksum_som(const u8 *data, int lengte, u32 som)
{
    for (int i = 0; i + 1 < lengte; i += 2)
        som += (u32)((data[i] << 8) | data[i + 1]);
    if (lengte & 1)
        som += (u32)(data[lengte - 1] << 8);
    return som;
}

static u16 checksum_vouw(u32 som)
{
    while (som >> 16)
        som = (som & 0xffff) + (som >> 16);
    return (u16)~som;
}

/* TCP-checksum met pseudo-kop (bron, doel, protocol, lengte) */
static u16 tcp_checksum(const u8 bron[4], const u8 doel[4],
                        const u8 *segment, int lengte)
{
    u32 som = checksum_som(bron, 4, 0);
    som = checksum_som(doel, 4, som);
    som += 6;                              /* protocol TCP */
    som += (u32)lengte;
    som = checksum_som(segment, lengte, som);
    return checksum_vouw(som);
}

/* Eén TCP-segment versturen. Geeft 1 als het de deur uit is.
 * tcp_seq schuift hier niet op; dat doet de aanroeper. */
static int tcp_stuur(u8 vlaggen, const char *data, int data_lengte,
                     int met_mss)
{
    int tcp_kop = met_mss ? 24 : 20;
    int totaal = 14 + 20 + tcp_kop + data_lengte;
    if (totaal > 1536)
        return 0;
    for (int i = 0; i < totaal; i++)
        tcp_frame[i] = 0;
    for (int i = 0; i < 6; i++) {
        tcp_frame[i] = tcp_server_mac[i];
        tcp_frame[6 + i] = net_mac[i];
    }
    zet16be(tcp_frame + 12, 0x0800);       /* IPv4 */

    u8 *ip = tcp_frame + 14;
    ip[0] = 0x45;
    zet16be(ip + 2, (u16)(20 + tcp_kop + data_lengte));
    zet16be(ip + 4, (u16)(0x4745 + tcp_teller));
    ip[8] = 64;                            /* TTL */
    ip[9] = 6;                             /* TCP */
    for (int i = 0; i < 4; i++) {
        ip[12 + i] = dhcp_ip[i];
        ip[16 + i] = tcp_server_ip[i];
    }
    zet16be(ip + 10, ip_checksum(ip, 20));

    u8 *tcp = ip + 20;
    zet16be(tcp + 0, tcp_lokaal_poort);
    zet16be(tcp + 2, tcp_server_poort);
    zet32be(tcp + 4, tcp_seq);
    zet32be(tcp + 8, (vlaggen & TCP_ACK) ? tcp_ack_verwacht : 0);
    tcp[12] = (u8)((tcp_kop / 4) << 4);    /* kop-lengte */
    tcp[13] = vlaggen;
    zet16be(tcp + 14, 4096);               /* ontvangstvenster (past in ringbuffer) */
    if (met_mss) {                         /* optie: max. segment 1460 */
        tcp[20] = 2;
        tcp[21] = 4;
        zet16be(tcp + 22, 1460);
    }
    for (int i = 0; i < data_lengte; i++)
        tcp[tcp_kop + i] = (u8)data[i];
    zet16be(tcp + 16, tcp_checksum(dhcp_ip, tcp_server_ip, tcp,
                                   tcp_kop + data_lengte));
    return rtl_stuur(net_io, tcp_frame, totaal);
}

/* Ontvangen pakket verwerken als het van onze TCP-server is.
 * Geeft 1 als het relevant was (verbinding, data, FIN, RST). */
static int tcp_verwerk(const u8 *frame, int lengte)
{
    if (lengte < 14 + 20 + 20)
        return 0;
    if (lees16be(frame + 12) != 0x0800)
        return 0;
    const u8 *ip = frame + 14;
    int ihl = (ip[0] & 0x0f) * 4;
    if (ihl < 20 || ip[9] != 6)            /* geen TCP */
        return 0;
    for (int i = 0; i < 4; i++)
        if (ip[12 + i] != tcp_server_ip[i] || ip[16 + i] != dhcp_ip[i])
            return 0;                      /* niet van/naar ons gesprek */
    int ip_lengte = lees16be(ip + 2);
    if (ip_lengte < ihl + 20 || 14 + ip_lengte > lengte)
        return 0;
    const u8 *tcp = ip + ihl;
    int tcp_lengte = ip_lengte - ihl;
    if (lees16be(tcp + 0) != tcp_server_poort ||
        lees16be(tcp + 2) != tcp_lokaal_poort)
        return 0;
    if (tcp_checksum(tcp_server_ip, dhcp_ip, tcp, tcp_lengte) != 0)
        return 0;                          /* kapot pakket, negeren */
    int kop = (tcp[12] >> 4) * 4;
    if (kop < 20 || kop > tcp_lengte)
        return 0;
    u32 seq = lees32be(tcp + 4);
    u32 ack = lees32be(tcp + 8);
    u8 vlaggen = tcp[13];
    const u8 *data = tcp + kop;
    int data_lengte = tcp_lengte - kop;

    if (vlaggen & TCP_RST) {
        tcp_reset = 1;
        return 1;
    }
    if (!tcp_verbonden) {
        /* Wachten op SYN-ACK dat onze SYN bevestigt */
        if ((vlaggen & (TCP_SYN | TCP_ACK)) == (TCP_SYN | TCP_ACK) &&
            ack == tcp_seq + 1) {
            tcp_ack_verwacht = seq + 1;
            tcp_seq++;                     /* SYN telt als 1 byte */
            tcp_verbonden = 1;
            tcp_stuur(TCP_ACK, 0, 0, 0);
            return 1;
        }
        return 0;
    }

    int verschil = (int)(seq - tcp_ack_verwacht);
    if (verschil > 0) {
        /* Gat in de data: vraag met een ACK om het ontbrekende */
        tcp_stuur(TCP_ACK, 0, 0, 0);
        return 1;
    }
    if (verschil < 0) {                    /* (deel) al gehad */
        int overslaan = -verschil;
        if (overslaan >= data_lengte) {
            data_lengte = 0;
        } else {
            data += overslaan;
            data_lengte -= overslaan;
        }
    }
    int relevant = 0;
    if (data_lengte > 0) {
        for (int i = 0; i < data_lengte; i++) {
            if (http_lengte < HTTP_MAX - 1)
                http_antwoord[http_lengte++] = (char)data[i];
            else
                http_afgekapt = 1;
        }
        http_antwoord[http_lengte] = '\0';
        tcp_ack_verwacht += (u32)data_lengte;
        relevant = 1;
    }
    if ((vlaggen & TCP_FIN) && !tcp_server_gesloten &&
        seq + (u32)(tcp_lengte - kop) == tcp_ack_verwacht) {
        tcp_ack_verwacht++;                /* FIN telt als 1 byte */
        tcp_server_gesloten = 1;
        relevant = 1;
    }
    if (relevant)
        tcp_stuur(TCP_ACK, 0, 0, 0);
    return relevant;
}

/* TCP-verbinding opzetten: SYN -> SYN-ACK -> ACK */
static int tcp_verbind(const u8 server_ip[4], const u8 server_mac[6],
                       u16 poort)
{
    for (int i = 0; i < 4; i++)
        tcp_server_ip[i] = server_ip[i];
    for (int i = 0; i < 6; i++)
        tcp_server_mac[i] = server_mac[i];
    tcp_server_poort = poort;
    tcp_teller++;
    tcp_lokaal_poort = (u16)(49152 + (tcp_teller % 1000));
    tcp_seq = 0x47450000u + (u32)tcp_teller * 7919u;
    tcp_ack_verwacht = 0;
    tcp_verbonden = 0;
    tcp_reset = 0;
    tcp_server_gesloten = 0;
    http_lengte = 0;
    http_afgekapt = 0;
    http_antwoord[0] = '\0';

    for (int poging = 0; poging < 3 && !tcp_verbonden && !tcp_reset;
         poging++) {
        if (!tcp_stuur(TCP_SYN, 0, 0, 1))
            return 0;
        rtl_wacht(net_io, 2000, tcp_verwerk);
    }
    return tcp_verbonden;
}

/* Data sturen, antwoord verzamelen tot de server sluit
 * of het stil wordt, en netjes afsluiten met FIN. */
static int tcp_http_uitwisseling(const char *verzoek, int verzoek_lengte)
{
    if (!tcp_stuur(TCP_PSH | TCP_ACK, verzoek, verzoek_lengte, 0))
        return 0;
    tcp_seq += (u32)verzoek_lengte;

    int stil = 0;
    for (int totaal = 0; totaal < 15000 && !tcp_server_gesloten &&
         !tcp_reset; totaal += 500) {
        if (rtl_wacht(net_io, 500, tcp_verwerk))
            stil = 0;
        else
            stil += 500;
        if (http_lengte > 0 && stil >= 2000)
            break;
        if (http_lengte == 0 && stil >= 5000)
            break;
    }
    /* Netjes afsluiten: FIN sturen en even op antwoord wachten */
    if (!tcp_reset) {
        tcp_stuur(TCP_FIN | TCP_ACK, 0, 0, 0);
        tcp_seq++;
        rtl_wacht(net_io, 1000, tcp_verwerk);
    }
    tcp_verbonden = 0;
    return http_lengte > 0;
}

/* --- HTTP-antwoord leesbaar maken --- */
static char http_status[80];
static char http_titel[80];
static char http_tekst[HTTP_MAX];
static char http_doorverwijzing[128];

static int begint_met_ci(const char *tekst, const char *begin)
{
    int i = 0;
    while (begin[i]) {
        if (klein(tekst[i]) != klein(begin[i]))
            return 0;
        i++;
    }
    return 1;
}

static const char *zoek_ci(const char *tekst, const char *zoek)
{
    int zoek_lengte = str_len(zoek);
    for (int i = 0; tekst[i]; i++) {
        int j = 0;
        while (j < zoek_lengte && tekst[i + j] &&
               klein(tekst[i + j]) == klein(zoek[j]))
            j++;
        if (j == zoek_lengte)
            return tekst + i;
    }
    return 0;
}

/* Kopieer een regel (tot \r of \n) naar doel */
static void kopieer_regel(char *doel, int max, const char *bron)
{
    int i = 0;
    while (bron[i] && bron[i] != '\r' && bron[i] != '\n' && i < max - 1) {
        doel[i] = bron[i];
        i++;
    }
    doel[i] = '\0';
}

/* Chunked-antwoord uitpakken (lengte in hex voor elk stuk) */
static int http_dechunk(char *tekst, int lengte)
{
    int lees = 0, schrijf = 0;
    while (lees < lengte) {
        int stuk = 0, cijfers = 0;
        while (lees < lengte && tekst[lees] != '\r' && tekst[lees] != '\n') {
            char c = tekst[lees++];
            int waarde = -1;
            if (c >= '0' && c <= '9') waarde = c - '0';
            else if (c >= 'a' && c <= 'f') waarde = c - 'a' + 10;
            else if (c >= 'A' && c <= 'F') waarde = c - 'A' + 10;
            if (waarde >= 0) {
                stuk = stuk * 16 + waarde;
                cijfers++;
            }
        }
        while (lees < lengte && (tekst[lees] == '\r' || tekst[lees] == '\n'))
            lees++;
        if (!cijfers || stuk == 0)
            break;
        for (int i = 0; i < stuk && lees < lengte; i++)
            tekst[schrijf++] = tekst[lees++];
        while (lees < lengte && (tekst[lees] == '\r' || tekst[lees] == '\n'))
            lees++;
    }
    tekst[schrijf] = '\0';
    return schrijf;
}

/* HTML naar gewone tekst: tags weg, paar entiteiten vertalen */
static void html_naar_tekst(const char *html, char *uit, int max)
{
    int o = 0;
    int in_tag = 0;
    int vorige_spatie = 1;
    for (int i = 0; html[i] && o < max - 2; i++) {
        char c = html[i];
        if (c == '<') {
            in_tag = 1;
            if (!vorige_spatie) {
                uit[o++] = ' ';
                vorige_spatie = 1;
            }
            continue;
        }
        if (c == '>') {
            in_tag = 0;
            continue;
        }
        if (in_tag)
            continue;
        if (c == '&') {
            if (begint_met_ci(html + i, "&amp;")) { c = '&'; i += 4; }
            else if (begint_met_ci(html + i, "&lt;")) { c = '<'; i += 3; }
            else if (begint_met_ci(html + i, "&gt;")) { c = '>'; i += 3; }
            else if (begint_met_ci(html + i, "&quot;")) { c = '"'; i += 5; }
            else if (begint_met_ci(html + i, "&#39;")) { c = '\''; i += 4; }
            else if (begint_met_ci(html + i, "&nbsp;")) { c = ' '; i += 5; }
        }
        if (c == '\r' || c == '\t')
            c = ' ';
        if (c == ' ' || c == '\n') {
            if (vorige_spatie)
                continue;
            c = (c == '\n') ? '\n' : ' ';
            vorige_spatie = 1;
        } else if (c < ' ' || c >= 127) {
            continue;                      /* geen rare tekens op scherm */
        } else {
            vorige_spatie = 0;
        }
        uit[o++] = c;
    }
    while (o > 0 && (uit[o - 1] == ' ' || uit[o - 1] == '\n'))
        o--;
    uit[o] = '\0';
}

/* Status, titel, doorverwijzing en tekst uit het antwoord halen */
static void http_verwerk_antwoord(void)
{
    http_status[0] = '\0';
    http_titel[0] = '\0';
    http_tekst[0] = '\0';
    http_doorverwijzing[0] = '\0';
    kopieer_regel(http_status, sizeof(http_status), http_antwoord);

    const char *body = zoek_ci(http_antwoord, "\r\n\r\n");
    int kop_lengte;
    if (body) {
        kop_lengte = (int)(body - http_antwoord);
        body += 4;
    } else {
        body = zoek_ci(http_antwoord, "\n\n");
        if (body) {
            kop_lengte = (int)(body - http_antwoord);
            body += 2;
        } else {
            kop_lengte = http_lengte;
            body = http_antwoord + http_lengte;
        }
    }
    /* Alleen in de kop zoeken naar Location en chunked */
    char kop[2048];
    int kop_kopie = kop_lengte < 2047 ? kop_lengte : 2047;
    for (int i = 0; i < kop_kopie; i++)
        kop[i] = http_antwoord[i];
    kop[kop_kopie] = '\0';
    const char *loc = zoek_ci(kop, "\nlocation:");
    if (loc) {
        loc += 10;
        while (*loc == ' ')
            loc++;
        kopieer_regel(http_doorverwijzing,
                      sizeof(http_doorverwijzing), loc);
    }

    static char body_kopie[HTTP_MAX];
    int body_lengte = http_lengte - (int)(body - http_antwoord);
    if (body_lengte < 0)
        body_lengte = 0;
    if (body_lengte >= HTTP_MAX)
        body_lengte = HTTP_MAX - 1;
    for (int i = 0; i < body_lengte; i++)
        body_kopie[i] = body[i];
    body_kopie[body_lengte] = '\0';
    if (zoek_ci(kop, "transfer-encoding: chunked") ||
        zoek_ci(kop, "transfer-encoding:chunked"))
        http_dechunk(body_kopie, body_lengte);

    const char *titel = zoek_ci(body_kopie, "<title>");
    if (titel) {
        titel += 7;
        int i = 0;
        while (titel[i] && titel[i] != '<' &&
               i < (int)sizeof(http_titel) - 1) {
            if (titel[i] >= ' ' && titel[i] < 127)
                http_titel[i] = titel[i];
            else
                http_titel[i] = ' ';
            i++;
        }
        http_titel[i] = '\0';
    }
    html_naar_tekst(body_kopie, http_tekst, sizeof(http_tekst));
}

/* Pagina tonen in een Netscape-achtig venster */
static void browser_venster(const char *adres)
{
    clear_screen();
    for (int y = 1; y < 21; y++)
        for (int x = 0; x < VGA_WIDTH; x++)
            if ((x * 7 + y * 13) % 47 == 0)
                put_at(x, y, '.', 0x08);
    teken_menubalk();
    teken_kaart(2, 2, 76, 18, "Browser (Netscape-stijl)");

    /* Adresbalk zoals Netscape: label + wit vak met adres */
    print_at(5, 4, "Adres:", MAC_TEKST);
    for (int x = 12; x < 75; x++)
        put_at(x, 4, ' ', 0x7f);
    print_at_max(13, 4, adres, 61, 0x70);
    print_at_max(5, 5, http_status, 70, MAC_ACCENT);
    if (http_titel[0])
        print_at_max(5, 6, http_titel, 70, MAC_TEKST);

    /* Tekst met woordomslag, hoogstens 11 regels */
    int rij = 8;
    int kolom = 0;
    int laatste_rij = (http_doorverwijzing[0] || http_afgekapt) ? 17 : 18;
    const char *p = http_tekst;
    while (*p && rij <= laatste_rij) {
        if (*p == '\n') {
            rij++;
            kolom = 0;
            p++;
            continue;
        }
        int woord_lengte = 0;
        while (p[woord_lengte] && p[woord_lengte] != ' ' &&
               p[woord_lengte] != '\n')
            woord_lengte++;
        if (kolom > 0 && kolom + woord_lengte > 70 &&
            woord_lengte <= 70) {
            rij++;
            kolom = 0;
            if (rij > laatste_rij)
                break;
        }
        /* Woord tonen; een heel lang woord loopt door op
         * de volgende regel in plaats van afgekapt te worden */
        while (woord_lengte > 0 && rij <= laatste_rij) {
            int toon = woord_lengte;
            if (toon > 70 - kolom)
                toon = 70 - kolom;
            for (int i = 0; i < toon; i++)
                put_at(5 + kolom + i, rij, p[i], MAC_TEKST);
            kolom += toon;
            p += toon;
            woord_lengte -= toon;
            if (woord_lengte > 0) {
                rij++;
                kolom = 0;
            }
        }
        if (*p == ' ') {
            if (kolom < 70)
                kolom++;
            p++;
        }
    }
    if (!http_tekst[0])
        print_at(5, 8, "(geen leesbare tekst in het antwoord)", MAC_ZACHT);
    if (http_doorverwijzing[0]) {
        print_at(5, 18, "Doorverwijzing: ", MAC_ZACHT);
        print_at_max(21, 18, http_doorverwijzing, 54, MAC_ACCENT);
    } else if (http_afgekapt) {
        print_at(5, 18, "Pagina was langer dan mijn geheugen (8 KB).",
                 MAC_ZACHT);
    }

    teken_dock();
    print_centered(24, "Druk op een toets om terug te gaan", attr_soft);
    wacht_op_toets();
    clear_screen();
    teken_menubalk();
    cursor_x = 0;
    cursor_y = 2;
}

/* Is dit een IP-adres zoals 10.0.2.15? Dan geen DNS nodig. */
static int ip_letterlijk(const char *tekst, u8 ip[4])
{
    int deel = 0, waarde = 0, cijfers = 0;
    for (int i = 0;; i++) {
        char c = tekst[i];
        if (c >= '0' && c <= '9') {
            waarde = waarde * 10 + (c - '0');
            cijfers++;
            if (waarde > 255 || cijfers > 3)
                return 0;
        } else if (c == '.' || c == '\0') {
            if (!cijfers || deel > 3)
                return 0;
            ip[deel++] = (u8)waarde;
            waarde = 0;
            cijfers = 0;
            if (c == '\0')
                break;
        } else {
            return 0;
        }
    }
    return deel == 4;
}

/* Commando 'browser <adres>' (of 'open <adres>') */
static void browser(const char *arg)
{
    char invoer[160];
    const char *gevraagd = (arg && *arg) ? arg : "example.com";
    int i = 0;
    while (gevraagd[i] && gevraagd[i] != ' ' && i < 159) {
        invoer[i] = gevraagd[i];
        i++;
    }
    invoer[i] = '\0';

    const char *rest = invoer;
    if (begint_met_ci(rest, "https://")) {
        print("Voor https heb ik een apart commando, ");
        print(gebruikersnaam);
        print(":\n");
        print("veilig ");
        print(rest + 8);
        print("\nDan doe ik de TLS-handshake echt over TCP\n");
        print("en controleer ik het certificaat (les 15).\n");
        return;
    }
    if (begint_met_ci(rest, "http://"))
        rest += 7;

    /* Host[:poort] en pad splitsen */
    char host[64];
    char pad[128];
    int poort = 80;
    int h = 0;
    while (rest[h] && rest[h] != '/' && rest[h] != ':' && h < 63) {
        host[h] = rest[h];
        h++;
    }
    host[h] = '\0';
    const char *na_host = rest + h;
    if (*na_host == ':') {
        na_host++;
        poort = 0;
        int cijfers = 0;
        while (*na_host >= '0' && *na_host <= '9') {
            poort = poort * 10 + (*na_host - '0');
            na_host++;
            cijfers++;
        }
        if (!cijfers || poort < 1 || poort > 65535) {
            print("Die poort klopt niet. Bijvoorbeeld:\n");
            print("browser example.com\n");
            return;
        }
    }
    if (*na_host == '/')
        kopieer_tekst(pad, na_host, sizeof(pad));
    else if (*na_host == '\0')
        kopieer_tekst(pad, "/", sizeof(pad));
    else {
        print("Dat adres snap ik niet. Bijvoorbeeld:\n");
        print("browser example.com\n");
        return;
    }
    u8 server_ip[4];
    int is_ip = ip_letterlijk(host, server_ip);
    char schoon[64];
    if (!is_ip && !dns_naam_geldig(host, schoon, sizeof(schoon))) {
        print("Dat ziet er niet uit als een geldig adres, ");
        print(gebruikersnaam);
        print(".\nBijvoorbeeld: browser example.com\n");
        return;
    }
    if (!is_ip)
        kopieer_tekst(host, schoon, sizeof(host));

    print("Internet les 4: TCP en een browser.\n");
    if (!netwerk_klaar())
        return;
    if (!is_ip) {
        int uitkomst = dns_opzoeken(host, server_ip, 0);
        if (uitkomst != 1) {
            print("DNS: ik vind ");
            print(host);
            print(" niet");
            if (uitkomst == -4 && dns_rcode == 3)
                print(" (die naam bestaat niet)");
            print(".\nEerlijk: geen pagina om te openen.\n");
            print("Typ 'dns ");
            print(host);
            print("' om te zien waar het vastloopt.\n");
            return;
        }
        print("DNS: ");
        print(host);
        print(" woont op ");
        print_ip(server_ip);
        print(".\n");
    }
    u8 server_mac[6];
    if (!volgende_hop_mac(server_ip, server_mac, 0)) {
        print("Geen ARP-antwoord, dus ik kan de server\n");
        print("niet bereiken. Eerlijk: geen pagina.\n");
        return;
    }
    print("TCP: hallo zeggen tegen ");
    print_ip(server_ip);
    print(" poort ");
    print_number(poort);
    print(" (SYN)...\n");
    if (!tcp_verbind(server_ip, server_mac, (u16)poort)) {
        if (tcp_reset)
            print("De server weigerde de verbinding (RST).\n");
        else
            print("Geen antwoord op mijn SYN.\n");
        print("Eerlijk: geen verbinding, geen pagina.\n");
        return;
    }
    print("TCP verbonden (SYN-ACK ontvangen, ACK gestuurd).\n");

    char verzoek[384];
    int n = voeg_toe(verzoek, 0, "GET ");
    n = voeg_toe(verzoek, n, pad);
    n = voeg_toe(verzoek, n, " HTTP/1.0\r\nHost: ");
    n = voeg_toe(verzoek, n, host);
    if (poort != 80) {
        n = voeg_toe(verzoek, n, ":");
        n = voeg_getal_toe(verzoek, n, poort);
    }
    n = voeg_toe(verzoek, n,
                 "\r\nUser-Agent: Geert-Browser/1.0 (Netscape-stijl)"
                 "\r\nAccept: text/html, text/plain"
                 "\r\nConnection: close\r\n\r\n");
    print("HTTP: GET ");
    print(pad);
    print(" gestuurd, wachten op de pagina...\n");
    if (!tcp_http_uitwisseling(verzoek, n)) {
        if (tcp_reset)
            print("De server verbrak de verbinding (RST).\n");
        else
            print("Geen antwoord van de server ontvangen.\n");
        print("Eerlijk: geen pagina om te tonen.\n");
        return;
    }
    print("Pagina ontvangen: ");
    print_number(http_lengte);
    print(" bytes. Verbinding netjes gesloten (FIN).\n");
    http_verwerk_antwoord();

    char adres[224];
    int a = voeg_toe(adres, 0, "http://");
    a = voeg_toe(adres, a, host);
    if (poort != 80) {
        a = voeg_toe(adres, a, ":");
        a = voeg_getal_toe(adres, a, poort);
    }
    voeg_toe(adres, a, pad);
    browser_venster(adres);
    print("Terug bij Alissa, ");
    print(gebruikersnaam);
    print(". ");
    print(http_status);
    print("\n");
    if (begint_met_ci(http_doorverwijzing, "https://")) {
        print("De site stuurt door naar https. Probeer:\n");
        print("veilig ");
        print(host);
        print("\nDan controleer ik ook het certificaat.\n");
    }
    print("Waarmee kan ik helpen?\n");
}

/* --- Internet, les 5: versleuteling, eerste stap naar https ---
 * Eerlijk: echte https kan nog niet. Daarvoor moet Geert TLS
 * leren: een handshake met certificaten en echte sleutels.
 * Deze les legt de basis:
 *  - 'versleutel'/'ontsleutel': een eenvoudige oefen-
 *    versleuteling (XOR met een sleutelwoord). Leuk om te
 *    leren, maar GEEN echte beveiliging.
 *  - 'hash': SHA-256, wel een echte bouwsteen van TLS.
 *    Een hash is een vingerafdruk van tekst: dezelfde tekst
 *    geeft altijd dezelfde hash, en je kan de tekst er niet
 *    uit terughalen. TLS gebruikt hashes om te controleren
 *    dat er onderweg niets veranderd is. */

static u8 oefen_cijfertekst[96];
static int oefen_lengte = 0;
static const char oefen_sleutel[] = "geert";

/* Commando 'versleutel <tekst>': oefen-versleuteling met XOR.
 * Elke letter wordt gemengd met een letter van het
 * sleutelwoord; nog eens mengen geeft de letter terug.
 * Het resultaat tonen we als hex, want het zijn geen
 * leesbare letters meer. */
static void versleutel(const char *arg)
{
    if (!arg || !*arg) {
        print("Zo versleutel je tekst: versleutel <tekst>\n");
        print("Bijvoorbeeld: versleutel hallo geert\n");
        return;
    }
    int sleutel_lengte = str_len(oefen_sleutel);
    oefen_lengte = 0;
    while (arg[oefen_lengte] && oefen_lengte < 95) {
        oefen_cijfertekst[oefen_lengte] =
            (u8)(arg[oefen_lengte] ^
                 oefen_sleutel[oefen_lengte % sleutel_lengte]);
        oefen_lengte++;
    }
    print("Internet les 5: versleuteling (oefening).\n");
    print("Klaar tekst:      ");
    print(arg);
    print("\nVersleuteld (hex): ");
    for (int i = 0; i < oefen_lengte; i++) {
        print_hex2(oefen_cijfertekst[i]);
        if (i % 2 == 1 && i + 1 < oefen_lengte)
            put_char(' ');
    }
    print("\nTeruglezen kan met: ontsleutel\n");
    print("Eerlijk: dit is een oefen-versleuteling (XOR),\n");
    print("geen echte beveiliging. Iemand die het sleutel-\n");
    print("woord raadt, leest alles. https gebruikt TLS met\n");
    print("veel sterkere sleutels; typ 'https' voor uitleg.\n");
}

static int hex_waarde(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

/* Commando 'ontsleutel': maakt de laatste versleuteling
 * ongedaan. 'ontsleutel <hex>' kan ook, met hex van eerder. */
static void ontsleutel(const char *arg)
{
    u8 cijfertekst[96];
    int lengte = 0;
    if (arg && *arg) {
        int hoog = -1;
        for (int i = 0; arg[i]; i++) {
            if (arg[i] == ' ')
                continue;
            int waarde = hex_waarde(arg[i]);
            if (waarde < 0) {
                print("Dat is geen hex-tekst, ");
                print(gebruikersnaam);
                print(".\nBijvoorbeeld: ontsleutel 0f 1a 2b\n");
                print("Of typ gewoon 'ontsleutel' na 'versleutel'.\n");
                return;
            }
            if (hoog < 0) {
                hoog = waarde;
            } else {
                if (lengte < 95)
                    cijfertekst[lengte++] = (u8)((hoog << 4) | waarde);
                hoog = -1;
            }
        }
        if (hoog >= 0) {
            print("Hex-tekst moet een even aantal tekens hebben.\n");
            return;
        }
    } else {
        if (oefen_lengte == 0) {
            print("Er is nog niets versleuteld, ");
            print(gebruikersnaam);
            print(".\nTyp eerst: versleutel hallo geert\n");
            return;
        }
        lengte = oefen_lengte;
        for (int i = 0; i < lengte; i++)
            cijfertekst[i] = oefen_cijfertekst[i];
    }
    int sleutel_lengte = str_len(oefen_sleutel);
    print("Ontsleuteld: ");
    for (int i = 0; i < lengte; i++) {
        char c = (char)(cijfertekst[i] ^
                        oefen_sleutel[i % sleutel_lengte]);
        put_char(c >= ' ' && c < 127 ? c : '?');
    }
    put_char('\n');
}

/* --- SHA-256: echte vingerafdruk, bouwsteen van TLS --- */
static const u32 sha256_k[64] = {
    0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u,
    0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
    0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u,
    0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
    0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu,
    0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
    0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u,
    0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
    0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u,
    0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
    0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u,
    0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
    0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u,
    0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
    0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u,
    0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u
};

static u32 rotr32(u32 x, int n)
{
    return (x >> n) | (x << (32 - n));
}

static void sha256_blok(u32 staat[8], const u8 blok[64])
{
    u32 w[64];
    for (int i = 0; i < 16; i++)
        w[i] = ((u32)blok[i * 4] << 24) | ((u32)blok[i * 4 + 1] << 16) |
               ((u32)blok[i * 4 + 2] << 8) | (u32)blok[i * 4 + 3];
    for (int i = 16; i < 64; i++) {
        u32 s0 = rotr32(w[i - 15], 7) ^ rotr32(w[i - 15], 18) ^
                 (w[i - 15] >> 3);
        u32 s1 = rotr32(w[i - 2], 17) ^ rotr32(w[i - 2], 19) ^
                 (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    u32 a = staat[0], b = staat[1], c = staat[2], d = staat[3];
    u32 e = staat[4], f = staat[5], g = staat[6], h = staat[7];
    for (int i = 0; i < 64; i++) {
        u32 s1 = rotr32(e, 6) ^ rotr32(e, 11) ^ rotr32(e, 25);
        u32 kies = (e & f) ^ (~e & g);
        u32 t1 = h + s1 + kies + sha256_k[i] + w[i];
        u32 s0 = rotr32(a, 2) ^ rotr32(a, 13) ^ rotr32(a, 22);
        u32 meerderheid = (a & b) ^ (a & c) ^ (b & c);
        u32 t2 = s0 + meerderheid;
        h = g; g = f; f = e; e = d + t1;
        d = c; c = b; b = a; a = t1 + t2;
    }
    staat[0] += a; staat[1] += b; staat[2] += c; staat[3] += d;
    staat[4] += e; staat[5] += f; staat[6] += g; staat[7] += h;
}

static void sha256(const u8 *data, int lengte, u8 uit[32])
{
    u32 staat[8] = {
        0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au,
        0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u
    };
    int offset = 0;
    while (lengte - offset >= 64) {
        sha256_blok(staat, data + offset);
        offset += 64;
    }
    /* Laatste blok(ken): rest + 0x80 + nullen + lengte in bits */
    u8 staart[128];
    int rest = lengte - offset;
    for (int i = 0; i < 128; i++)
        staart[i] = 0;
    for (int i = 0; i < rest; i++)
        staart[i] = data[offset + i];
    staart[rest] = 0x80;
    int staart_lengte = (rest < 56) ? 64 : 128;
    u32 bits = (u32)lengte * 8u;
    staart[staart_lengte - 4] = (u8)(bits >> 24);
    staart[staart_lengte - 3] = (u8)(bits >> 16);
    staart[staart_lengte - 2] = (u8)(bits >> 8);
    staart[staart_lengte - 1] = (u8)bits;
    sha256_blok(staat, staart);
    if (staart_lengte == 128)
        sha256_blok(staat, staart + 64);
    for (int i = 0; i < 8; i++) {
        uit[i * 4]     = (u8)(staat[i] >> 24);
        uit[i * 4 + 1] = (u8)(staat[i] >> 16);
        uit[i * 4 + 2] = (u8)(staat[i] >> 8);
        uit[i * 4 + 3] = (u8)staat[i];
    }
}

/* Bekende testvector: SHA-256 van "abc" */
static const u8 sha256_abc[32] = {
    0xba, 0x78, 0x16, 0xbf, 0x8f, 0x01, 0xcf, 0xea,
    0x41, 0x41, 0x40, 0xde, 0x5d, 0xae, 0x22, 0x23,
    0xb0, 0x03, 0x61, 0xa3, 0x96, 0x17, 0x7a, 0x9c,
    0xb4, 0x10, 0xff, 0x61, 0xf2, 0x00, 0x15, 0xad
};

/* Commando 'hash <tekst>': SHA-256-vingerafdruk van de tekst.
 * Zonder tekst doet hij de bekende test met "abc". */
static void hash(const char *arg)
{
    const char *tekst = (arg && *arg) ? arg : "abc";
    u8 digest[32];
    sha256((const u8 *)tekst, str_len(tekst), digest);
    print("SHA-256 van '");
    print(tekst);
    print("':\n  ");
    for (int i = 0; i < 32; i++)
        print_hex2(digest[i]);
    print("\nEen hash is een vingerafdruk: dezelfde tekst\n");
    print("geeft altijd dezelfde hash, een letter anders\n");
    print("geeft een heel andere, en de tekst kan je er\n");
    print("niet uit terughalen. TLS gebruikt dit om te\n");
    print("zien dat er onderweg niets veranderd is.\n");
    /* Zelftest met de bekende testvector voor "abc" */
    u8 test[32];
    sha256((const u8 *)"abc", 3, test);
    int klopt = 1;
    for (int i = 0; i < 32; i++)
        if (test[i] != sha256_abc[i])
            klopt = 0;
    print(klopt ? "Zelftest: hash van 'abc' klopt met de\n"
                  "bekende testvector. Echt SHA-256 dus!\n"
                : "Zelftest: hash van 'abc' klopt NIET.\n");
}

/* Commando 'https' (of 'tls'): uitleg wat TLS doet en
 * wat Geert nog moet leren voor coldmania.be echt open kan. */
static void https_uitleg(void)
{
    print("Internet les 5 tot 15: wat doet https (TLS)?\n");
    print("Bij http kan iedereen onderweg meelezen en zelfs\n");
    print("de pagina veranderen. Bij https spreken browser\n");
    print("en site eerst geheime sleutels af (de handshake),\n");
    print("controleert de browser met een certificaat dat\n");
    print("de site echt is wie hij zegt, en gaat daarna\n");
    print("alles versleuteld over de lijn. Hashes zoals\n");
    print("SHA-256 (typ 'hash abc') bewaken dat er niets\n");
    print("veranderd is onderweg.\n");
    print("Sinds les 11 kan Geert de handshake echt over\n");
    print("TCP doen en versleuteld praten: typ\n");
    print("'veilig coldmania.be', en sinds les 15\n");
    print("controleert Alissa daar het certificaat:\n");
    print("keten, naam, datum en CertificateVerify.\n");
    print("Eerlijk: alleen tot haar ene ingebouwde\n");
    print("oefen-root. Oefenen kan met\n");
    print("'versleutel <tekst>' en 'ontsleutel', maar dat is\n");
    print("speelgoed, geen echte beveiliging. Toevals-\n");
    print("getallen en sleutels afspreken kan hij nu als\n");
    print("oefening (typ 'toevalsgetal' en 'sleutel'), en\n");
    print("echt versleutelen met ChaCha20 kan hij ook\n");
    print("(typ 'geheim hallo geert' en 'ongeheim'), en\n");
    print("bewaken tegen knoeien met Poly1305 ook\n");
    print("(typ 'bewaak hallo geert' en 'controleer'),\n");
    print("en sinds les 9 kan hij ook de echte\n");
    print("sleutelafspraak X25519 en een hele TLS-\n");
    print("handshake naspelen (typ 'handshake'), en\n");
    print("sinds les 10 handtekeningen tekenen en\n");
    print("controleren met Ed25519 (typ\n");
    print("'handtekening').\n");
    print("De vertrouwensketen volgen tot een\n");
    print("vertrouwde root, met naam en datum, kan\n");
    print("sinds les 14: typ 'keten'. Het X.509-\n");
    print("certificaat lezen kan sinds les 12\n");
    print("('certificaat lees') en de ECDSA-\n");
    print("handtekening controleren sinds les 13\n");
    print("(typ 'ecdsa'). Dat alles zit sinds les 15\n");
    print("in 'veilig'; een echte root-lijst voor\n");
    print("echte sites moet nog komen. De handshake\n");
    print("over TCP kan\n");
    print("sinds les 11: typ 'veilig coldmania.be'.\n");
}

/* --- Internet, les 6: toevalsgetallen en sleutels afspreken ---
 * Volgende TLS-bouwstenen na SHA-256 (les 5):
 *  - 'toevalsgetal': verse toevalsbytes. Heeft de processor
 *    RDRAND, dan komt het toeval uit de hardware. Anders
 *    mengen we timer (PIT), klok (RTC) en de processorteller
 *    (RDTSC) met SHA-256. Eerlijk: die tweede bron is zwakker
 *    en niet goed genoeg voor echte sleutels.
 *  - 'sleutel': Diffie-Hellman als oefening met kleine
 *    getallen. Twee kanten spreken een geheim af zonder het
 *    ooit te versturen. Echte TLS doet hetzelfde idee met
 *    enorme getallen (X25519) en verse toevalsgetallen. */

static void cpuid1(u32 *ecx, u32 *edx)
{
    u32 eax, ebx;
    __asm__ volatile ("push %%ebx\n\t"
                      "cpuid\n\t"
                      "mov %%ebx, %1\n\t"
                      "pop %%ebx"
                      : "=a"(eax), "=r"(ebx), "=c"(*ecx), "=d"(*edx)
                      : "a"(1u));
    (void)eax; (void)ebx;
}

/* RDRAND: toevalsgetal rechtstreeks uit de processor.
 * Geeft 1 als het gelukt is. */
static int rdrand32(u32 *uit)
{
    for (int poging = 0; poging < 10; poging++) {
        u8 gelukt;
        __asm__ volatile ("rdrand %0\n\t"
                          "setc %1"
                          : "=r"(*uit), "=qm"(gelukt));
        if (gelukt)
            return 1;
    }
    return 0;
}

/* Processorteller (RDTSC): telt razendsnel, dus het exacte
 * moment waarop je hem leest is moeilijk te voorspellen. */
static u32 processorteller(void)
{
    u32 ecx, edx;
    cpuid1(&ecx, &edx);
    if (!(edx & (1u << 4)))   /* geen RDTSC op deze processor */
        return (u32)pit_teller() * 2654435761u;
    u32 laag, hoog;
    __asm__ volatile ("rdtsc" : "=a"(laag), "=d"(hoog));
    return laag ^ (hoog << 1) ^ (hoog >> 3);
}

static u8 toeval_pool[32];
static u32 toeval_teller = 0;

/* Vul 'uit' met toevalsbytes. Geeft 1 als RDRAND (hardware)
 * de bron was, 0 als het de zwakkere timer/klok-mix was. */
static int toeval_bytes(u8 *uit, int aantal)
{
    u8 materiaal[96];
    int pos = 0;
    int rdrand_ok = 0;
    u32 ecx, edx;
    cpuid1(&ecx, &edx);
    if (ecx & (1u << 30)) {           /* processor heeft RDRAND */
        for (int i = 0; i < 8; i++) {
            u32 w;
            if (rdrand32(&w)) {
                rdrand_ok = 1;
                materiaal[pos++] = (u8)w;
                materiaal[pos++] = (u8)(w >> 8);
                materiaal[pos++] = (u8)(w >> 16);
                materiaal[pos++] = (u8)(w >> 24);
            }
        }
    }
    /* Altijd ook timer/klok/teller mengen: kleine timing-
     * verschillen (jitter) maken het minder voorspelbaar. */
    for (int i = 0; i < 8; i++) {
        wacht_ms(1);
        u32 w = processorteller() ^ ((u32)pit_teller() << 7) ^
                (toeval_teller * 1103515245u);
        materiaal[pos++] = (u8)w;
        materiaal[pos++] = (u8)(w >> 8);
        materiaal[pos++] = (u8)(w >> 16);
        materiaal[pos++] = (u8)(w >> 24);
    }
    struct rtc t;
    rtc_lees(&t);
    materiaal[pos++] = (u8)t.sec;
    materiaal[pos++] = (u8)t.min;
    materiaal[pos++] = (u8)t.hour;
    materiaal[pos++] = (u8)t.day;
    materiaal[pos++] = (u8)t.month;
    materiaal[pos++] = (u8)(t.year & 0xff);
    toeval_teller++;
    materiaal[pos++] = (u8)toeval_teller;
    materiaal[pos++] = (u8)(toeval_teller >> 8);
    materiaal[pos++] = (u8)(toeval_teller >> 16);
    materiaal[pos++] = (u8)(toeval_teller >> 24);

    /* SHA-256 als mengmachine: uit het materiaal maken we
     * een pool, en daaruit zoveel bytes als nodig. */
    sha256(materiaal, pos, toeval_pool);
    int gemaakt = 0;
    while (gemaakt < aantal) {
        u8 invoer[36];
        u8 blok[32];
        for (int i = 0; i < 32; i++)
            invoer[i] = toeval_pool[i];
        toeval_teller++;
        invoer[32] = (u8)toeval_teller;
        invoer[33] = (u8)(toeval_teller >> 8);
        invoer[34] = (u8)(toeval_teller >> 16);
        invoer[35] = (u8)(toeval_teller >> 24);
        sha256(invoer, 36, blok);
        for (int i = 0; i < 32 && gemaakt < aantal; i++)
            uit[gemaakt++] = blok[i];
        sha256(toeval_pool, 32, toeval_pool);  /* pool verversen */
    }
    return rdrand_ok;
}

/* Commando 'toevalsgetal' (of 'willekeurig') */
static void toevalsgetal(void)
{
    u8 bytes[16];
    int rdrand_ok = toeval_bytes(bytes, 16);
    print("Internet les 6: toevalsgetallen.\n");
    print("Toevalsbytes (hex):\n  ");
    for (int i = 0; i < 16; i++) {
        print_hex2(bytes[i]);
        if (i % 2 == 1 && i + 1 < 16)
            put_char(' ');
    }
    u32 getal = ((u32)bytes[0] << 24) | ((u32)bytes[1] << 16) |
                ((u32)bytes[2] << 8) | (u32)bytes[3];
    print("\nAls getal (0 tot 999999): ");
    print_number((int)(getal % 1000000u));
    print("\nBron: ");
    if (rdrand_ok) {
        print("RDRAND, toeval uit de processor zelf.\n");
    } else {
        print("timer, klok en processorteller gemengd\n");
        print("met SHA-256. Eerlijk: zwakker dan hardware-\n");
        print("toeval, niet goed genoeg voor echte sleutels.\n");
    }
    print("TLS heeft dit nodig: elke verbinding begint met\n");
    print("verse toevalsgetallen, zodat de sleutels nooit\n");
    print("hetzelfde zijn. Typ 'sleutel' voor de volgende stap.\n");
}

/* Machtsverheffen met rest: (basis ^ exponent) mod modulus.
 * Modulus blijft klein in deze oefening, dus alles past
 * ruim in 32 bits. */
static int mod_macht(int basis, int exponent, int modulus)
{
    int uitkomst = 1 % modulus;
    int b = basis % modulus;
    while (exponent > 0) {
        if (exponent & 1)
            uitkomst = (uitkomst * b) % modulus;
        b = (b * b) % modulus;
        exponent >>= 1;
    }
    return uitkomst;
}

/* Sessiesleutel uit les 6, bewaard voor les 7 ('geheim').
 * Eerlijk: gemaakt uit de kleine Diffie-Hellman-oefening,
 * dus de sleutel zelf is nog zwak, ook al is ChaCha20 echt. */
static u8 sessiesleutel[32];
static int sessiesleutel_klaar = 0;

/* Commando 'sleutel': Diffie-Hellman-oefening. Jij en de
 * site spreken een geheim af dat nooit over de lijn gaat. */
static void sleutel(void)
{
    const int p = 10007;   /* priemgetal, openlijk afgesproken */
    const int g = 5;       /* startgetal, ook openlijk */
    u8 bytes[8];
    toeval_bytes(bytes, 8);
    int a = 2 + (int)(((unsigned)bytes[0] << 8 | bytes[1]) % 10000u);
    int b = 2 + (int)(((unsigned)bytes[2] << 8 | bytes[3]) % 10000u);
    int A = mod_macht(g, a, p);   /* dit stuur jij openlijk */
    int B = mod_macht(g, b, p);   /* dit stuurt de site openlijk */
    int geheim_jij  = mod_macht(B, a, p);
    int geheim_site = mod_macht(A, b, p);

    print("Internet les 6: sleutel afspreken (oefening).\n");
    print("Openlijk afgesproken: p=");
    print_number(p);
    print(", g=");
    print_number(g);
    print(".\nJouw geheime getal a=");
    print_number(a);
    print(" (stuur je nooit mee).\n");
    print("Site geheim b=");
    print_number(b);
    print(" (hier alleen getoond als oefening).\n");
    print("Jij stuurt openlijk A=g^a mod p = ");
    print_number(A);
    print("\nSite stuurt openlijk B=g^b mod p = ");
    print_number(B);
    print("\nJij rekent B^a mod p = ");
    print_number(geheim_jij);
    print("\nSite rekent A^b mod p = ");
    print_number(geheim_site);
    if (geheim_jij == geheim_site)
        print("\nZelfde uitkomst: dat is het gedeelde geheim!\n");
    else
        print("\nOeps, niet hetzelfde. Er ging iets mis.\n");

    /* Van het gedeelde geheim maakt TLS met een hash de
     * echte sessiesleutels. Hier alleen het eerste deel. */
    u8 invoer[20];
    const char *label = "geert-sleutel-";
    int pos = 0;
    while (label[pos]) {
        invoer[pos] = (u8)label[pos];
        pos++;
    }
    invoer[pos++] = (u8)geheim_jij;
    invoer[pos++] = (u8)(geheim_jij >> 8);
    invoer[pos++] = (u8)(geheim_jij >> 16);
    invoer[pos++] = (u8)(geheim_jij >> 24);
    u8 sessie[32];
    sha256(invoer, pos, sessie);
    for (int i = 0; i < 32; i++)
        sessiesleutel[i] = sessie[i];
    sessiesleutel_klaar = 1;
    print("Sessiesleutel (SHA-256, eerste deel): ");
    for (int i = 0; i < 8; i++)
        print_hex2(sessie[i]);
    print("\nEen meekijker ziet alleen p, g, A en B en kent\n");
    print("het geheim niet. Eerlijk: p is hier piepklein en\n");
    print("zo te kraken. Echte TLS gebruikt enorme getallen\n");
    print("(X25519) met verse toevalsgetallen per verbinding.\n");
    print("Nu kan je echt versleutelen met deze sleutel:\n");
    print("typ 'geheim hallo geert' (internet les 7).\n");
}

/* --- Internet, les 7: echte versleuteling met ChaCha20 ---
 * ChaCha20 is een echte, moderne versleuteling die ook in
 * TLS (https) gebruikt wordt, samen met Poly1305 als
 * bewaking. Het werkt als een sleutelstroom: uit de
 * geheime sessiesleutel (les 6), een verse nonce (een
 * openlijk toevalsgetal dat maar een keer gebruikt wordt)
 * en een teller maakt ChaCha20 een stroom schijnbaar
 * willekeurige bytes. Die mengen we met XOR met de tekst:
 * versleutelen en ontsleutelen zijn dezelfde bewerking.
 * Zonder de sleutel is de cijfertekst niet te lezen.
 * Eerlijk: het algoritme is echt, maar onze sessiesleutel
 * komt nog uit de kleine Diffie-Hellman-oefening en er is
 * nog geen Poly1305-bewaking, dus dit is nog geen https. */

static u32 rotl32(u32 x, int n)
{
    return (x << n) | (x >> (32 - n));
}

static u32 laad32_le(const u8 *p)
{
    return (u32)p[0] | ((u32)p[1] << 8) |
           ((u32)p[2] << 16) | ((u32)p[3] << 24);
}

static void bewaar32_le(u8 *p, u32 v)
{
    p[0] = (u8)v;
    p[1] = (u8)(v >> 8);
    p[2] = (u8)(v >> 16);
    p[3] = (u8)(v >> 24);
}

/* Kwartaalronde: het hart van ChaCha20. Vier woorden worden
 * met optellen, XOR en draaien door elkaar gemengd. */
static void chacha20_kwartaal(u32 *a, u32 *b, u32 *c, u32 *d)
{
    *a += *b; *d = rotl32(*d ^ *a, 16);
    *c += *d; *b = rotl32(*b ^ *c, 12);
    *a += *b; *d = rotl32(*d ^ *a, 8);
    *c += *d; *b = rotl32(*b ^ *c, 7);
}

/* Een blok van 64 sleutelstroom-bytes maken (RFC 8439). */
static void chacha20_blok(const u8 sleutel[32],
                          const u8 nonce[12], u32 teller,
                          u8 uit[64])
{
    u32 staat[16];
    staat[0] = 0x61707865u;   /* "expa" */
    staat[1] = 0x3320646eu;   /* "nd 3" */
    staat[2] = 0x79622d32u;   /* "2-by" */
    staat[3] = 0x6b206574u;   /* "te k" */
    for (int i = 0; i < 8; i++)
        staat[4 + i] = laad32_le(sleutel + i * 4);
    staat[12] = teller;
    for (int i = 0; i < 3; i++)
        staat[13 + i] = laad32_le(nonce + i * 4);

    u32 werk[16];
    for (int i = 0; i < 16; i++)
        werk[i] = staat[i];

    /* 20 rondes = 10 dubbele rondes: eerst de kolommen,
     * dan de diagonalen. Vandaar de naam ChaCha20. */
    for (int ronde = 0; ronde < 10; ronde++) {
        chacha20_kwartaal(&werk[0], &werk[4], &werk[8], &werk[12]);
        chacha20_kwartaal(&werk[1], &werk[5], &werk[9], &werk[13]);
        chacha20_kwartaal(&werk[2], &werk[6], &werk[10], &werk[14]);
        chacha20_kwartaal(&werk[3], &werk[7], &werk[11], &werk[15]);
        chacha20_kwartaal(&werk[0], &werk[5], &werk[10], &werk[15]);
        chacha20_kwartaal(&werk[1], &werk[6], &werk[11], &werk[12]);
        chacha20_kwartaal(&werk[2], &werk[7], &werk[8], &werk[13]);
        chacha20_kwartaal(&werk[3], &werk[4], &werk[9], &werk[14]);
    }
    for (int i = 0; i < 16; i++)
        bewaar32_le(uit + i * 4, werk[i] + staat[i]);
}

/* Versleutelen en ontsleutelen zijn dezelfde bewerking:
 * tekst mengen (XOR) met de sleutelstroom. */
static void chacha20(const u8 sleutel[32], const u8 nonce[12],
                     const u8 *in, u8 *uit, int lengte)
{
    u32 teller = 1;
    int pos = 0;
    while (pos < lengte) {
        u8 blok[64];
        chacha20_blok(sleutel, nonce, teller, blok);
        teller++;
        for (int i = 0; i < 64 && pos < lengte; i++, pos++)
            uit[pos] = (u8)(in[pos] ^ blok[i]);
    }
}

/* Bekende testvector: sleutel en nonce allemaal nul en
 * teller 0 geeft deze sleutelstroom. Onze berichten starten
 * de teller op 1, dus de zelftest roept het blok
 * rechtstreeks aan met teller 0. */
static const u8 chacha20_nul[32] = {
    0x76, 0xb8, 0xe0, 0xad, 0xa0, 0xf1, 0x3d, 0x90,
    0x40, 0x5d, 0x6a, 0xe5, 0x53, 0x86, 0xbd, 0x28,
    0xbd, 0xd2, 0x19, 0xb8, 0xa0, 0x8d, 0xed, 0x1a,
    0xa8, 0x36, 0xef, 0xcc, 0x8b, 0x77, 0x0d, 0xc7
};

static int chacha20_zelftest(void)
{
    u8 nul_sleutel[32];
    u8 nul_nonce[12];
    u8 blok[64];
    for (int i = 0; i < 32; i++)
        nul_sleutel[i] = 0;
    for (int i = 0; i < 12; i++)
        nul_nonce[i] = 0;
    chacha20_blok(nul_sleutel, nul_nonce, 0, blok);
    for (int i = 0; i < 32; i++)
        if (blok[i] != chacha20_nul[i])
            return 0;
    return 1;
}

static u8 geheim_cijfertekst[96];
static int geheim_lengte = 0;
static u8 geheim_nonce[12];

/* Commando 'geheim <tekst>': echt versleutelen met
 * ChaCha20 en de sessiesleutel uit les 6. */
static void geheim(const char *arg)
{
    if (!arg || !*arg) {
        print("Zo versleutel je echt: geheim <tekst>\n");
        print("Bijvoorbeeld: geheim hallo geert\n");
        return;
    }
    if (!sessiesleutel_klaar) {
        print("Eerst een sessiesleutel afspreken (les 6):\n");
        sleutel();
        print("\n");
    }
    /* Verse nonce per bericht: mag openlijk mee, maar mag
     * nooit twee keer met dezelfde sleutel gebruikt worden. */
    toeval_bytes(geheim_nonce, 12);
    geheim_lengte = 0;
    while (arg[geheim_lengte] && geheim_lengte < 95)
        geheim_lengte++;
    chacha20(sessiesleutel, geheim_nonce, (const u8 *)arg,
             geheim_cijfertekst, geheim_lengte);

    print("Internet les 7: echte versleuteling (ChaCha20).\n");
    print("Klaar tekst:       ");
    print(arg);
    print("\nNonce (openlijk):  ");
    for (int i = 0; i < 12; i++)
        print_hex2(geheim_nonce[i]);
    print("\nVersleuteld (hex): ");
    for (int i = 0; i < geheim_lengte; i++) {
        print_hex2(geheim_cijfertekst[i]);
        if (i % 2 == 1 && i + 1 < geheim_lengte)
            put_char(' ');
    }
    print("\nTeruglezen kan met: ongeheim\n");
    print(chacha20_zelftest()
          ? "Zelftest: ChaCha20 klopt met de bekende\n"
            "testvector. Dit is dezelfde versleuteling\n"
            "als in https (TLS), geen speelgoed meer.\n"
          : "Zelftest: ChaCha20 klopt NIET.\n");
    print("Tip: typ eerst 'handshake' (les 9), dan komt\n");
    print("de sleutel uit echte X25519 in plaats van de\n");
    print("kleine oefening van les 6. Bewaking tegen\n");
    print("knoeien kan sinds les 8 met 'bewaak'.\n");
}

/* Commando 'ongeheim': ontsleutelt het laatste 'geheim'.
 * 'ongeheim <hex>' kan ook, met dezelfde sleutel en nonce. */
static void ongeheim(const char *arg)
{
    u8 cijfertekst[96];
    int lengte = 0;
    if (!sessiesleutel_klaar || geheim_lengte == 0) {
        print("Er is nog geen geheim, ");
        print(gebruikersnaam);
        print(".\nTyp eerst: geheim hallo geert\n");
        return;
    }
    if (arg && *arg) {
        int hoog = -1;
        for (int i = 0; arg[i]; i++) {
            if (arg[i] == ' ')
                continue;
            int waarde = hex_waarde(arg[i]);
            if (waarde < 0) {
                print("Dat is geen hex-tekst, ");
                print(gebruikersnaam);
                print(".\nBijvoorbeeld: ongeheim 1a 2b 3c\n");
                print("Of typ gewoon 'ongeheim' na 'geheim'.\n");
                return;
            }
            if (hoog < 0) {
                hoog = waarde;
            } else {
                if (lengte < 95)
                    cijfertekst[lengte++] =
                        (u8)((hoog << 4) | waarde);
                hoog = -1;
            }
        }
        if (hoog >= 0) {
            print("Hex-tekst moet een even aantal tekens hebben.\n");
            return;
        }
    } else {
        lengte = geheim_lengte;
        for (int i = 0; i < lengte; i++)
            cijfertekst[i] = geheim_cijfertekst[i];
    }
    u8 klaar[96];
    chacha20(sessiesleutel, geheim_nonce, cijfertekst,
             klaar, lengte);
    print("Ontsleuteld met ChaCha20: ");
    for (int i = 0; i < lengte; i++) {
        char c = (char)klaar[i];
        put_char(c >= ' ' && c < 127 ? c : '?');
    }
    put_char('\n');
}

/* --- Internet, les 8: bewaking met Poly1305 + certificaten ---
 * Versleutelen alleen (les 7) verbergt de tekst, maar een
 * aanvaller kan onderweg bits omdraaien en de ontvanger
 * merkt niets. https gebruikt daarom ChaCha20-Poly1305:
 * eerst versleutelen, daarna een zegel (Poly1305) over de
 * cijfertekst. Klopt het zegel niet, dan is er geknoeid
 * en wordt het bericht geweigerd.
 * Poly1305 rekent met een geheim getal r (geklemd) modulo
 * het priemgetal 2^130-5, in stukjes van 26 bits, en telt
 * er een tweede geheim s bij op. De eenmalige Poly1305-
 * sleutel komt, net als in TLS, uit ChaCha20-blok 0; de
 * tekst zelf wordt versleuteld vanaf blok 1.
 * Eerlijk: algoritme en opbouw zijn echt (RFC 8439), maar
 * onze sessiesleutel komt nog uit de kleine Diffie-
 * Hellman-oefening en certificaten controleren kan nog
 * niet. Dit is dus nog geen echte https. */

typedef unsigned long long u64;

static void poly1305(const u8 sleutel[32], const u8 *bericht,
                     int lengte, u8 zegel[16])
{
    u32 t0 = laad32_le(sleutel);
    u32 t1 = laad32_le(sleutel + 4);
    u32 t2 = laad32_le(sleutel + 8);
    u32 t3 = laad32_le(sleutel + 12);
    /* r in 5 stukjes van 26 bits, met de klem van RFC 8439 */
    u64 r0 = t0 & 0x3ffffffu;
    u64 r1 = ((t0 >> 26) | (t1 << 6)) & 0x3ffff03u;
    u64 r2 = ((t1 >> 20) | (t2 << 12)) & 0x3ffc0ffu;
    u64 r3 = ((t2 >> 14) | (t3 << 18)) & 0x3f03fffu;
    u64 r4 = (t3 >> 8) & 0x00fffffu;
    u64 s1 = r1 * 5, s2 = r2 * 5, s3 = r3 * 5, s4 = r4 * 5;
    u64 h0 = 0, h1 = 0, h2 = 0, h3 = 0, h4 = 0;

    while (lengte > 0) {
        int blok_lengte = lengte > 16 ? 16 : lengte;
        u8 buf[16];
        for (int i = 0; i < 16; i++)
            buf[i] = 0;
        for (int i = 0; i < blok_lengte; i++)
            buf[i] = bericht[i];
        u64 hibit;
        if (blok_lengte == 16) {
            hibit = (u64)1 << 24;  /* de extra 1-bit bovenaan */
        } else {
            buf[blok_lengte] = 1;  /* 1-byte achter kort blok */
            hibit = 0;
        }
        t0 = laad32_le(buf);
        t1 = laad32_le(buf + 4);
        t2 = laad32_le(buf + 8);
        t3 = laad32_le(buf + 12);
        h0 += t0 & 0x3ffffffu;
        h1 += ((t0 >> 26) | (t1 << 6)) & 0x3ffffffu;
        h2 += ((t1 >> 20) | (t2 << 12)) & 0x3ffffffu;
        h3 += ((t2 >> 14) | (t3 << 18)) & 0x3ffffffu;
        h4 += (t3 >> 8) | hibit;

        /* h = h * r modulo 2^130-5 (stukjes boven 130 bits
         * tellen 5 keer mee aan de onderkant) */
        u64 d0 = h0 * r0 + h1 * s4 + h2 * s3 + h3 * s2 + h4 * s1;
        u64 d1 = h0 * r1 + h1 * r0 + h2 * s4 + h3 * s3 + h4 * s2;
        u64 d2 = h0 * r2 + h1 * r1 + h2 * r0 + h3 * s4 + h4 * s3;
        u64 d3 = h0 * r3 + h1 * r2 + h2 * r1 + h3 * r0 + h4 * s4;
        u64 d4 = h0 * r4 + h1 * r3 + h2 * r2 + h3 * r1 + h4 * r0;
        u64 c;
        c = d0 >> 26; h0 = d0 & 0x3ffffffu; d1 += c;
        c = d1 >> 26; h1 = d1 & 0x3ffffffu; d2 += c;
        c = d2 >> 26; h2 = d2 & 0x3ffffffu; d3 += c;
        c = d3 >> 26; h3 = d3 & 0x3ffffffu; d4 += c;
        c = d4 >> 26; h4 = d4 & 0x3ffffffu; h0 += c * 5;
        c = h0 >> 26; h0 &= 0x3ffffffu; h1 += c;

        bericht += blok_lengte;
        lengte -= blok_lengte;
    }

    /* Laatste overdrachten netjes verdelen */
    u64 c;
    c = h1 >> 26; h1 &= 0x3ffffffu; h2 += c;
    c = h2 >> 26; h2 &= 0x3ffffffu; h3 += c;
    c = h3 >> 26; h3 &= 0x3ffffffu; h4 += c;
    c = h4 >> 26; h4 &= 0x3ffffffu; h0 += c * 5;
    c = h0 >> 26; h0 &= 0x3ffffffu; h1 += c;

    /* Als h nog groter is dan 2^130-5, trek dat eraf */
    u64 h[5] = {h0, h1, h2, h3, h4};
    const u64 p[5] = {0x3fffffbu, 0x3ffffffu, 0x3ffffffu,
                      0x3ffffffu, 0x3ffffffu};
    int groter = 1;
    for (int i = 4; i >= 0; i--) {
        if (h[i] > p[i]) { groter = 1; break; }
        if (h[i] < p[i]) { groter = 0; break; }
    }
    if (groter) {
        int leen = 0;
        for (int i = 0; i < 5; i++) {
            u64 aftrek = p[i] + (u64)leen;
            if (h[i] >= aftrek) {
                h[i] -= aftrek;
                leen = 0;
            } else {
                h[i] += ((u64)1 << 26) - aftrek;
                leen = 1;
            }
        }
    }

    /* Zegel = (h + s) modulo 2^128, s is de tweede helft
     * van de sleutel */
    u32 f[4];
    f[0] = (u32)h[0] | ((u32)h[1] << 26);
    f[1] = (u32)(h[1] >> 6) | ((u32)h[2] << 20);
    f[2] = (u32)(h[2] >> 12) | ((u32)h[3] << 14);
    f[3] = (u32)(h[3] >> 18) | ((u32)h[4] << 8);
    u64 som = 0;
    for (int i = 0; i < 4; i++) {
        som += (u64)f[i] + laad32_le(sleutel + 16 + i * 4);
        bewaar32_le(zegel + i * 4, (u32)som);
        som >>= 32;
    }
}

/* Bekende testvector uit RFC 8439: deze sleutel en tekst
 * geven zegel a8061dc1...0c0127a9. */
static int poly1305_zelftest(void)
{
    static const u8 sleutel[32] = {
        0x85, 0xd6, 0xbe, 0x78, 0x57, 0x55, 0x6d, 0x33,
        0x7f, 0x44, 0x52, 0xfe, 0x42, 0xd5, 0x06, 0xa8,
        0x01, 0x03, 0x80, 0x8a, 0xfb, 0x0d, 0xb2, 0xfd,
        0x4a, 0xbf, 0xf6, 0xaf, 0x41, 0x49, 0xf5, 0x1b
    };
    static const u8 verwacht[16] = {
        0xa8, 0x06, 0x1d, 0xc1, 0x30, 0x51, 0x36, 0xc6,
        0xc2, 0x2b, 0x8b, 0xaf, 0x0c, 0x01, 0x27, 0xa9
    };
    const char *tekst = "Cryptographic Forum Research Group";
    u8 zegel[16];
    poly1305(sleutel, (const u8 *)tekst, 34, zegel);
    for (int i = 0; i < 16; i++)
        if (zegel[i] != verwacht[i])
            return 0;
    return 1;
}

/* Zegel over cijfertekst zoals in TLS (RFC 8439): de
 * Poly1305-sleutel is ChaCha20-blok 0, het zegel gaat
 * over de cijfertekst met opvulling en de lengtes erbij.
 * Er is hier geen extra openlijke data (AAD leeg). */
static void zegel_bereken_met_sleutel(const u8 sleutel[32],
                                      const u8 nonce[12],
                                      const u8 *cijfertekst,
                                      int lengte, u8 zegel[16])
{
    u8 blok[64];
    chacha20_blok(sleutel, nonce, 0, blok);
    u8 gegevens[128];
    int pos = 0;
    for (int i = 0; i < lengte; i++)
        gegevens[pos++] = cijfertekst[i];
    while (pos % 16 != 0)
        gegevens[pos++] = 0;
    for (int i = 0; i < 8; i++)
        gegevens[pos++] = 0;          /* lengte openlijke data */
    bewaar32_le(gegevens + pos, (u32)lengte);
    pos += 4;
    bewaar32_le(gegevens + pos, 0);
    pos += 4;
    poly1305(blok, gegevens, pos, zegel);
}

static void zegel_bereken(const u8 nonce[12],
                          const u8 *cijfertekst, int lengte,
                          u8 zegel[16])
{
    zegel_bereken_met_sleutel(sessiesleutel, nonce,
                              cijfertekst, lengte, zegel);
}

static u8 bewaak_cijfertekst[96];
static int bewaak_lengte = 0;
static u8 bewaak_nonce[12];
static u8 bewaak_zegel[16];
static int bewaak_gekoeid = 0;

/* Commando 'bewaak <tekst>': versleutel en zet er een
 * Poly1305-zegel op, zoals https dat doet. */
static void bewaak(const char *arg)
{
    if (!arg || !*arg) {
        print("Zo bewaak je een bericht: bewaak <tekst>\n");
        print("Bijvoorbeeld: bewaak hallo geert\n");
        return;
    }
    if (!sessiesleutel_klaar) {
        print("Eerst een sessiesleutel afspreken (les 6):\n");
        sleutel();
        print("\n");
    }
    toeval_bytes(bewaak_nonce, 12);
    bewaak_lengte = 0;
    while (arg[bewaak_lengte] && bewaak_lengte < 95)
        bewaak_lengte++;
    chacha20(sessiesleutel, bewaak_nonce, (const u8 *)arg,
             bewaak_cijfertekst, bewaak_lengte);
    zegel_bereken(bewaak_nonce, bewaak_cijfertekst,
                  bewaak_lengte, bewaak_zegel);
    bewaak_gekoeid = 0;

    print("Internet les 8: versleuteld + bewaakt\n");
    print("(ChaCha20-Poly1305, zoals in https).\n");
    print("Klaar tekst:       ");
    print(arg);
    print("\nVersleuteld (hex): ");
    for (int i = 0; i < bewaak_lengte; i++) {
        print_hex2(bewaak_cijfertekst[i]);
        if (i % 2 == 1 && i + 1 < bewaak_lengte)
            put_char(' ');
    }
    print("\nZegel (Poly1305):  ");
    for (int i = 0; i < 16; i++) {
        print_hex2(bewaak_zegel[i]);
        if (i % 2 == 1 && i + 1 < 16)
            put_char(' ');
    }
    print("\nControleer met: controleer\n");
    print("Of doe alsof een aanvaller knoeit: knoei\n");
    print(poly1305_zelftest()
          ? "Zelftest: Poly1305 klopt met de bekende\n"
            "testvector uit RFC 8439 (a8061dc1...27a9).\n"
          : "Zelftest: Poly1305 klopt NIET.\n");
    print("Tip: typ eerst 'handshake' (les 9), dan komt\n");
    print("de sleutel uit echte X25519. Certificaten\n");
    print("controleren kan nog niet (typ 'certificaat').\n");
}

/* Commando 'knoei': doe alsof een aanvaller onderweg een
 * bit van de cijfertekst omdraait. */
static void knoei(void)
{
    if (bewaak_lengte == 0) {
        print("Er is nog geen bewaakt bericht, ");
        print(gebruikersnaam);
        print(".\nTyp eerst: bewaak hallo geert\n");
        return;
    }
    bewaak_cijfertekst[0] ^= 1;
    bewaak_gekoeid = !bewaak_gekoeid;
    print("Een aanvaller draait stiekem een bit om in\n");
    print("de cijfertekst... Typ nu: controleer\n");
}

/* Commando 'controleer': klopt het zegel nog? Alleen dan
 * wordt het bericht ontsleuteld en getoond. */
static void controleer(void)
{
    if (bewaak_lengte == 0) {
        print("Er is nog geen bewaakt bericht, ");
        print(gebruikersnaam);
        print(".\nTyp eerst: bewaak hallo geert\n");
        return;
    }
    u8 zegel[16];
    zegel_bereken(bewaak_nonce, bewaak_cijfertekst,
                  bewaak_lengte, zegel);
    int verschil = 0;
    for (int i = 0; i < 16; i++)
        verschil |= zegel[i] ^ bewaak_zegel[i];
    if (verschil != 0) {
        print("Zegel klopt NIET! Er is onderweg geknoeid\n");
        print("met het bericht, dus ik weiger het te\n");
        print("ontsleutelen. Zo beschermt https je ook.\n");
        return;
    }
    u8 klaar[96];
    chacha20(sessiesleutel, bewaak_nonce, bewaak_cijfertekst,
             klaar, bewaak_lengte);
    print("Zegel klopt: niemand heeft geknoeid.\n");
    print("Bericht: ");
    for (int i = 0; i < bewaak_lengte; i++) {
        char c = (char)klaar[i];
        put_char(c >= ' ' && c < 127 ? c : '?');
    }
    put_char('\n');
}

/* Commando 'certificaat': uitleg wat een certificaat is.
 * Eerlijk: echt controleren kan Geert nog niet. */
static void certificaat_uitleg(void)
{
    print("Internet les 8: wat is een certificaat?\n");
    print("Versleutelen bewijst niet met wie je praat.\n");
    print("Een aanvaller kan zich voordoen als\n");
    print("coldmania.be en zelf sleutels met je\n");
    print("afspreken. Daarom toont een echte site een\n");
    print("certificaat: een digitaal paspoort met de\n");
    print("naam van de site en zijn openbare sleutel,\n");
    print("ondertekend door een vertrouwde uitgever\n");
    print("(zoals Let's Encrypt). De browser controleert\n");
    print("de handtekening, de naam en de vervaldatum.\n");
    print("Klopt iets niet, dan waarschuwt hij je.\n");
    print("Sinds les 15 controleert Alissa het\n");
    print("certificaat echt in 'veilig': keten, naam,\n");
    print("datum en CertificateVerify. Eerlijk: alleen\n");
    print("tot haar ingebouwde oefen-root. Hand-\n");
    print("tekeningen\n");
    print("tekenen en controleren kan hij sinds les 10\n");
    print("wel met Ed25519: typ 'handtekening'. Echte\n");
    print("certificaten gebruiken meestal ECDSA of RSA\n");
    print("en staan in X.509-formaat; dat lezen kan hij\n");
    print("sinds les 12 ('certificaat lees') en de\n");
    print("ECDSA-handtekening controleren sinds les 13\n");
    print("(typ 'ecdsa') en de keten tot een\n");
    print("vertrouwde root sinds les 14 (typ 'keten').\n");
    print("De TLS-handshake naspelen\n");
    print("kan hij sinds les 9 (typ 'handshake') en\n");
    print("echt over TCP sinds les 11 (typ\n");
    print("'veilig coldmania.be'); klopt het\n");
    print("certificaat niet, dan weigert Alissa.\n");
    print("Bewaking tegen knoeien kan\n");
    print("ook: typ 'bewaak hallo geert', 'knoei' en\n");
    print("'controleer'.\n");
}


/* --- Internet, les 12: certificaat lezen (X.509) ---
 * Een echt certificaat is ASN.1 in DER-vorm: dozen in
 * dozen. Elke doos begint met een soort (tag) en een
 * lengte, daarna volgt de inhoud. Alissa leest hier een
 * ingebouwd oefencertificaat voor coldmania.be, gemaakt
 * met een oefen-CA, en haalt er naam, extra namen,
 * uitgever, geldigheid, serienummer, algoritmes en de
 * openbare sleutel uit.
 * Eerlijk: dit is alleen lezen. De ECDSA-handtekening
 * controleren kan sinds les 13 (typ 'ecdsa'), maar de
 * vertrouwensketen tot een vertrouwde uitgever volgen
 * kan Geert nog niet; dus is bij een echte site nog
 * niet bewezen dat hij echt is wie hij zegt. */
static const u8 oefencertificaat_der[] = {
    0x30, 0x82, 0x01, 0xfc, 0x30, 0x82, 0x01, 0xa3, 0xa0, 0x03, 0x02, 0x01,
    0x02, 0x02, 0x14, 0x58, 0x65, 0xe5, 0x80, 0x3e, 0xfb, 0xf0, 0xf7, 0x07,
    0xbf, 0xd3, 0x7c, 0x71, 0xed, 0x04, 0xd2, 0x7d, 0x43, 0x2b, 0x43, 0x30,
    0x0a, 0x06, 0x08, 0x2a, 0x86, 0x48, 0xce, 0x3d, 0x04, 0x03, 0x02, 0x30,
    0x2e, 0x31, 0x12, 0x30, 0x10, 0x06, 0x03, 0x55, 0x04, 0x0a, 0x0c, 0x09,
    0x43, 0x6f, 0x6c, 0x64, 0x6d, 0x61, 0x6e, 0x69, 0x61, 0x31, 0x18, 0x30,
    0x16, 0x06, 0x03, 0x55, 0x04, 0x03, 0x0c, 0x0f, 0x41, 0x6c, 0x69, 0x73,
    0x73, 0x61, 0x20, 0x4f, 0x65, 0x66, 0x65, 0x6e, 0x2d, 0x43, 0x41, 0x30,
    0x1e, 0x17, 0x0d, 0x32, 0x36, 0x31, 0x32, 0x31, 0x34, 0x30, 0x39, 0x31,
    0x39, 0x31, 0x37, 0x5a, 0x17, 0x0d, 0x32, 0x37, 0x31, 0x32, 0x31, 0x34,
    0x30, 0x39, 0x31, 0x39, 0x31, 0x37, 0x5a, 0x30, 0x2b, 0x31, 0x12, 0x30,
    0x10, 0x06, 0x03, 0x55, 0x04, 0x0a, 0x0c, 0x09, 0x43, 0x6f, 0x6c, 0x64,
    0x6d, 0x61, 0x6e, 0x69, 0x61, 0x31, 0x15, 0x30, 0x13, 0x06, 0x03, 0x55,
    0x04, 0x03, 0x0c, 0x0c, 0x63, 0x6f, 0x6c, 0x64, 0x6d, 0x61, 0x6e, 0x69,
    0x61, 0x2e, 0x62, 0x65, 0x30, 0x59, 0x30, 0x13, 0x06, 0x07, 0x2a, 0x86,
    0x48, 0xce, 0x3d, 0x02, 0x01, 0x06, 0x08, 0x2a, 0x86, 0x48, 0xce, 0x3d,
    0x03, 0x01, 0x07, 0x03, 0x42, 0x00, 0x04, 0xea, 0xa0, 0x53, 0xf4, 0x31,
    0x31, 0x01, 0x47, 0x2b, 0x91, 0x66, 0x34, 0x96, 0x67, 0xb5, 0x47, 0xf2,
    0x96, 0x8d, 0x9d, 0xae, 0x86, 0x94, 0xe3, 0xe8, 0x09, 0x80, 0x06, 0xcc,
    0x29, 0x02, 0x85, 0xfc, 0x29, 0x45, 0xea, 0x58, 0x25, 0x70, 0x53, 0x9c,
    0xa1, 0x58, 0x8e, 0xde, 0x4b, 0x09, 0xb2, 0x8b, 0x1b, 0xb1, 0x5d, 0xf1,
    0xff, 0xab, 0x94, 0x94, 0x51, 0x17, 0xc5, 0xcc, 0xb6, 0xaf, 0x70, 0xa3,
    0x81, 0xa1, 0x30, 0x81, 0x9e, 0x30, 0x29, 0x06, 0x03, 0x55, 0x1d, 0x11,
    0x04, 0x22, 0x30, 0x20, 0x82, 0x0c, 0x63, 0x6f, 0x6c, 0x64, 0x6d, 0x61,
    0x6e, 0x69, 0x61, 0x2e, 0x62, 0x65, 0x82, 0x10, 0x77, 0x77, 0x77, 0x2e,
    0x63, 0x6f, 0x6c, 0x64, 0x6d, 0x61, 0x6e, 0x69, 0x61, 0x2e, 0x62, 0x65,
    0x30, 0x0c, 0x06, 0x03, 0x55, 0x1d, 0x13, 0x01, 0x01, 0xff, 0x04, 0x02,
    0x30, 0x00, 0x30, 0x0e, 0x06, 0x03, 0x55, 0x1d, 0x0f, 0x01, 0x01, 0xff,
    0x04, 0x04, 0x03, 0x02, 0x07, 0x80, 0x30, 0x13, 0x06, 0x03, 0x55, 0x1d,
    0x25, 0x04, 0x0c, 0x30, 0x0a, 0x06, 0x08, 0x2b, 0x06, 0x01, 0x05, 0x05,
    0x07, 0x03, 0x01, 0x30, 0x1d, 0x06, 0x03, 0x55, 0x1d, 0x0e, 0x04, 0x16,
    0x04, 0x14, 0x00, 0x7e, 0xb4, 0xb1, 0xe8, 0x46, 0xee, 0x1d, 0x96, 0x59,
    0xa8, 0xb9, 0xb3, 0x2a, 0x0b, 0x13, 0x61, 0x31, 0xdd, 0xe9, 0x30, 0x1f,
    0x06, 0x03, 0x55, 0x1d, 0x23, 0x04, 0x18, 0x30, 0x16, 0x80, 0x14, 0x97,
    0x82, 0x90, 0x09, 0x6a, 0x94, 0x29, 0x8a, 0x36, 0x35, 0xb1, 0xce, 0x7d,
    0x7d, 0xca, 0xc0, 0x12, 0x02, 0x6e, 0x55, 0x30, 0x0a, 0x06, 0x08, 0x2a,
    0x86, 0x48, 0xce, 0x3d, 0x04, 0x03, 0x02, 0x03, 0x47, 0x00, 0x30, 0x44,
    0x02, 0x20, 0x64, 0xa6, 0xb9, 0x77, 0x37, 0xd3, 0x17, 0x9e, 0x54, 0x57,
    0xd9, 0x0b, 0xb9, 0xe7, 0xf1, 0x26, 0xa2, 0x5f, 0x8e, 0x95, 0xae, 0x8e,
    0xb8, 0x9a, 0x93, 0xc5, 0x18, 0x79, 0xf1, 0x64, 0xeb, 0x59, 0x02, 0x20,
    0x08, 0xd0, 0x21, 0xb4, 0xbe, 0x8e, 0xfb, 0x15, 0xa0, 0x67, 0xc7, 0x52,
    0xb7, 0x13, 0x8e, 0xf6, 0x48, 0x55, 0x5f, 0x24, 0x28, 0xe6, 0x12, 0xf5,
    0xc1, 0x48, 0x56, 0x02, 0x2b, 0x7c, 0x2e, 0x8c,
};

typedef struct {
    int tag;
    const u8 *inhoud;
    int inhoud_lengte;
    int totaal_lengte;
} der_doos;

/* Lees een DER-doos. Weiger kapotte of afgeknotte data:
 * een certificaat van het netwerk is nooit te vertrouwen
 * tot elke lengte binnen de ontvangen bytes past. */
static int der_lees(const u8 *data, int lengte, der_doos *doos)
{
    if (!data || lengte < 2)
        return 0;
    int pos = 0;
    doos->tag = data[pos++];
    if ((doos->tag & 0x1f) == 0x1f)
        return 0;                 /* meerbyte-tags nog niet */
    if (pos >= lengte)
        return 0;
    int eerste_lengte = data[pos++];
    int inhoud_lengte;
    if (eerste_lengte < 0x80) {
        inhoud_lengte = eerste_lengte;
    } else {
        int aantal = eerste_lengte & 0x7f;
        if (aantal == 0 || aantal > 4 || pos + aantal > lengte)
            return 0;             /* onbepaald of te groot */
        inhoud_lengte = 0;
        for (int i = 0; i < aantal; i++) {
            if (inhoud_lengte > 0x1fffff)
                return 0;
            inhoud_lengte = (inhoud_lengte << 8) | data[pos++];
        }
    }
    if (inhoud_lengte < 0 || pos + inhoud_lengte > lengte)
        return 0;
    doos->inhoud = data + pos;
    doos->inhoud_lengte = inhoud_lengte;
    doos->totaal_lengte = pos + inhoud_lengte;
    return 1;
}

static int der_volgende(const u8 **cursor, const u8 *einde,
                        der_doos *doos)
{
    if (*cursor >= einde)
        return 0;
    if (!der_lees(*cursor, (int)(einde - *cursor), doos))
        return 0;
    *cursor += doos->totaal_lengte;
    return 1;
}

static int der_is(const der_doos *doos, const u8 *oid, int lengte)
{
    if (doos->tag != 0x06 || doos->inhoud_lengte != lengte)
        return 0;
    for (int i = 0; i < lengte; i++)
        if (doos->inhoud[i] != oid[i])
            return 0;
    return 1;
}

static void der_print_tekst(const der_doos *doos)
{
    if (doos->tag == 0x1e) {      /* BMPString: 2 bytes per teken */
        for (int i = 0; i + 1 < doos->inhoud_lengte; i += 2) {
            u8 c = doos->inhoud[i + 1];
            put_char(doos->inhoud[i] == 0 && c >= ' ' && c < 127
                     ? (char)c : '?');
        }
        return;
    }
    for (int i = 0; i < doos->inhoud_lengte; i++) {
        u8 c = doos->inhoud[i];
        put_char(c >= ' ' && c < 127 ? (char)c : '?');
    }
}

/* Een X.501-naam: reeks van verzamelingen met soort=waarde,
 * bijvoorbeeld O=Coldmania, CN=coldmania.be. */
static int der_print_naam(const der_doos *naam)
{
    static const u8 oid_cn[] = {0x55, 0x04, 0x03};
    static const u8 oid_o[]  = {0x55, 0x04, 0x0a};
    static const u8 oid_ou[] = {0x55, 0x04, 0x0b};
    static const u8 oid_c[]  = {0x55, 0x04, 0x06};
    static const u8 oid_l[]  = {0x55, 0x04, 0x07};
    static const u8 oid_st[] = {0x55, 0x04, 0x08};
    if (naam->tag != 0x30)
        return 0;
    const u8 *cursor = naam->inhoud;
    const u8 *einde = cursor + naam->inhoud_lengte;
    int eerste = 1;
    while (cursor < einde) {
        der_doos verzameling;
        if (!der_volgende(&cursor, einde, &verzameling) ||
            verzameling.tag != 0x31)
            return 0;
        const u8 *binnen = verzameling.inhoud;
        const u8 *binnen_einde = binnen + verzameling.inhoud_lengte;
        while (binnen < binnen_einde) {
            der_doos paar, soort, waarde;
            if (!der_volgende(&binnen, binnen_einde, &paar) ||
                paar.tag != 0x30)
                return 0;
            const u8 *p = paar.inhoud;
            const u8 *p_einde = p + paar.inhoud_lengte;
            if (!der_volgende(&p, p_einde, &soort) ||
                !der_volgende(&p, p_einde, &waarde) || p != p_einde)
                return 0;
            if (!eerste)
                print(", ");
            eerste = 0;
            if (der_is(&soort, oid_cn, 3)) print("CN=");
            else if (der_is(&soort, oid_o, 3)) print("O=");
            else if (der_is(&soort, oid_ou, 3)) print("OU=");
            else if (der_is(&soort, oid_c, 3)) print("C=");
            else if (der_is(&soort, oid_l, 3)) print("L=");
            else if (der_is(&soort, oid_st, 3)) print("ST=");
            else print("?=");
            der_print_tekst(&waarde);
        }
    }
    return !eerste;
}

static int der_cijfer(const der_doos *tijd, int pos)
{
    if (pos < 0 || pos >= tijd->inhoud_lengte ||
        tijd->inhoud[pos] < '0' || tijd->inhoud[pos] > '9')
        return -1;
    return tijd->inhoud[pos] - '0';
}

static int der_getal2(const der_doos *tijd, int pos)
{
    int a = der_cijfer(tijd, pos), b = der_cijfer(tijd, pos + 1);
    return (a < 0 || b < 0) ? -1 : a * 10 + b;
}

/* UTCTime (JJMMDD...) of GeneralizedTime (JJJJMMDD...). */
static int der_print_tijd(const der_doos *tijd)
{
    int jaar, pos;
    if (tijd->tag == 0x17) {              /* UTCTime */
        int kort = der_getal2(tijd, 0);
        if (kort < 0)
            return 0;
        jaar = kort < 50 ? 2000 + kort : 1900 + kort;
        pos = 2;
    } else if (tijd->tag == 0x18) {       /* GeneralizedTime */
        int eeuw = der_getal2(tijd, 0), rest = der_getal2(tijd, 2);
        if (eeuw < 0 || rest < 0)
            return 0;
        jaar = eeuw * 100 + rest;
        pos = 4;
    } else {
        return 0;
    }
    int maand = der_getal2(tijd, pos);
    int dag = der_getal2(tijd, pos + 2);
    int uur = der_getal2(tijd, pos + 4);
    int minuut = der_getal2(tijd, pos + 6);
    if (maand < 1 || maand > 12 || dag < 1 || dag > 31 ||
        uur < 0 || uur > 23 || minuut < 0 || minuut > 59)
        return 0;
    print_number2(dag); put_char('-');
    print_number2(maand); put_char('-');
    print_number(jaar); put_char(' ');
    print_number2(uur); put_char(':');
    print_number2(minuut);
    print(" UTC");
    return 1;
}

static const char *der_algoritme_naam(const der_doos *oid)
{
    static const u8 ecdsa_sha256[] =
        {0x2a,0x86,0x48,0xce,0x3d,0x04,0x03,0x02};
    static const u8 ecdsa_sha384[] =
        {0x2a,0x86,0x48,0xce,0x3d,0x04,0x03,0x03};
    static const u8 ec_sleutel[] =
        {0x2a,0x86,0x48,0xce,0x3d,0x02,0x01};
    static const u8 rsa[] =
        {0x2a,0x86,0x48,0x86,0xf7,0x0d,0x01,0x01,0x01};
    static const u8 rsa_sha256[] =
        {0x2a,0x86,0x48,0x86,0xf7,0x0d,0x01,0x01,0x0b};
    static const u8 ed25519[] = {0x2b,0x65,0x70};
    if (der_is(oid, ecdsa_sha256, 8)) return "ECDSA met SHA-256";
    if (der_is(oid, ecdsa_sha384, 8)) return "ECDSA met SHA-384";
    if (der_is(oid, ec_sleutel, 7)) return "EC";
    if (der_is(oid, rsa, 9)) return "RSA";
    if (der_is(oid, rsa_sha256, 9)) return "RSA met SHA-256";
    if (der_is(oid, ed25519, 3)) return "Ed25519";
    return "onbekend algoritme";
}

static int der_algoritme(const der_doos *alg, der_doos *oid,
                         der_doos *parameter, int *heeft_parameter)
{
    if (alg->tag != 0x30)
        return 0;
    const u8 *cursor = alg->inhoud;
    const u8 *einde = cursor + alg->inhoud_lengte;
    if (!der_volgende(&cursor, einde, oid) || oid->tag != 0x06)
        return 0;
    *heeft_parameter = cursor < einde;
    if (*heeft_parameter &&
        !der_volgende(&cursor, einde, parameter))
        return 0;
    return cursor == einde;
}

/* Extra DNS-namen uit de subjectAltName-extensie. */
static int der_print_extra_namen(const der_doos *tbs)
{
    static const u8 oid_san[] = {0x55, 0x1d, 0x11};
    const u8 *cursor = tbs->inhoud;
    const u8 *einde = cursor + tbs->inhoud_lengte;
    der_doos veld;
    /* Sla de velden tot en met de openbare sleutel over. */
    for (int i = 0; i < 7; i++) {
        if (!der_volgende(&cursor, einde, &veld))
            return 0;
        if (i == 0 && veld.tag != 0xa0)
            i = 1;        /* geen versieveld: dit was het serienummer */
    }
    while (cursor < einde) {
        if (!der_volgende(&cursor, einde, &veld))
            return 0;
        if (veld.tag != 0xa3)     /* alleen [3] extensies */
            continue;
        const u8 *p = veld.inhoud;
        const u8 *p_einde = p + veld.inhoud_lengte;
        der_doos extensies;
        if (!der_volgende(&p, p_einde, &extensies) ||
            extensies.tag != 0x30 || p != p_einde)
            return 0;
        const u8 *e = extensies.inhoud;
        const u8 *e_einde = e + extensies.inhoud_lengte;
        while (e < e_einde) {
            der_doos extensie, oid, waarde;
            if (!der_volgende(&e, e_einde, &extensie) ||
                extensie.tag != 0x30)
                return 0;
            const u8 *q = extensie.inhoud;
            const u8 *q_einde = q + extensie.inhoud_lengte;
            if (!der_volgende(&q, q_einde, &oid))
                return 0;
            if (!der_is(&oid, oid_san, 3))
                continue;
            /* Optioneel 'kritiek' BOOLEAN, dan OCTET STRING. */
            if (!der_volgende(&q, q_einde, &waarde))
                return 0;
            if (waarde.tag == 0x01 &&
                !der_volgende(&q, q_einde, &waarde))
                return 0;
            if (waarde.tag != 0x04)
                return 0;
            const u8 *r = waarde.inhoud;
            const u8 *r_einde = r + waarde.inhoud_lengte;
            der_doos namen;
            if (!der_volgende(&r, r_einde, &namen) ||
                namen.tag != 0x30 || r != r_einde)
                return 0;
            const u8 *n = namen.inhoud;
            const u8 *n_einde = n + namen.inhoud_lengte;
            int eerste = 1;
            while (n < n_einde) {
                der_doos naam;
                if (!der_volgende(&n, n_einde, &naam))
                    return 0;
                if (naam.tag != 0x82)     /* dNSName */
                    continue;
                if (!eerste)
                    print(", ");
                eerste = 0;
                der_print_tekst(&naam);
            }
            return !eerste;
        }
    }
    return 0;
}

/* Commando 'certificaat lees': X.509 echt uitlezen. */
static void certificaat_lees(void)
{
    int lengte = (int)sizeof(oefencertificaat_der);
    der_doos certificaat, tbs, handtekening_alg, handtekening;
    der_doos veld, serie, tbs_alg, uitgever, geldigheid;
    der_doos van, tot, onderwerp, sleutel_info;
    der_doos alg_oid, alg_parameter;
    int heeft_parameter;

    print("Internet les 12: certificaat lezen (X.509).\n");
    print("Alissa: plezant, we openen het paspoort\n");
    print("doos per doos (ASN.1/DER: soort + lengte +\n");
    print("inhoud). Oefencertificaat: ");
    print_number(lengte);
    print(" bytes.\n");

    /* Zelftest: afgeknotte data moet netjes geweigerd worden. */
    der_doos test;
    if (der_lees(oefencertificaat_der, lengte - 1, &test)) {
        print("Zelftest mislukt: kapot certificaat aanvaard.\n");
        return;
    }
    print("Zelftest: afgekapt certificaat geweigerd.\n");

    const u8 *cursor = oefencertificaat_der;
    const u8 *einde = cursor + lengte;
    if (!der_volgende(&cursor, einde, &certificaat) ||
        certificaat.tag != 0x30 || cursor != einde)
        goto kapot;
    cursor = certificaat.inhoud;
    einde = cursor + certificaat.inhoud_lengte;
    if (!der_volgende(&cursor, einde, &tbs) || tbs.tag != 0x30 ||
        !der_volgende(&cursor, einde, &handtekening_alg) ||
        !der_volgende(&cursor, einde, &handtekening) ||
        handtekening.tag != 0x03 || handtekening.inhoud_lengte < 1 ||
        cursor != einde)
        goto kapot;

    cursor = tbs.inhoud;
    einde = cursor + tbs.inhoud_lengte;
    if (!der_volgende(&cursor, einde, &veld))
        goto kapot;
    if (veld.tag == 0xa0) {               /* versie [0], meestal v3 */
        if (!der_volgende(&cursor, einde, &serie))
            goto kapot;
    } else {
        serie = veld;
    }
    if (serie.tag != 0x02 ||
        !der_volgende(&cursor, einde, &tbs_alg) ||
        !der_volgende(&cursor, einde, &uitgever) ||
        !der_volgende(&cursor, einde, &geldigheid) ||
        geldigheid.tag != 0x30 ||
        !der_volgende(&cursor, einde, &onderwerp) ||
        !der_volgende(&cursor, einde, &sleutel_info) ||
        sleutel_info.tag != 0x30)
        goto kapot;

    print("Naam:      ");
    if (!der_print_naam(&onderwerp))
        goto kapot;
    print("\nExtra:     ");
    if (!der_print_extra_namen(&tbs))
        print("(geen extra DNS-namen)");
    print("\nUitgever:  ");
    if (!der_print_naam(&uitgever))
        goto kapot;

    cursor = geldigheid.inhoud;
    einde = cursor + geldigheid.inhoud_lengte;
    if (!der_volgende(&cursor, einde, &van) ||
        !der_volgende(&cursor, einde, &tot) || cursor != einde)
        goto kapot;
    print("\nGeldig:    ");
    if (!der_print_tijd(&van))
        goto kapot;
    print(" tot\n           ");
    if (!der_print_tijd(&tot))
        goto kapot;

    print("\nSerie:     ");
    for (int i = 0; i < serie.inhoud_lengte; i++)
        print_hex2(serie.inhoud[i]);

    if (!der_algoritme(&handtekening_alg, &alg_oid,
                       &alg_parameter, &heeft_parameter))
        goto kapot;
    print("\nTekening:  ");
    print(der_algoritme_naam(&alg_oid));
    print(", ");
    print_number(handtekening.inhoud_lengte - 1);
    print(" bytes\n");

    cursor = sleutel_info.inhoud;
    einde = cursor + sleutel_info.inhoud_lengte;
    der_doos sleutel_alg, openbare_sleutel;
    if (!der_volgende(&cursor, einde, &sleutel_alg) ||
        !der_volgende(&cursor, einde, &openbare_sleutel) ||
        openbare_sleutel.tag != 0x03 ||
        openbare_sleutel.inhoud_lengte < 1 || cursor != einde)
        goto kapot;
    if (!der_algoritme(&sleutel_alg, &alg_oid,
                       &alg_parameter, &heeft_parameter))
        goto kapot;
    static const u8 oid_p256[] =
        {0x2a,0x86,0x48,0xce,0x3d,0x03,0x01,0x07};
    print("Sleutel:   ");
    print(der_algoritme_naam(&alg_oid));
    if (heeft_parameter && der_is(&alg_parameter, oid_p256, 8))
        print(" P-256");
    print(", ");
    print_number(openbare_sleutel.inhoud_lengte - 1);
    print(" bytes, begint ");
    for (int i = 1; i < openbare_sleutel.inhoud_lengte && i <= 8; i++)
        print_hex2(openbare_sleutel.inhoud[i]);

    u8 vingerafdruk[32];
    sha256(oefencertificaat_der, lengte, vingerafdruk);
    print("\nVingerafdruk (SHA-256): ");
    for (int i = 0; i < 16; i++)
        print_hex2(vingerafdruk[i]);
    print("...\n");
    print("Gelezen! Maar eerlijk: alleen lezen bewijst\n");
    print("niks. De ECDSA-handtekening controleren kan\n");
    print("sinds les 13: typ 'ecdsa'. De keten tot een\n");
    print("vertrouwde root kan sinds les 14: 'keten'.\n");
    return;

kapot:
    print("\nDit certificaat is kapot of te ingewikkeld;\n");
    print("ik stop eerlijk in plaats van te gokken.\n");
}


/* --- Internet, les 13: ECDSA P-256 controleren ---
 * Echte certificaten zijn meestal getekend met ECDSA op
 * de kromme P-256 (secp256r1): y^2 = x^3 - 3x + b modulo
 * een priemgetal p van 256 bits. Controleren gaat zo:
 * w = s^-1 modulo de orde n, u1 = hash*w, u2 = r*w, en
 * dan moet de x van u1*G + u2*Q gelijk zijn aan r.
 * Q is de openbare sleutel van de uitgever, G het vaste
 * startpunt van de kromme.
 * Rekenen doen we met Montgomery-vermenigvuldiging:
 * getallen staan als a*R modulo m in het geheugen, zodat
 * delen door R=2^256 alleen schuiven is. Dat werkt voor
 * het veld modulo p en voor de orde modulo n.
 * Eerlijk: hiermee kan Alissa de handtekening op het
 * oefencertificaat echt controleren met de ingebouwde
 * openbare sleutel van de oefen-CA. De vertrouwensketen
 * van een echte site volgen (tussen-CA's tot een
 * vertrouwde root, naam en datum controleren, TLS
 * CertificateVerify) kan nog niet; 'veilig' stopt dus
 * nog eerlijk zodra een echte site een certificaat
 * meestuurt. */

typedef struct { u32 v[8]; } bn256;
typedef struct {
    bn256 m;        /* modulus */
    u32 minv;       /* -m^-1 modulo 2^32 */
    bn256 r2;       /* R^2 modulo m, met R = 2^256 */
} bn_modulus;

/* p = FFFFFFFF00000001000000000000000000000000
 *     FFFFFFFFFFFFFFFFFFFFFFFF (stukjes klein-naar-groot) */
static const bn_modulus p256_veld = {
    {{0xffffffffu, 0xffffffffu, 0xffffffffu, 0x00000000u,
      0x00000000u, 0x00000000u, 0x00000001u, 0xffffffffu}},
    0x00000001u,
    {{0x00000003u, 0x00000000u, 0xffffffffu, 0xfffffffbu,
      0xfffffffeu, 0xffffffffu, 0xfffffffdu, 0x00000004u}}
};
/* n = FFFFFFFF00000000FFFFFFFFFFFFFFFF
 *     BCE6FAADA7179E84F3B9CAC2FC632551 */
static const bn_modulus p256_orde = {
    {{0xfc632551u, 0xf3b9cac2u, 0xa7179e84u, 0xbce6faadu,
      0xffffffffu, 0xffffffffu, 0x00000000u, 0xffffffffu}},
    0xee00bc4fu,
    {{0xbe79eea2u, 0x83244c95u, 0x49bd6fa6u, 0x4699799cu,
      0x2b6bec59u, 0x2845b239u, 0xf3d95620u, 0x66e12d94u}}
};

static int bn_cmp(const bn256 *a, const bn256 *b)
{
    for (int i = 7; i >= 0; i--) {
        if (a->v[i] != b->v[i])
            return a->v[i] > b->v[i] ? 1 : -1;
    }
    return 0;
}

static int bn_is_nul(const bn256 *a)
{
    u32 verschil = 0;
    for (int i = 0; i < 8; i++)
        verschil |= a->v[i];
    return verschil == 0;
}

/* uit = a - b; alleen als a >= b */
static void bn_sub_raw(bn256 *uit, const bn256 *a, const bn256 *b)
{
    long long leen = 0;
    bn256 resultaat;
    for (int i = 0; i < 8; i++) {
        long long verschil =
            (long long)a->v[i] - (long long)b->v[i] - leen;
        if (verschil < 0) {
            verschil += 4294967296LL;
            leen = 1;
        } else {
            leen = 0;
        }
        resultaat.v[i] = (u32)verschil;
    }
    *uit = resultaat;
}

static void bn_addmod(bn256 *uit, const bn256 *a, const bn256 *b,
                      const bn_modulus *mod)
{
    u32 t[9];
    u64 overdracht = 0;
    for (int i = 0; i < 8; i++) {
        u64 som = (u64)a->v[i] + (u64)b->v[i] + overdracht;
        t[i] = (u32)som;
        overdracht = som >> 32;
    }
    t[8] = (u32)overdracht;
    bn256 laag;
    for (int i = 0; i < 8; i++)
        laag.v[i] = t[i];
    if (t[8] || bn_cmp(&laag, &mod->m) >= 0) {
        long long leen = 0;
        for (int i = 0; i < 9; i++) {
            long long verschil = (long long)t[i] -
                (i < 8 ? (long long)mod->m.v[i] : 0) - leen;
            if (verschil < 0) {
                verschil += 4294967296LL;
                leen = 1;
            } else {
                leen = 0;
            }
            t[i] = (u32)verschil;
        }
    }
    for (int i = 0; i < 8; i++)
        uit->v[i] = t[i];
}

static void bn_submod(bn256 *uit, const bn256 *a, const bn256 *b,
                      const bn_modulus *mod)
{
    if (bn_cmp(a, b) >= 0) {
        bn_sub_raw(uit, a, b);
    } else {
        bn256 verschil;
        bn_sub_raw(&verschil, b, a);      /* b - a, tussen 1 en m-1 */
        bn_sub_raw(uit, &mod->m, &verschil);
    }
}

/* Montgomery: uit = a*b/R modulo m. Staan a en b als
 * a*R en b*R in het geheugen, dan is de uitkomst weer
 * netjes (a*b)*R: dezelfde vorm dus. */
static void bn_mont_mul(bn256 *uit, const bn256 *a, const bn256 *b,
                        const bn_modulus *mod)
{
    u32 t[17];
    for (int i = 0; i < 17; i++)
        t[i] = 0;
    for (int i = 0; i < 8; i++) {
        u64 overdracht = 0;
        for (int j = 0; j < 8; j++) {
            u64 som = (u64)t[i + j] +
                      (u64)a->v[i] * (u64)b->v[j] + overdracht;
            t[i + j] = (u32)som;
            overdracht = som >> 32;
        }
        int k = i + 8;
        while (overdracht) {
            u64 som = (u64)t[k] + overdracht;
            t[k] = (u32)som;
            overdracht = som >> 32;
            k++;
        }
    }
    /* Reductie: maak de onderste 8 stukjes nul door er
     * telkens een veelvoud van de modulus bij te tellen. */
    for (int i = 0; i < 8; i++) {
        u32 coef = t[i] * mod->minv;
        u64 overdracht = 0;
        for (int j = 0; j < 8; j++) {
            u64 som = (u64)t[i + j] +
                      (u64)coef * (u64)mod->m.v[j] + overdracht;
            t[i + j] = (u32)som;
            overdracht = som >> 32;
        }
        int k = i + 8;
        while (overdracht) {
            u64 som = (u64)t[k] + overdracht;
            t[k] = (u32)som;
            overdracht = som >> 32;
            k++;
        }
    }
    /* Uitkomst staat in t[8..16] en is kleiner dan 2m;
     * omdat m dicht bij 2^256 ligt kan t[16] 1 zijn. */
    bn256 laag;
    for (int i = 0; i < 8; i++)
        laag.v[i] = t[8 + i];
    if (t[16] || bn_cmp(&laag, &mod->m) >= 0) {
        long long leen = 0;
        for (int i = 0; i < 9; i++) {
            long long verschil = (long long)t[8 + i] -
                (i < 8 ? (long long)mod->m.v[i] : 0) - leen;
            if (verschil < 0) {
                verschil += 4294967296LL;
                leen = 1;
            } else {
                leen = 0;
            }
            t[8 + i] = (u32)verschil;
        }
    }
    for (int i = 0; i < 8; i++)
        uit->v[i] = t[8 + i];
}

static void bn_naar_mont(bn256 *uit, const bn256 *a,
                         const bn_modulus *mod)
{
    bn_mont_mul(uit, a, &mod->r2, mod);
}

static void bn_van_mont(bn256 *uit, const bn256 *a,
                        const bn_modulus *mod)
{
    bn256 een = {{1, 0, 0, 0, 0, 0, 0, 0}};
    bn_mont_mul(uit, a, &een, mod);
}

/* Omgekeerde in Montgomery-vorm: a^(m-2) modulo m.
 * Werkt omdat p en n allebei priem zijn. */
static void bn_inverse_mont(bn256 *uit, const bn256 *a,
                            const bn_modulus *mod)
{
    bn256 invoer = *a;
    bn256 exponent = mod->m;
    exponent.v[0] -= 2;               /* m is oneven, geen leen */
    bn256 een = {{1, 0, 0, 0, 0, 0, 0, 0}};
    bn256 resultaat;
    bn_naar_mont(&resultaat, &een, mod);
    for (int bit = 255; bit >= 0; bit--) {
        bn_mont_mul(&resultaat, &resultaat, &resultaat, mod);
        if ((exponent.v[bit / 32] >> (bit % 32)) & 1u)
            bn_mont_mul(&resultaat, &resultaat, &invoer, mod);
    }
    *uit = resultaat;
}

static void bn_van_bytes(bn256 *uit, const u8 bytes[32])
{
    for (int i = 0; i < 8; i++) {
        const u8 *b = bytes + (7 - i) * 4;
        uit->v[i] = ((u32)b[0] << 24) | ((u32)b[1] << 16) |
                    ((u32)b[2] << 8) | (u32)b[3];
    }
}

/* Klein veelvoud in Montgomery-vorm: gewoon optellen. */
static void bn_keer2(bn256 *uit, const bn256 *a)
{
    bn_addmod(uit, a, a, &p256_veld);
}
static void bn_keer3(bn256 *uit, const bn256 *a)
{
    bn256 dubbel;
    bn_keer2(&dubbel, a);
    bn_addmod(uit, &dubbel, a, &p256_veld);
}
static void bn_keer4(bn256 *uit, const bn256 *a)
{
    bn256 dubbel;
    bn_keer2(&dubbel, a);
    bn_keer2(uit, &dubbel);
}
static void bn_keer8(bn256 *uit, const bn256 *a)
{
    bn256 vier;
    bn_keer4(&vier, a);
    bn_keer2(uit, &vier);
}

/* Punt op P-256 in Jacobiaanse coordinaten (x, y, z),
 * alle drie in Montgomery-vorm modulo p. Zo hoeft er
 * maar een keer gedeeld te worden, helemaal op het einde. */
typedef struct {
    bn256 x, y, z;
    int oneindig;
} p256_punt;

static void p256_dubbel(p256_punt *uit, const p256_punt *punt)
{
    if (punt->oneindig || bn_is_nul(&punt->y)) {
        uit->oneindig = 1;
        return;
    }
    bn256 x = punt->x, y = punt->y, z = punt->z;
    bn256 delta, gamma, beta, alpha, tmp, tmp2;
    bn_mont_mul(&delta, &z, &z, &p256_veld);
    bn_mont_mul(&gamma, &y, &y, &p256_veld);
    bn_mont_mul(&beta, &x, &gamma, &p256_veld);
    bn_submod(&tmp, &x, &delta, &p256_veld);
    bn_addmod(&tmp2, &x, &delta, &p256_veld);
    bn_mont_mul(&alpha, &tmp, &tmp2, &p256_veld);
    bn_keer3(&alpha, &alpha);         /* a = -3 op P-256 */
    bn_keer8(&tmp, &beta);
    bn_mont_mul(&tmp2, &alpha, &alpha, &p256_veld);
    bn_submod(&uit->x, &tmp2, &tmp, &p256_veld);
    bn_addmod(&tmp, &y, &z, &p256_veld);
    bn_mont_mul(&tmp, &tmp, &tmp, &p256_veld);
    bn_submod(&tmp, &tmp, &gamma, &p256_veld);
    bn_submod(&uit->z, &tmp, &delta, &p256_veld);
    bn_keer4(&tmp, &beta);
    bn_submod(&tmp, &tmp, &uit->x, &p256_veld);
    bn_mont_mul(&tmp, &alpha, &tmp, &p256_veld);
    bn_mont_mul(&tmp2, &gamma, &gamma, &p256_veld);
    bn_keer8(&tmp2, &tmp2);
    bn_submod(&uit->y, &tmp, &tmp2, &p256_veld);
    uit->oneindig = 0;
}

static void p256_optellen(p256_punt *uit, const p256_punt *a,
                          const p256_punt *b)
{
    if (a->oneindig) {
        *uit = *b;
        return;
    }
    if (b->oneindig) {
        *uit = *a;
        return;
    }
    bn256 x1 = a->x, y1 = a->y, z1 = a->z;
    bn256 x2 = b->x, y2 = b->y, z2 = b->z;
    bn256 z1z1, z2z2, u1, u2, s1, s2, h, s_verschil;
    bn_mont_mul(&z1z1, &z1, &z1, &p256_veld);
    bn_mont_mul(&z2z2, &z2, &z2, &p256_veld);
    bn_mont_mul(&u1, &x1, &z2z2, &p256_veld);
    bn_mont_mul(&u2, &x2, &z1z1, &p256_veld);
    bn_mont_mul(&s1, &y1, &z2, &p256_veld);
    bn_mont_mul(&s1, &s1, &z2z2, &p256_veld);
    bn_mont_mul(&s2, &y2, &z1, &p256_veld);
    bn_mont_mul(&s2, &s2, &z1z1, &p256_veld);
    bn_submod(&h, &u2, &u1, &p256_veld);
    bn_submod(&s_verschil, &s2, &s1, &p256_veld);
    if (bn_is_nul(&h)) {
        if (!bn_is_nul(&s_verschil)) {
            uit->oneindig = 1;        /* P + (-P) */
            return;
        }
        p256_dubbel(uit, a);          /* P + P */
        return;
    }
    bn256 i, j, r, v, tmp, tmp2;
    bn_keer2(&tmp, &h);
    bn_mont_mul(&i, &tmp, &tmp, &p256_veld);
    bn_mont_mul(&j, &h, &i, &p256_veld);
    bn_keer2(&r, &s_verschil);
    bn_mont_mul(&v, &u1, &i, &p256_veld);
    bn_mont_mul(&tmp, &r, &r, &p256_veld);
    bn_submod(&tmp, &tmp, &j, &p256_veld);
    bn_keer2(&tmp2, &v);
    bn_submod(&uit->x, &tmp, &tmp2, &p256_veld);
    bn_submod(&tmp, &v, &uit->x, &p256_veld);
    bn_mont_mul(&tmp, &r, &tmp, &p256_veld);
    bn_mont_mul(&tmp2, &s1, &j, &p256_veld);
    bn_keer2(&tmp2, &tmp2);
    bn_submod(&uit->y, &tmp, &tmp2, &p256_veld);
    bn_addmod(&tmp, &z1, &z2, &p256_veld);
    bn_mont_mul(&tmp, &tmp, &tmp, &p256_veld);
    bn_submod(&tmp, &tmp, &z1z1, &p256_veld);
    bn_submod(&tmp, &tmp, &z2z2, &p256_veld);
    bn_mont_mul(&uit->z, &tmp, &h, &p256_veld);
    uit->oneindig = 0;
}

/* scalair (gewoon getal, geen Montgomery) keer een punt */
static void p256_scalair_mul(p256_punt *uit, const bn256 *scalair,
                             const p256_punt *punt)
{
    p256_punt resultaat;
    resultaat.oneindig = 1;
    for (int bit = 255; bit >= 0; bit--) {
        p256_dubbel(&resultaat, &resultaat);
        if ((scalair->v[bit / 32] >> (bit % 32)) & 1u)
            p256_optellen(&resultaat, &resultaat, punt);
    }
    *uit = resultaat;
}

/* Openbare sleutel (04 || x || y) lezen en controleren
 * dat het punt echt op de kromme ligt. */
static int p256_punt_van_bytes(p256_punt *uit, const u8 sleutel[65])
{
    if (sleutel[0] != 0x04)
        return 0;
    bn256 x, y;
    bn_van_bytes(&x, sleutel + 1);
    bn_van_bytes(&y, sleutel + 33);
    if (bn_cmp(&x, &p256_veld.m) >= 0 ||
        bn_cmp(&y, &p256_veld.m) >= 0)
        return 0;
    bn_naar_mont(&uit->x, &x, &p256_veld);
    bn_naar_mont(&uit->y, &y, &p256_veld);
    bn256 een = {{1, 0, 0, 0, 0, 0, 0, 0}};
    bn_naar_mont(&uit->z, &een, &p256_veld);
    uit->oneindig = 0;
    /* y^2 = x^3 - 3x + b ? */
    static const bn256 b_plain = {
        {0x27d2604bu, 0x3bce3c3eu, 0xcc53b0f6u, 0x651d06b0u,
         0x769886bcu, 0xb3ebbd55u, 0xaa3a93e7u, 0x5ac635d8u}
    };
    bn256 links, rechts, tmp;
    bn_mont_mul(&links, &uit->y, &uit->y, &p256_veld);
    bn_mont_mul(&rechts, &uit->x, &uit->x, &p256_veld);
    bn_mont_mul(&rechts, &rechts, &uit->x, &p256_veld);
    bn_keer3(&tmp, &uit->x);
    bn_submod(&rechts, &rechts, &tmp, &p256_veld);
    bn_naar_mont(&tmp, &b_plain, &p256_veld);
    bn_addmod(&rechts, &rechts, &tmp, &p256_veld);
    return bn_cmp(&links, &rechts) == 0;
}

static void p256_generator(p256_punt *uit)
{
    static const u8 g_bytes[65] = {
        0x04,
        0x6b,0x17,0xd1,0xf2,0xe1,0x2c,0x42,0x47,
        0xf8,0xbc,0xe6,0xe5,0x63,0xa4,0x40,0xf2,
        0x77,0x03,0x7d,0x81,0x2d,0xeb,0x33,0xa0,
        0xf4,0xa1,0x39,0x45,0xd8,0x98,0xc2,0x96,
        0x4f,0xe3,0x42,0xe2,0xfe,0x1a,0x7f,0x9b,
        0x8e,0xe7,0xeb,0x4a,0x7c,0x0f,0x9e,0x16,
        0x2b,0xce,0x33,0x57,0x6b,0x31,0x5e,0xce,
        0xcb,0xb6,0x40,0x68,0x37,0xbf,0x51,0xf5
    };
    p256_punt_van_bytes(uit, g_bytes);
}

/* ECDSA controleren: klopt handtekening (r, s) over de
 * SHA-256-hash, met deze openbare sleutel? */
static int ecdsa_p256_controleer(const u8 sleutel[65],
                                 const u8 hash[32],
                                 const u8 r_bytes[32],
                                 const u8 s_bytes[32])
{
    p256_punt q, g, deel1, deel2, som;
    if (!p256_punt_van_bytes(&q, sleutel))
        return 0;
    bn256 r, s, e;
    bn_van_bytes(&r, r_bytes);
    bn_van_bytes(&s, s_bytes);
    bn_van_bytes(&e, hash);
    if (bn_is_nul(&r) || bn_is_nul(&s) ||
        bn_cmp(&r, &p256_orde.m) >= 0 ||
        bn_cmp(&s, &p256_orde.m) >= 0)
        return 0;
    if (bn_cmp(&e, &p256_orde.m) >= 0)
        bn_sub_raw(&e, &e, &p256_orde.m);
    bn256 e_mont, r_mont, s_mont, w, u1_mont, u2_mont, u1, u2;
    bn_naar_mont(&e_mont, &e, &p256_orde);
    bn_naar_mont(&r_mont, &r, &p256_orde);
    bn_naar_mont(&s_mont, &s, &p256_orde);
    bn_inverse_mont(&w, &s_mont, &p256_orde);
    bn_mont_mul(&u1_mont, &e_mont, &w, &p256_orde);
    bn_mont_mul(&u2_mont, &r_mont, &w, &p256_orde);
    bn_van_mont(&u1, &u1_mont, &p256_orde);
    bn_van_mont(&u2, &u2_mont, &p256_orde);
    p256_generator(&g);
    p256_scalair_mul(&deel1, &u1, &g);
    p256_scalair_mul(&deel2, &u2, &q);
    p256_optellen(&som, &deel1, &deel2);
    if (som.oneindig || bn_is_nul(&som.z))
        return 0;
    /* Naar gewone coordinaten: x / z^2 */
    bn256 z_inv, z_inv2, x_mont, x;
    bn_inverse_mont(&z_inv, &som.z, &p256_veld);
    bn_mont_mul(&z_inv2, &z_inv, &z_inv, &p256_veld);
    bn_mont_mul(&x_mont, &som.x, &z_inv2, &p256_veld);
    bn_van_mont(&x, &x_mont, &p256_veld);
    if (bn_cmp(&x, &p256_orde.m) >= 0)
        bn_sub_raw(&x, &x, &p256_orde.m);
    return bn_cmp(&x, &r) == 0;
}

/* Zelftest: testvector uit RFC 6979, bijlage A.2.5.
 * Bericht "sample", SHA-256, bekende sleutel en (r, s).
 * Een omgedraaid bit in s moet geweigerd worden. */
static int ecdsa_p256_zelftest(void)
{
    static const u8 sleutel[65] = { 
        0x04, 0x60, 0xfe, 0xd4, 0xba, 0x25, 0x5a, 0x9d,
        0x31, 0xc9, 0x61, 0xeb, 0x74, 0xc6, 0x35, 0x6d,
        0x68, 0xc0, 0x49, 0xb8, 0x92, 0x3b, 0x61, 0xfa,
        0x6c, 0xe6, 0x69, 0x62, 0x2e, 0x60, 0xf2, 0x9f,
        0xb6, 0x79, 0x03, 0xfe, 0x10, 0x08, 0xb8, 0xbc,
        0x99, 0xa4, 0x1a, 0xe9, 0xe9, 0x56, 0x28, 0xbc,
        0x64, 0xf2, 0xf1, 0xb2, 0x0c, 0x2d, 0x7e, 0x9f,
        0x51, 0x77, 0xa3, 0xc2, 0x94, 0xd4, 0x46, 0x22,
        0x99,
     };
    static const u8 r_bytes[32] = { 
        0xef, 0xd4, 0x8b, 0x2a, 0xac, 0xb6, 0xa8, 0xfd,
        0x11, 0x40, 0xdd, 0x9c, 0xd4, 0x5e, 0x81, 0xd6,
        0x9d, 0x2c, 0x87, 0x7b, 0x56, 0xaa, 0xf9, 0x91,
        0xc3, 0x4d, 0x0e, 0xa8, 0x4e, 0xaf, 0x37, 0x16,
     };
    static u8 s_bytes[32] = { 
        0x08, 0x34, 0xe3, 0x6a, 0xd2, 0x9a, 0x83, 0xbf,
        0x2b, 0xc9, 0x38, 0x5e, 0x49, 0x1d, 0x60, 0x99,
        0xc8, 0xfd, 0xf9, 0xd1, 0xed, 0x67, 0xaa, 0x7e,
        0xa5, 0xf5, 0x1f, 0x93, 0x78, 0x28, 0x57, 0xa9,
     };
    u8 hash[32];
    sha256((const u8 *)"sample", 6, hash);
    if (!ecdsa_p256_controleer(sleutel, hash, r_bytes, s_bytes))
        return 0;
    s_bytes[31] ^= 1;
    int geweigerd =
        !ecdsa_p256_controleer(sleutel, hash, r_bytes, s_bytes);
    s_bytes[31] ^= 1;
    return geweigerd;
}

/* Een DER-getal (INTEGER) naar 32 bytes, met controle
 * op negatief, te groot of slordig geschreven nullen. */
static int ecdsa_der_getal(const der_doos *doos, u8 uit[32])
{
    if (doos->tag != 0x02 || doos->inhoud_lengte < 1)
        return 0;
    const u8 *p = doos->inhoud;
    int lengte = doos->inhoud_lengte;
    if (p[0] & 0x80)
        return 0;                     /* negatief */
    if (lengte > 1 && p[0] == 0 && !(p[1] & 0x80))
        return 0;                     /* overbodige nul */
    while (lengte > 0 && p[0] == 0) {
        p++;
        lengte--;
    }
    if (lengte < 1 || lengte > 32)
        return 0;
    for (int i = 0; i < 32; i++)
        uit[i] = 0;
    for (int i = 0; i < lengte; i++)
        uit[32 - lengte + i] = p[i];
    return 1;
}

/* Openbare sleutel van de oefen-CA 'Alissa Oefen-CA'.
 * Die staat ingebouwd, zoals een browser vertrouwde
 * uitgevers ingebouwd heeft. Het is alleen een oefen-CA:
 * geen echte site wordt hiermee vertrouwd. */
static const u8 oefen_ca_sleutel[65] = { 
        0x04, 0x40, 0x9b, 0x02, 0x6b, 0x79, 0x82, 0x19,
        0x66, 0xc6, 0x52, 0x88, 0x12, 0x7c, 0xda, 0xf6,
        0x08, 0x6d, 0x9a, 0x1b, 0x05, 0x3e, 0x4e, 0xc1,
        0x0d, 0xb4, 0x26, 0x7b, 0x8b, 0x7d, 0x74, 0xcf,
        0x0f, 0xa3, 0x62, 0x29, 0x44, 0x8c, 0xa2, 0xb9,
        0xe6, 0xa5, 0xa7, 0xbf, 0x89, 0xa5, 0x43, 0x7a,
        0x6c, 0x65, 0x9f, 0x6a, 0xa2, 0x62, 0xdb, 0xae,
        0x40, 0x83, 0xe8, 0x12, 0xb0, 0x8e, 0xfb, 0x3d,
        0x75,
     };

/* Handtekening op het oefencertificaat controleren.
 * Met knoei=1 veranderen we eerst stiekem een letter in
 * de getekende inhoud; dat moet geweigerd worden. */
static int oefencertificaat_controleer(int knoei)
{
    int lengte = (int)sizeof(oefencertificaat_der);
    der_doos certificaat, tbs, alg, handtekening;
    const u8 *cursor = oefencertificaat_der;
    const u8 *einde = cursor + lengte;
    if (!der_volgende(&cursor, einde, &certificaat) ||
        certificaat.tag != 0x30 || cursor != einde)
        return 0;
    const u8 *tbs_start = certificaat.inhoud;
    cursor = certificaat.inhoud;
    einde = cursor + certificaat.inhoud_lengte;
    if (!der_volgende(&cursor, einde, &tbs) || tbs.tag != 0x30 ||
        !der_volgende(&cursor, einde, &alg) ||
        !der_volgende(&cursor, einde, &handtekening) ||
        handtekening.tag != 0x03 ||
        handtekening.inhoud_lengte < 2 ||
        handtekening.inhoud[0] != 0 || cursor != einde)
        return 0;
    der_doos alg_oid, alg_parameter;
    int heeft_parameter;
    static const u8 oid_ecdsa_sha256[] =
        {0x2a,0x86,0x48,0xce,0x3d,0x04,0x03,0x02};
    if (!der_algoritme(&alg, &alg_oid, &alg_parameter,
                       &heeft_parameter) ||
        !der_is(&alg_oid, oid_ecdsa_sha256, 8))
        return 0;
    /* Handtekening zelf is weer DER: SEQUENCE(r, s) */
    der_doos sig, r_doos, s_doos;
    cursor = handtekening.inhoud + 1;
    einde = handtekening.inhoud + handtekening.inhoud_lengte;
    if (!der_volgende(&cursor, einde, &sig) || sig.tag != 0x30 ||
        cursor != einde)
        return 0;
    cursor = sig.inhoud;
    einde = cursor + sig.inhoud_lengte;
    u8 r_bytes[32], s_bytes[32];
    if (!der_volgende(&cursor, einde, &r_doos) ||
        !der_volgende(&cursor, einde, &s_doos) ||
        cursor != einde ||
        !ecdsa_der_getal(&r_doos, r_bytes) ||
        !ecdsa_der_getal(&s_doos, s_bytes))
        return 0;
    u8 hash[32];
    if (!knoei) {
        sha256(tbs_start, tbs.totaal_lengte, hash);
    } else {
        static u8 kopie[1024];
        if (tbs.totaal_lengte > (int)sizeof(kopie))
            return 0;
        for (int i = 0; i < tbs.totaal_lengte; i++)
            kopie[i] = tbs_start[i];
        /* Eerste letter van coldmania.be stiekem veranderen */
        const char *naam = "coldmania.be";
        for (int i = 0; i + 12 <= tbs.totaal_lengte; i++) {
            int zelfde = 1;
            for (int j = 0; j < 12; j++)
                if (kopie[i + j] != (u8)naam[j])
                    zelfde = 0;
            if (zelfde) {
                kopie[i] ^= 1;
                break;
            }
        }
        sha256(kopie, tbs.totaal_lengte, hash);
    }
    return ecdsa_p256_controleer(oefen_ca_sleutel, hash,
                                 r_bytes, s_bytes);
}

/* Commando 'ecdsa': handtekening op het oefencertificaat
 * echt controleren, inclusief knoei-test. */
static void ecdsa(void)
{
    print("Internet les 13: ECDSA P-256 controleren.\n");
    print("Alissa: plezant, nu controleer ik de\n");
    print("handtekening op het paspoort echt, met de\n");
    print("openbare sleutel van de oefen-CA.\n");
    print(ecdsa_p256_zelftest()
          ? "Zelftest: RFC 6979-testvector klopt\n"
            "(bericht 'sample'), omgedraaid bit\n"
            "in s geweigerd.\n"
          : "Zelftest: ECDSA klopt NIET.\n");
    print("\nOefencertificaat coldmania.be, uitgever\n");
    print("Alissa Oefen-CA (typ 'certificaat lees'):\n");
    print(oefencertificaat_controleer(0)
          ? "Handtekening (ECDSA met SHA-256) klopt:\n"
            "echt getekend door de oefen-CA en de\n"
            "inhoud is niet veranderd.\n"
          : "Handtekening klopt NIET.\n");
    print(oefencertificaat_controleer(1)
          ? "Knoei-test MISLUKT: veranderde inhoud\n"
            "werd aanvaard.\n"
          : "Knoei-test: een letter stiekem veranderd\n"
            "in de naam, en hop, geweigerd.\n");
    print("\nEerlijk: de oefen-CA-sleutel staat ingebouwd,\n");
    print("zoals een browser vertrouwde uitgevers heeft.\n");
    print("De hele keten volgen tot een vertrouwde\n");
    print("root, met naam en datum, kan sinds les 14\n");
    print("(typ 'keten'). CertificateVerify nakijken\n");
    print("in 'veilig' kan sinds les 15: typ\n");
    print("'veilig coldmania.be'.\n");
}


/* --- Internet, les 14: vertrouwensketen controleren ---
 * Een site toont meestal niet alleen zijn eigen
 * certificaat, maar een keten: site -> tussen-CA ->
 * vertrouwde root. Alissa controleert hier een
 * ingebouwde oefenketen voor coldmania.be echt:
 * elke handtekening met de openbare sleutel van de
 * uitgever erboven, de uitgever-naam tegen de naam
 * van het certificaat erboven, of tussen-CA en root
 * echt CA mogen zijn (basicConstraints), de
 * site-naam in subjectAltName en de geldigheid
 * tegen de klok van de computer. De root is alleen
 * vertrouwd omdat zijn vingerafdruk ingebouwd staat,
 * zoals een browser een lijst vertrouwde roots heeft.
 * Eerlijk: dit is een oefenketen met 1 root. Echte
 * sites vragen een hele root-lijst, controle op
 * ingetrokken certificaten en inbouw in 'veilig'
 * (met CertificateVerify); dat is nog niet gedaan,
 * dus 'veilig' stopt nog eerlijk bij een echt
 * certificaat. */
static const u8 keten_site_der[] = {
    0x30, 0x82, 0x01, 0xed, 0x30, 0x82, 0x01, 0x92, 0xa0, 0x03, 0x02, 0x01,
    0x02, 0x02, 0x02, 0x10, 0x02, 0x30, 0x0a, 0x06, 0x08, 0x2a, 0x86, 0x48,
    0xce, 0x3d, 0x04, 0x03, 0x02, 0x30, 0x2f, 0x31, 0x19, 0x30, 0x17, 0x06,
    0x03, 0x55, 0x04, 0x03, 0x0c, 0x10, 0x41, 0x6c, 0x69, 0x73, 0x73, 0x61,
    0x20, 0x54, 0x75, 0x73, 0x73, 0x65, 0x6e, 0x2d, 0x43, 0x41, 0x31, 0x12,
    0x30, 0x10, 0x06, 0x03, 0x55, 0x04, 0x0a, 0x0c, 0x09, 0x43, 0x6f, 0x6c,
    0x64, 0x6d, 0x61, 0x6e, 0x69, 0x61, 0x30, 0x1e, 0x17, 0x0d, 0x32, 0x35,
    0x30, 0x31, 0x30, 0x31, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x5a, 0x17,
    0x0d, 0x32, 0x38, 0x30, 0x31, 0x30, 0x31, 0x30, 0x30, 0x30, 0x30, 0x30,
    0x30, 0x5a, 0x30, 0x2b, 0x31, 0x15, 0x30, 0x13, 0x06, 0x03, 0x55, 0x04,
    0x03, 0x0c, 0x0c, 0x63, 0x6f, 0x6c, 0x64, 0x6d, 0x61, 0x6e, 0x69, 0x61,
    0x2e, 0x62, 0x65, 0x31, 0x12, 0x30, 0x10, 0x06, 0x03, 0x55, 0x04, 0x0a,
    0x0c, 0x09, 0x43, 0x6f, 0x6c, 0x64, 0x6d, 0x61, 0x6e, 0x69, 0x61, 0x30,
    0x59, 0x30, 0x13, 0x06, 0x07, 0x2a, 0x86, 0x48, 0xce, 0x3d, 0x02, 0x01,
    0x06, 0x08, 0x2a, 0x86, 0x48, 0xce, 0x3d, 0x03, 0x01, 0x07, 0x03, 0x42,
    0x00, 0x04, 0x09, 0xb7, 0xa8, 0x1f, 0xd1, 0xcc, 0xba, 0x60, 0xa7, 0x27,
    0x0d, 0xf4, 0xf5, 0x9d, 0xb0, 0x87, 0xa5, 0x7b, 0xd8, 0x05, 0x88, 0x82,
    0xa6, 0x10, 0x1a, 0x34, 0x19, 0x83, 0xcc, 0xfe, 0x4c, 0x62, 0x10, 0x11,
    0xfd, 0x06, 0xec, 0x03, 0xef, 0x46, 0x35, 0x43, 0x9c, 0xa7, 0xa4, 0xb9,
    0xc2, 0x75, 0x1d, 0xc6, 0x61, 0x8f, 0xbd, 0x05, 0x25, 0xe2, 0x19, 0xf6,
    0x49, 0xf3, 0xdf, 0x76, 0x7f, 0x86, 0xa3, 0x81, 0xa1, 0x30, 0x81, 0x9e,
    0x30, 0x0c, 0x06, 0x03, 0x55, 0x1d, 0x13, 0x01, 0x01, 0xff, 0x04, 0x02,
    0x30, 0x00, 0x30, 0x0e, 0x06, 0x03, 0x55, 0x1d, 0x0f, 0x01, 0x01, 0xff,
    0x04, 0x04, 0x03, 0x02, 0x07, 0x80, 0x30, 0x13, 0x06, 0x03, 0x55, 0x1d,
    0x25, 0x04, 0x0c, 0x30, 0x0a, 0x06, 0x08, 0x2b, 0x06, 0x01, 0x05, 0x05,
    0x07, 0x03, 0x01, 0x30, 0x29, 0x06, 0x03, 0x55, 0x1d, 0x11, 0x04, 0x22,
    0x30, 0x20, 0x82, 0x0c, 0x63, 0x6f, 0x6c, 0x64, 0x6d, 0x61, 0x6e, 0x69,
    0x61, 0x2e, 0x62, 0x65, 0x82, 0x10, 0x77, 0x77, 0x77, 0x2e, 0x63, 0x6f,
    0x6c, 0x64, 0x6d, 0x61, 0x6e, 0x69, 0x61, 0x2e, 0x62, 0x65, 0x30, 0x1d,
    0x06, 0x03, 0x55, 0x1d, 0x0e, 0x04, 0x16, 0x04, 0x14, 0x88, 0xb4, 0x76,
    0x4e, 0x46, 0x2f, 0x70, 0xd5, 0x1d, 0x39, 0x32, 0x30, 0x93, 0xfd, 0xb5,
    0x81, 0x18, 0x74, 0x7b, 0x0e, 0x30, 0x1f, 0x06, 0x03, 0x55, 0x1d, 0x23,
    0x04, 0x18, 0x30, 0x16, 0x80, 0x14, 0x87, 0xff, 0x0c, 0xfe, 0x3f, 0x9c,
    0xc3, 0xa6, 0x33, 0x98, 0x04, 0xc2, 0x21, 0xae, 0x0b, 0x9a, 0x67, 0x89,
    0xdb, 0xd7, 0x30, 0x0a, 0x06, 0x08, 0x2a, 0x86, 0x48, 0xce, 0x3d, 0x04,
    0x03, 0x02, 0x03, 0x49, 0x00, 0x30, 0x46, 0x02, 0x21, 0x00, 0xcf, 0x17,
    0x92, 0x92, 0x8b, 0xc2, 0x2e, 0x92, 0x07, 0x08, 0xcf, 0x02, 0xbe, 0xd1,
    0x14, 0x15, 0xa9, 0x58, 0x58, 0x56, 0x40, 0xdc, 0x10, 0x85, 0x0f, 0xbe,
    0xa8, 0x35, 0x75, 0x46, 0xd9, 0xb6, 0x02, 0x21, 0x00, 0xf2, 0xd6, 0xd2,
    0x23, 0x98, 0x26, 0x62, 0x2b, 0x33, 0x18, 0x87, 0x79, 0xb2, 0x98, 0x7d,
    0x61, 0x27, 0x25, 0x4b, 0x9e, 0xcd, 0x4a, 0x57, 0x8d, 0x0a, 0x30, 0x75,
    0xa2, 0x71, 0x3f, 0x0a, 0xb7,
};
static const u8 keten_tussen_der[] = {
    0x30, 0x82, 0x01, 0xba, 0x30, 0x82, 0x01, 0x60, 0xa0, 0x03, 0x02, 0x01,
    0x02, 0x02, 0x02, 0x10, 0x01, 0x30, 0x0a, 0x06, 0x08, 0x2a, 0x86, 0x48,
    0xce, 0x3d, 0x04, 0x03, 0x02, 0x30, 0x35, 0x31, 0x1f, 0x30, 0x1d, 0x06,
    0x03, 0x55, 0x04, 0x03, 0x0c, 0x16, 0x41, 0x6c, 0x69, 0x73, 0x73, 0x61,
    0x20, 0x56, 0x65, 0x72, 0x74, 0x72, 0x6f, 0x75, 0x77, 0x64, 0x65, 0x20,
    0x52, 0x6f, 0x6f, 0x74, 0x31, 0x12, 0x30, 0x10, 0x06, 0x03, 0x55, 0x04,
    0x0a, 0x0c, 0x09, 0x43, 0x6f, 0x6c, 0x64, 0x6d, 0x61, 0x6e, 0x69, 0x61,
    0x30, 0x1e, 0x17, 0x0d, 0x32, 0x35, 0x30, 0x31, 0x30, 0x31, 0x30, 0x30,
    0x30, 0x30, 0x30, 0x30, 0x5a, 0x17, 0x0d, 0x33, 0x30, 0x30, 0x31, 0x30,
    0x31, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x5a, 0x30, 0x2f, 0x31, 0x19,
    0x30, 0x17, 0x06, 0x03, 0x55, 0x04, 0x03, 0x0c, 0x10, 0x41, 0x6c, 0x69,
    0x73, 0x73, 0x61, 0x20, 0x54, 0x75, 0x73, 0x73, 0x65, 0x6e, 0x2d, 0x43,
    0x41, 0x31, 0x12, 0x30, 0x10, 0x06, 0x03, 0x55, 0x04, 0x0a, 0x0c, 0x09,
    0x43, 0x6f, 0x6c, 0x64, 0x6d, 0x61, 0x6e, 0x69, 0x61, 0x30, 0x59, 0x30,
    0x13, 0x06, 0x07, 0x2a, 0x86, 0x48, 0xce, 0x3d, 0x02, 0x01, 0x06, 0x08,
    0x2a, 0x86, 0x48, 0xce, 0x3d, 0x03, 0x01, 0x07, 0x03, 0x42, 0x00, 0x04,
    0x7e, 0xaf, 0x07, 0x35, 0xda, 0x3b, 0x2e, 0xaa, 0xe0, 0xa2, 0x15, 0x75,
    0xc7, 0xcc, 0x7a, 0xb8, 0x61, 0x83, 0x58, 0xc8, 0x97, 0x6c, 0x2a, 0x4c,
    0x43, 0xdb, 0x2a, 0xdc, 0x28, 0x7a, 0x65, 0x09, 0xf9, 0x48, 0xbf, 0x87,
    0x9e, 0xf9, 0x27, 0x9a, 0x13, 0xe4, 0x6c, 0x65, 0x6d, 0xba, 0xd4, 0x8a,
    0x36, 0x23, 0x32, 0x77, 0xcf, 0xfe, 0xe5, 0x61, 0x42, 0x34, 0x2a, 0x13,
    0x61, 0x37, 0x79, 0x78, 0xa3, 0x66, 0x30, 0x64, 0x30, 0x12, 0x06, 0x03,
    0x55, 0x1d, 0x13, 0x01, 0x01, 0xff, 0x04, 0x08, 0x30, 0x06, 0x01, 0x01,
    0xff, 0x02, 0x01, 0x00, 0x30, 0x0e, 0x06, 0x03, 0x55, 0x1d, 0x0f, 0x01,
    0x01, 0xff, 0x04, 0x04, 0x03, 0x02, 0x01, 0x06, 0x30, 0x1d, 0x06, 0x03,
    0x55, 0x1d, 0x0e, 0x04, 0x16, 0x04, 0x14, 0x87, 0xff, 0x0c, 0xfe, 0x3f,
    0x9c, 0xc3, 0xa6, 0x33, 0x98, 0x04, 0xc2, 0x21, 0xae, 0x0b, 0x9a, 0x67,
    0x89, 0xdb, 0xd7, 0x30, 0x1f, 0x06, 0x03, 0x55, 0x1d, 0x23, 0x04, 0x18,
    0x30, 0x16, 0x80, 0x14, 0x29, 0x37, 0x2e, 0x88, 0x1b, 0x40, 0xc7, 0x07,
    0xc7, 0x12, 0xd3, 0x73, 0x56, 0x55, 0xfc, 0xbc, 0xc6, 0x4c, 0xa7, 0x2f,
    0x30, 0x0a, 0x06, 0x08, 0x2a, 0x86, 0x48, 0xce, 0x3d, 0x04, 0x03, 0x02,
    0x03, 0x48, 0x00, 0x30, 0x45, 0x02, 0x20, 0x15, 0x03, 0x8b, 0x37, 0xdc,
    0x95, 0xd8, 0xf1, 0xb7, 0x11, 0xac, 0xab, 0x66, 0xc0, 0x97, 0x68, 0x55,
    0x05, 0xc1, 0xd9, 0x2d, 0xfd, 0xdd, 0xd8, 0xae, 0x2d, 0xe9, 0x8e, 0xc4,
    0x0f, 0x7c, 0x0e, 0x02, 0x21, 0x00, 0xad, 0xa4, 0xa0, 0xb6, 0x9e, 0xef,
    0x3c, 0x9e, 0xf2, 0xb9, 0x87, 0xd9, 0x3e, 0x23, 0x62, 0x22, 0xd4, 0x46,
    0x0f, 0xc4, 0x36, 0x73, 0xd6, 0xa5, 0xef, 0x29, 0x9c, 0x4b, 0x03, 0x56,
    0x97, 0x4e,
};
static const u8 keten_root_der[] = {
    0x30, 0x82, 0x01, 0xa0, 0x30, 0x82, 0x01, 0x45, 0xa0, 0x03, 0x02, 0x01,
    0x02, 0x02, 0x02, 0x10, 0x00, 0x30, 0x0a, 0x06, 0x08, 0x2a, 0x86, 0x48,
    0xce, 0x3d, 0x04, 0x03, 0x02, 0x30, 0x35, 0x31, 0x1f, 0x30, 0x1d, 0x06,
    0x03, 0x55, 0x04, 0x03, 0x0c, 0x16, 0x41, 0x6c, 0x69, 0x73, 0x73, 0x61,
    0x20, 0x56, 0x65, 0x72, 0x74, 0x72, 0x6f, 0x75, 0x77, 0x64, 0x65, 0x20,
    0x52, 0x6f, 0x6f, 0x74, 0x31, 0x12, 0x30, 0x10, 0x06, 0x03, 0x55, 0x04,
    0x0a, 0x0c, 0x09, 0x43, 0x6f, 0x6c, 0x64, 0x6d, 0x61, 0x6e, 0x69, 0x61,
    0x30, 0x1e, 0x17, 0x0d, 0x32, 0x35, 0x30, 0x31, 0x30, 0x31, 0x30, 0x30,
    0x30, 0x30, 0x30, 0x30, 0x5a, 0x17, 0x0d, 0x33, 0x35, 0x30, 0x31, 0x30,
    0x31, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x5a, 0x30, 0x35, 0x31, 0x1f,
    0x30, 0x1d, 0x06, 0x03, 0x55, 0x04, 0x03, 0x0c, 0x16, 0x41, 0x6c, 0x69,
    0x73, 0x73, 0x61, 0x20, 0x56, 0x65, 0x72, 0x74, 0x72, 0x6f, 0x75, 0x77,
    0x64, 0x65, 0x20, 0x52, 0x6f, 0x6f, 0x74, 0x31, 0x12, 0x30, 0x10, 0x06,
    0x03, 0x55, 0x04, 0x0a, 0x0c, 0x09, 0x43, 0x6f, 0x6c, 0x64, 0x6d, 0x61,
    0x6e, 0x69, 0x61, 0x30, 0x59, 0x30, 0x13, 0x06, 0x07, 0x2a, 0x86, 0x48,
    0xce, 0x3d, 0x02, 0x01, 0x06, 0x08, 0x2a, 0x86, 0x48, 0xce, 0x3d, 0x03,
    0x01, 0x07, 0x03, 0x42, 0x00, 0x04, 0x90, 0x26, 0x59, 0x9e, 0xd6, 0xb2,
    0x91, 0x53, 0xb1, 0xca, 0xb6, 0x71, 0x1c, 0x0f, 0xbb, 0x05, 0xfb, 0x3f,
    0x41, 0x7c, 0x43, 0xd1, 0xfc, 0x48, 0xb6, 0x49, 0x1f, 0x7c, 0x31, 0x79,
    0xe3, 0x5b, 0x23, 0xb5, 0x8f, 0xc2, 0xcf, 0xa8, 0xcd, 0x9d, 0x76, 0x92,
    0x70, 0x56, 0x13, 0xe8, 0xd4, 0x63, 0xd9, 0xd8, 0x37, 0x41, 0x1a, 0x2d,
    0x55, 0x11, 0xca, 0x09, 0xbc, 0xb2, 0x47, 0x29, 0x63, 0x12, 0xa3, 0x45,
    0x30, 0x43, 0x30, 0x12, 0x06, 0x03, 0x55, 0x1d, 0x13, 0x01, 0x01, 0xff,
    0x04, 0x08, 0x30, 0x06, 0x01, 0x01, 0xff, 0x02, 0x01, 0x01, 0x30, 0x0e,
    0x06, 0x03, 0x55, 0x1d, 0x0f, 0x01, 0x01, 0xff, 0x04, 0x04, 0x03, 0x02,
    0x01, 0x06, 0x30, 0x1d, 0x06, 0x03, 0x55, 0x1d, 0x0e, 0x04, 0x16, 0x04,
    0x14, 0x29, 0x37, 0x2e, 0x88, 0x1b, 0x40, 0xc7, 0x07, 0xc7, 0x12, 0xd3,
    0x73, 0x56, 0x55, 0xfc, 0xbc, 0xc6, 0x4c, 0xa7, 0x2f, 0x30, 0x0a, 0x06,
    0x08, 0x2a, 0x86, 0x48, 0xce, 0x3d, 0x04, 0x03, 0x02, 0x03, 0x49, 0x00,
    0x30, 0x46, 0x02, 0x21, 0x00, 0xca, 0xaa, 0x47, 0x07, 0x35, 0xd1, 0x91,
    0x5e, 0xec, 0xeb, 0xc4, 0xe7, 0xe8, 0xae, 0x71, 0x4d, 0xe2, 0x2a, 0x0f,
    0x77, 0x39, 0xd1, 0x6a, 0x7e, 0x9d, 0xeb, 0x63, 0x84, 0x53, 0x0f, 0x13,
    0xe9, 0x02, 0x21, 0x00, 0xf3, 0x41, 0x51, 0xc0, 0xb1, 0x04, 0xc1, 0x60,
    0x1c, 0x12, 0xba, 0x0a, 0xd7, 0x23, 0xcb, 0x8a, 0xaa, 0x21, 0x6a, 0x50,
    0xdc, 0x62, 0x5a, 0xd5, 0x03, 0x70, 0xf9, 0x23, 0x6e, 0xae, 0x09, 0xea,
};
static const u8 keten_root_vingerafdruk[32] = {
    0x77, 0x5d, 0xfa, 0x13, 0x73, 0x30, 0x8f, 0x70, 0x40, 0x32, 0xc2, 0xcf, 0x90, 0xc7, 0xcf, 0xcf, 0x7a, 0x92, 0xf6, 0x0f, 0x4e, 0xdd, 0x8e, 0x61, 0xb9, 0x52, 0x8b, 0xa5, 0x05, 0x6d, 0x1a, 0xb4
};

typedef struct {
    const u8 *der;
    int der_lengte;
    der_doos tbs, uitgever, onderwerp, van, tot;
    const u8 *tbs_start;
    int tbs_lengte;
    u8 r[32], s[32];
    u8 sleutel[65];
} cert_info;

static int cert_parse(const u8 *der, int lengte, cert_info *info)
{
    der_doos certificaat, alg, handtekening, veld, serie;
    der_doos geldigheid, sleutel_info, alg_oid, alg_parameter;
    int heeft_parameter;
    static const u8 oid_ecdsa_sha256[] =
        {0x2a,0x86,0x48,0xce,0x3d,0x04,0x03,0x02};
    static const u8 oid_ec[] =
        {0x2a,0x86,0x48,0xce,0x3d,0x02,0x01};
    static const u8 oid_p256[] =
        {0x2a,0x86,0x48,0xce,0x3d,0x03,0x01,0x07};
    info->der = der;
    info->der_lengte = lengte;
    const u8 *cursor = der;
    const u8 *einde = cursor + lengte;
    if (!der_volgende(&cursor, einde, &certificaat) ||
        certificaat.tag != 0x30 || cursor != einde)
        return 0;
    info->tbs_start = certificaat.inhoud;
    cursor = certificaat.inhoud;
    einde = cursor + certificaat.inhoud_lengte;
    if (!der_volgende(&cursor, einde, &info->tbs) ||
        info->tbs.tag != 0x30 ||
        !der_volgende(&cursor, einde, &alg) ||
        !der_volgende(&cursor, einde, &handtekening) ||
        handtekening.tag != 0x03 ||
        handtekening.inhoud_lengte < 2 ||
        handtekening.inhoud[0] != 0 || cursor != einde)
        return 0;
    info->tbs_lengte = info->tbs.totaal_lengte;
    if (!der_algoritme(&alg, &alg_oid, &alg_parameter,
                       &heeft_parameter) ||
        !der_is(&alg_oid, oid_ecdsa_sha256, 8))
        return 0;
    der_doos sig, r_doos, s_doos;
    cursor = handtekening.inhoud + 1;
    einde = handtekening.inhoud + handtekening.inhoud_lengte;
    if (!der_volgende(&cursor, einde, &sig) || sig.tag != 0x30 ||
        cursor != einde)
        return 0;
    cursor = sig.inhoud;
    einde = cursor + sig.inhoud_lengte;
    if (!der_volgende(&cursor, einde, &r_doos) ||
        !der_volgende(&cursor, einde, &s_doos) ||
        cursor != einde ||
        !ecdsa_der_getal(&r_doos, info->r) ||
        !ecdsa_der_getal(&s_doos, info->s))
        return 0;
    cursor = info->tbs.inhoud;
    einde = cursor + info->tbs.inhoud_lengte;
    if (!der_volgende(&cursor, einde, &veld))
        return 0;
    if (veld.tag == 0xa0) {
        if (!der_volgende(&cursor, einde, &serie))
            return 0;
    } else {
        serie = veld;
    }
    der_doos tbs_alg;
    if (serie.tag != 0x02 ||
        !der_volgende(&cursor, einde, &tbs_alg) ||
        !der_volgende(&cursor, einde, &info->uitgever) ||
        info->uitgever.tag != 0x30 ||
        !der_volgende(&cursor, einde, &geldigheid) ||
        geldigheid.tag != 0x30 ||
        !der_volgende(&cursor, einde, &info->onderwerp) ||
        info->onderwerp.tag != 0x30 ||
        !der_volgende(&cursor, einde, &sleutel_info) ||
        sleutel_info.tag != 0x30)
        return 0;
    cursor = geldigheid.inhoud;
    einde = cursor + geldigheid.inhoud_lengte;
    if (!der_volgende(&cursor, einde, &info->van) ||
        !der_volgende(&cursor, einde, &info->tot) ||
        cursor != einde)
        return 0;
    der_doos sleutel_alg, openbare_sleutel;
    cursor = sleutel_info.inhoud;
    einde = cursor + sleutel_info.inhoud_lengte;
    if (!der_volgende(&cursor, einde, &sleutel_alg) ||
        !der_volgende(&cursor, einde, &openbare_sleutel) ||
        openbare_sleutel.tag != 0x03 ||
        openbare_sleutel.inhoud_lengte != 66 ||
        openbare_sleutel.inhoud[0] != 0 ||
        openbare_sleutel.inhoud[1] != 0x04 ||
        cursor != einde)
        return 0;
    if (!der_algoritme(&sleutel_alg, &alg_oid, &alg_parameter,
                       &heeft_parameter) ||
        !der_is(&alg_oid, oid_ec, 7) ||
        !heeft_parameter ||
        !der_is(&alg_parameter, oid_p256, 8))
        return 0;
    for (int i = 0; i < 65; i++)
        info->sleutel[i] = openbare_sleutel.inhoud[1 + i];
    return 1;
}

static int cert_naam_zelfde(const der_doos *a, const der_doos *b)
{
    if (a->totaal_lengte != b->totaal_lengte)
        return 0;
    const u8 *a_start = a->inhoud - (a->totaal_lengte - a->inhoud_lengte);
    const u8 *b_start = b->inhoud - (b->totaal_lengte - b->inhoud_lengte);
    for (int i = 0; i < a->totaal_lengte; i++)
        if (a_start[i] != b_start[i])
            return 0;
    return 1;
}

static int dagen_sinds_1970(int jaar, int maand, int dag)
{
    jaar -= maand <= 2;
    int eeuw = (jaar >= 0 ? jaar : jaar - 399) / 400;
    int jaar_in_eeuw = jaar - eeuw * 400;
    int dag_in_jaar = (153 * (maand + (maand > 2 ? -3 : 9)) + 2) / 5
                      + dag - 1;
    int dag_in_eeuw = jaar_in_eeuw * 365 + jaar_in_eeuw / 4
                      - jaar_in_eeuw / 100 + dag_in_jaar;
    return eeuw * 146097 + dag_in_eeuw - 719468;
}

static int cert_tijd_minuten(const der_doos *tijd, int *uit)
{
    int jaar, pos;
    if (tijd->tag == 0x17) {
        int kort = der_getal2(tijd, 0);
        if (kort < 0)
            return 0;
        jaar = kort < 50 ? 2000 + kort : 1900 + kort;
        pos = 2;
    } else if (tijd->tag == 0x18) {
        int eeuw = der_getal2(tijd, 0), rest = der_getal2(tijd, 2);
        if (eeuw < 0 || rest < 0)
            return 0;
        jaar = eeuw * 100 + rest;
        pos = 4;
    } else {
        return 0;
    }
    int maand = der_getal2(tijd, pos);
    int dag = der_getal2(tijd, pos + 2);
    int uur = der_getal2(tijd, pos + 4);
    int minuut = der_getal2(tijd, pos + 6);
    int seconde = der_getal2(tijd, pos + 8);
    if (seconde < 0)
        seconde = 0;
    static const int dagen_per_maand[] = {
        31,28,31,30,31,30,31,31,30,31,30,31
    };
    if (maand < 1 || maand > 12 || dag < 1 ||
        dag > dagen_per_maand[maand - 1] +
              (maand == 2 && schrikkeljaar(jaar) ? 1 : 0) ||
        uur < 0 || uur > 23 || minuut < 0 || minuut > 59 ||
        seconde > 60)
        return 0;
    *uit = dagen_sinds_1970(jaar, maand, dag) * 1440
           + uur * 60 + minuut;
    return 1;
}

static int cert_geldig_op(const cert_info *info, int moment)
{
    int van, tot;
    return cert_tijd_minuten(&info->van, &van) &&
           cert_tijd_minuten(&info->tot, &tot) &&
           moment >= van && moment < tot;
}

static int nu_minuten(int *uit)
{
    struct rtc t;
    rtc_lees(&t);
    if (t.month < 1 || t.month > 12 || t.day < 1 || t.day > 31 ||
        t.hour < 0 || t.hour > 23 || t.min < 0 || t.min > 59)
        return 0;
    *uit = dagen_sinds_1970(t.year, t.month, t.day) * 1440
           + t.hour * 60 + t.min;
    return 1;
}

/* Extensie zoeken; waarde is de OCTET STRING-inhoud. */
static int cert_extensie(const cert_info *info, const u8 *oid,
                         int oid_lengte, der_doos *waarde)
{
    const u8 *cursor = info->tbs.inhoud;
    const u8 *einde = cursor + info->tbs.inhoud_lengte;
    der_doos veld;
    for (int i = 0; i < 7; i++) {
        if (!der_volgende(&cursor, einde, &veld))
            return 0;
        if (i == 0 && veld.tag != 0xa0)
            i = 1;
    }
    while (cursor < einde) {
        if (!der_volgende(&cursor, einde, &veld))
            return 0;
        if (veld.tag != 0xa3)
            continue;
        const u8 *p = veld.inhoud;
        const u8 *p_einde = p + veld.inhoud_lengte;
        der_doos extensies;
        if (!der_volgende(&p, p_einde, &extensies) ||
            extensies.tag != 0x30 || p != p_einde)
            return 0;
        const u8 *e = extensies.inhoud;
        const u8 *e_einde = e + extensies.inhoud_lengte;
        while (e < e_einde) {
            der_doos extensie, ext_oid, ext_waarde;
            if (!der_volgende(&e, e_einde, &extensie) ||
                extensie.tag != 0x30)
                return 0;
            const u8 *q = extensie.inhoud;
            const u8 *q_einde = q + extensie.inhoud_lengte;
            if (!der_volgende(&q, q_einde, &ext_oid))
                return 0;
            if (!der_is(&ext_oid, oid, oid_lengte))
                continue;
            if (!der_volgende(&q, q_einde, &ext_waarde))
                return 0;
            if (ext_waarde.tag == 0x01 &&
                !der_volgende(&q, q_einde, &ext_waarde))
                return 0;
            if (ext_waarde.tag != 0x04 || q != q_einde)
                return 0;
            *waarde = ext_waarde;
            return 1;
        }
    }
    return 0;
}

static int cert_is_ca(const cert_info *info)
{
    static const u8 oid_basis[] = {0x55, 0x1d, 0x13};
    der_doos waarde, seq, veld;
    if (!cert_extensie(info, oid_basis, 3, &waarde))
        return 0;
    const u8 *cursor = waarde.inhoud;
    const u8 *einde = cursor + waarde.inhoud_lengte;
    if (!der_volgende(&cursor, einde, &seq) || seq.tag != 0x30 ||
        cursor != einde)
        return 0;
    cursor = seq.inhoud;
    einde = cursor + seq.inhoud_lengte;
    if (cursor >= einde)
        return 0;                 /* leeg: geen CA */
    if (!der_volgende(&cursor, einde, &veld))
        return 0;
    return veld.tag == 0x01 && veld.inhoud_lengte == 1 &&
           veld.inhoud[0] != 0;
}

static int host_klopt_met_patron(const der_doos *patroon,
                                 const char *host)
{
    int host_lengte = 0;
    while (host[host_lengte])
        host_lengte++;
    int start = 0;
    if (patroon->inhoud_lengte >= 2 &&
        patroon->inhoud[0] == '*' && patroon->inhoud[1] == '.') {
        /* *.voorbeeld.be past op 1 stuk ervoor, niet meer. */
        int punt = -1;
        for (int i = 0; i < host_lengte; i++)
            if (host[i] == '.') { punt = i; break; }
        if (punt <= 0)
            return 0;
        start = punt;
        if (host_lengte - start != patroon->inhoud_lengte - 1)
            return 0;
        for (int i = 0; i < host_lengte - start; i++)
            if (klein(host[start + i]) !=
                klein((char)patroon->inhoud[1 + i]))
                return 0;
        return 1;
    }
    if (host_lengte != patroon->inhoud_lengte)
        return 0;
    for (int i = 0; i < host_lengte; i++)
        if (klein(host[i]) != klein((char)patroon->inhoud[i]))
            return 0;
    return 1;
}

static int cert_naam_klopt(const cert_info *info, const char *host)
{
    static const u8 oid_san[] = {0x55, 0x1d, 0x11};
    der_doos waarde, namen;
    if (!cert_extensie(info, oid_san, 3, &waarde))
        return 0;
    const u8 *cursor = waarde.inhoud;
    const u8 *einde = cursor + waarde.inhoud_lengte;
    if (!der_volgende(&cursor, einde, &namen) ||
        namen.tag != 0x30 || cursor != einde)
        return 0;
    cursor = namen.inhoud;
    einde = cursor + namen.inhoud_lengte;
    while (cursor < einde) {
        der_doos naam;
        if (!der_volgende(&cursor, einde, &naam))
            return 0;
        if (naam.tag == 0x82 && host_klopt_met_patron(&naam, host))
            return 1;
    }
    return 0;
}

static int cert_handtekening_klopt(const cert_info *info,
                                   const u8 sleutel[65])
{
    u8 hash[32];
    sha256(info->tbs_start, info->tbs_lengte, hash);
    return ecdsa_p256_controleer(sleutel, hash, info->r, info->s);
}

/* Commando 'keten': oefenketen stap voor stap controleren. */
static void keten(void)
{
    cert_info site, tussen, root;
    int nu;
    print("Internet les 14: vertrouwensketen.\n");
    print("Alissa: plezant, we volgen het paspoort\n");
    print("van de site tot de vertrouwde root.\n");
    if (!cert_parse(keten_site_der, (int)sizeof(keten_site_der),
                    &site) ||
        !cert_parse(keten_tussen_der,
                    (int)sizeof(keten_tussen_der), &tussen) ||
        !cert_parse(keten_root_der, (int)sizeof(keten_root_der),
                    &root) ||
        !nu_minuten(&nu)) {
        print("De oefenketen is kapot; ik stop eerlijk.\n");
        return;
    }
    print("1. Site: ");
    der_print_naam(&site.onderwerp);
    print("\n   Naam in SAN: ");
    print(cert_naam_klopt(&site, "coldmania.be")
          ? "coldmania.be klopt"
          : "coldmania.be klopt NIET");
    print(", datum: ");
    print(cert_geldig_op(&site, nu) ? "geldig.\n" : "NIET geldig.\n");
    print("2. Tussen-CA tekende de site: ");
    print(cert_naam_zelfde(&site.uitgever, &tussen.onderwerp) &&
          cert_handtekening_klopt(&site, tussen.sleutel)
          ? "klopt.\n" : "klopt NIET.\n");
    print("   Tussen-CA mag CA zijn: ");
    print(cert_is_ca(&tussen) && cert_geldig_op(&tussen, nu)
          ? "ja, datum geldig.\n" : "nee of datum fout.\n");
    print("3. Root tekende de tussen-CA: ");
    print(cert_naam_zelfde(&tussen.uitgever, &root.onderwerp) &&
          cert_handtekening_klopt(&tussen, root.sleutel)
          ? "klopt.\n" : "klopt NIET.\n");
    print("   Root mag CA zijn: ");
    print(cert_is_ca(&root) && cert_geldig_op(&root, nu)
          ? "ja, datum geldig.\n" : "nee of datum fout.\n");
    u8 vingerafdruk[32];
    sha256(keten_root_der, (int)sizeof(keten_root_der),
           vingerafdruk);
    int root_vertrouwd = 1;
    for (int i = 0; i < 32; i++)
        if (vingerafdruk[i] != keten_root_vingerafdruk[i])
            root_vertrouwd = 0;
    print("4. Root: ");
    der_print_naam(&root.onderwerp);
    print("\n   Zelfgetekend: ");
    print(cert_naam_zelfde(&root.uitgever, &root.onderwerp) &&
          cert_handtekening_klopt(&root, root.sleutel)
          ? "klopt" : "klopt NIET");
    print(", ingebouwd\n   vertrouwd (vingerafdruk): ");
    print(root_vertrouwd ? "ja.\n" : "nee.\n");
    int alles = cert_naam_klopt(&site, "coldmania.be") &&
        cert_geldig_op(&site, nu) && !cert_is_ca(&site) &&
        cert_naam_zelfde(&site.uitgever, &tussen.onderwerp) &&
        cert_handtekening_klopt(&site, tussen.sleutel) &&
        cert_is_ca(&tussen) && cert_geldig_op(&tussen, nu) &&
        cert_naam_zelfde(&tussen.uitgever, &root.onderwerp) &&
        cert_handtekening_klopt(&tussen, root.sleutel) &&
        cert_is_ca(&root) && cert_geldig_op(&root, nu) &&
        cert_naam_zelfde(&root.uitgever, &root.onderwerp) &&
        cert_handtekening_klopt(&root, root.sleutel) &&
        root_vertrouwd;
    print(alles
          ? "Keten klopt: coldmania.be -> tussen-CA\n"
            "-> vertrouwde root. Goed gedaan!\n"
          : "Keten klopt NIET; niet vertrouwen dus.\n");
    int later = dagen_sinds_1970(2029, 1, 1) * 1440;
    print("Tests die moeten mislukken:\n");
    print("- Foute naam voorbeeld.be: ");
    print(!cert_naam_klopt(&site, "voorbeeld.be")
          ? "geweigerd.\n" : "FOUT: aanvaard.\n");
    print("- Verlopen op 01-01-2029: ");
    print(!cert_geldig_op(&site, later)
          ? "geweigerd.\n" : "FOUT: aanvaard.\n");
    print("- Tussen-CA overslaan: ");
    print(!cert_handtekening_klopt(&site, root.sleutel)
          ? "geweigerd.\n" : "FOUT: aanvaard.\n");
    print("Eerlijk: oefenketen met 1 ingebouwde root.\n");
    print("In 'veilig' controleert Alissa deze keten\n");
    print("sinds les 15 echt over het netwerk. Echte\n");
    print("sites vragen nog een root-lijst en controle\n");
    print("op ingetrokken certificaten.\n");
}

/* --- Internet, les 9: X25519 + TLS-handshake-oefening ---
 * X25519 is de echte sleutelafspraak van TLS 1.3: beide
 * kanten maken een geheim getal van 32 bytes, sturen
 * alleen het openbare deel over de lijn en rekenen
 * daarna allebei hetzelfde gedeelde geheim uit, op de
 * kromme Curve25519 modulo het priemgetal 2^255-19.
 * Wij rekenen met 16 stukjes van 16 bits; vermenig-
 * vuldigen vouwt alles boven 2^256 terug met factor 38,
 * want 2^255 is 19 modulo dat priemgetal.
 * 'handshake' speelt daarna een hele TLS-handshake na
 * met Alissa als site: hallo, certificaat tonen, sleutel
 * afspreken met X25519 en versleuteld praten met
 * ChaCha20-Poly1305 (les 7 en 8).
 * Eerlijk: dit is nog geen echte verbinding met
 * coldmania.be. Het certificaat is een oefenpaspoort
 * waarvan de handtekening nog niet gecontroleerd wordt,
 * en de berichten gaan nog niet echt over TCP. */

typedef struct { u32 v[16]; } fe25519;

static void fe_nul(fe25519 *a)
{
    for (int i = 0; i < 16; i++)
        a->v[i] = 0;
}

static void fe_een(fe25519 *a)
{
    fe_nul(a);
    a->v[0] = 1;
}

static void fe_kopieer(fe25519 *doel, const fe25519 *bron)
{
    for (int i = 0; i < 16; i++)
        doel->v[i] = bron->v[i];
}

/* Is a groter dan of gelijk aan p = 2^255-19?
 * p in stukjes: ffed, ffff, ..., ffff, 7fff. */
static int fe_groter_gelijk_p(const fe25519 *a)
{
    if (a->v[15] != 0x7fffu)
        return a->v[15] > 0x7fffu;
    for (int i = 14; i >= 1; i--)
        if (a->v[i] != 0xffffu)
            return a->v[i] > 0xffffu;
    return a->v[0] >= 0xffedu;
}

static void fe_trek_p_af(fe25519 *a)
{
    u32 p[16];
    p[0] = 0xffedu;
    for (int i = 1; i < 15; i++)
        p[i] = 0xffffu;
    p[15] = 0x7fffu;
    int leen = 0;
    for (int i = 0; i < 16; i++) {
        int verschil = (int)a->v[i] - (int)p[i] - leen;
        if (verschil < 0) {
            verschil += 65536;
            leen = 1;
        } else {
            leen = 0;
        }
        a->v[i] = (u32)verschil;
    }
}

static void fe_normaliseer(fe25519 *a)
{
    while (fe_groter_gelijk_p(a))
        fe_trek_p_af(a);
}

static void fe_van_bytes(fe25519 *a, const u8 bytes[32])
{
    for (int i = 0; i < 16; i++)
        a->v[i] = (u32)bytes[i * 2] | ((u32)bytes[i * 2 + 1] << 8);
    a->v[15] &= 0x7fffu;   /* hoogste bit wissen, zoals RFC 7748 */
    fe_normaliseer(a);
}

static void fe_naar_bytes(const fe25519 *a, u8 bytes[32])
{
    fe25519 kopie;
    fe_kopieer(&kopie, a);
    fe_normaliseer(&kopie);
    for (int i = 0; i < 16; i++) {
        bytes[i * 2] = (u8)kopie.v[i];
        bytes[i * 2 + 1] = (u8)(kopie.v[i] >> 8);
    }
}

static void fe_optellen(fe25519 *uit, const fe25519 *a,
                        const fe25519 *b)
{
    u32 overdracht = 0;
    for (int i = 0; i < 16; i++) {
        u32 som = a->v[i] + b->v[i] + overdracht;
        uit->v[i] = som & 0xffffu;
        overdracht = som >> 16;
    }
    /* a en b zijn kleiner dan p, dus de som past altijd */
    fe_normaliseer(uit);
}

static void fe_aftrekken(fe25519 *uit, const fe25519 *a,
                         const fe25519 *b)
{
    int leen = 0;
    for (int i = 0; i < 16; i++) {
        int verschil = (int)a->v[i] - (int)b->v[i] - leen;
        if (verschil < 0) {
            verschil += 65536;
            leen = 1;
        } else {
            leen = 0;
        }
        uit->v[i] = (u32)verschil;
    }
    if (leen) {
        /* Te ver afgetrokken: p er weer bij, modulo p */
        u32 p[16];
        p[0] = 0xffedu;
        for (int i = 1; i < 15; i++)
            p[i] = 0xffffu;
        p[15] = 0x7fffu;
        u32 overdracht = 0;
        for (int i = 0; i < 16; i++) {
            u32 som = uit->v[i] + p[i] + overdracht;
            uit->v[i] = som & 0xffffu;
            overdracht = som >> 16;
        }
    }
    fe_normaliseer(uit);
}

static void fe_vermenigvuldigen(fe25519 *uit, const fe25519 *a,
                                const fe25519 *b)
{
    u64 acc[32];
    for (int i = 0; i < 32; i++)
        acc[i] = 0;
    for (int i = 0; i < 16; i++)
        for (int j = 0; j < 16; j++)
            acc[i + j] += (u64)a->v[i] * (u64)b->v[j];
    /* Overdrachten verdelen in stukjes van 16 bits */
    for (int i = 0; i < 31; i++) {
        acc[i + 1] += acc[i] >> 16;
        acc[i] &= 0xffffu;
    }
    /* Alles boven 2^256 terugvouwen: 2^256 is 38 modulo p */
    for (int i = 16; i < 32; i++) {
        acc[i - 16] += acc[i] * 38u;
        acc[i] = 0;
    }
    for (int i = 0; i < 15; i++) {
        acc[i + 1] += acc[i] >> 16;
        acc[i] &= 0xffffu;
    }
    u64 rest = acc[15] >> 16;
    acc[15] &= 0xffffu;
    while (rest) {
        acc[0] += rest * 38u;
        for (int i = 0; i < 15; i++) {
            acc[i + 1] += acc[i] >> 16;
            acc[i] &= 0xffffu;
        }
        rest = acc[15] >> 16;
        acc[15] &= 0xffffu;
    }
    for (int i = 0; i < 16; i++)
        uit->v[i] = (u32)acc[i];
    fe_normaliseer(uit);
}

static void fe_kwadraat(fe25519 *uit, const fe25519 *a)
{
    fe_vermenigvuldigen(uit, a, a);
}

/* Vermenigvuldigen met een klein getal (121665 in de ladder) */
static void fe_keer_klein(fe25519 *uit, const fe25519 *a, u32 klein)
{
    u64 overdracht = 0;
    for (int i = 0; i < 16; i++) {
        u64 waarde = (u64)a->v[i] * (u64)klein + overdracht;
        uit->v[i] = (u32)(waarde & 0xffffu);
        overdracht = waarde >> 16;
    }
    while (overdracht) {
        u64 waarde = (u64)uit->v[0] + overdracht * 38u;
        uit->v[0] = (u32)(waarde & 0xffffu);
        overdracht = waarde >> 16;
        for (int i = 1; i < 16 && overdracht; i++) {
            waarde = (u64)uit->v[i] + overdracht;
            uit->v[i] = (u32)(waarde & 0xffffu);
            overdracht = waarde >> 16;
        }
    }
    fe_normaliseer(uit);
}

/* Omgekeerde modulo p: a^(p-2), met p-2 = 2^255-21 */
static void fe_omgekeerde(fe25519 *uit, const fe25519 *a)
{
    static const u8 exponent[32] = {
        0xeb, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x7f
    };
    fe25519 resultaat;
    fe_een(&resultaat);
    for (int bit = 254; bit >= 0; bit--) {
        fe_kwadraat(&resultaat, &resultaat);
        if ((exponent[bit / 8] >> (bit % 8)) & 1)
            fe_vermenigvuldigen(&resultaat, &resultaat, a);
    }
    fe_kopieer(uit, &resultaat);
}

/* Wissel a en b als 'wissel' 1 is, zonder vertakking op
 * het geheime bit (zo hoort het bij echte sleutels). */
static void fe_wissel(fe25519 *a, fe25519 *b, int wissel)
{
    u32 masker = wissel ? 0xffffu : 0u;
    for (int i = 0; i < 16; i++) {
        u32 verschil = (a->v[i] ^ b->v[i]) & masker;
        a->v[i] ^= verschil;
        b->v[i] ^= verschil;
    }
}

/* X25519 zoals RFC 7748: geheim getal 'sleutel' en het
 * openbare punt 'punt' geven samen 32 bytes gedeeld
 * geheim. Met punt = 9 krijg je je eigen openbare deel. */
static void x25519(const u8 sleutel[32], const u8 punt[32],
                   u8 uit[32])
{
    u8 k[32];
    for (int i = 0; i < 32; i++)
        k[i] = sleutel[i];
    k[0] &= 248;    /* klemmen, zoals RFC 7748 voorschrijft */
    k[31] &= 127;
    k[31] |= 64;

    fe25519 x1, x2, z2, x3, z3;
    fe_van_bytes(&x1, punt);
    fe_een(&x2);
    fe_nul(&z2);
    fe_kopieer(&x3, &x1);
    fe_een(&z3);
    int wissel = 0;

    /* Montgomery-ladder: bit per bit langs het geheim */
    for (int bit = 254; bit >= 0; bit--) {
        int kt = (k[bit / 8] >> (bit % 8)) & 1;
        wissel ^= kt;
        fe_wissel(&x2, &x3, wissel);
        fe_wissel(&z2, &z3, wissel);
        wissel = kt;

        fe25519 a, aa, b, bb, e, c, d, da, cb, tmp;
        fe_optellen(&a, &x2, &z2);
        fe_kwadraat(&aa, &a);
        fe_aftrekken(&b, &x2, &z2);
        fe_kwadraat(&bb, &b);
        fe_aftrekken(&e, &aa, &bb);
        fe_optellen(&c, &x3, &z3);
        fe_aftrekken(&d, &x3, &z3);
        fe_vermenigvuldigen(&da, &d, &a);
        fe_vermenigvuldigen(&cb, &c, &b);
        fe_optellen(&tmp, &da, &cb);
        fe_kwadraat(&x3, &tmp);
        fe_aftrekken(&tmp, &da, &cb);
        fe_kwadraat(&tmp, &tmp);
        fe_vermenigvuldigen(&z3, &x1, &tmp);
        fe_vermenigvuldigen(&x2, &aa, &bb);
        fe_keer_klein(&tmp, &e, 121665u);
        fe_optellen(&tmp, &aa, &tmp);
        fe_vermenigvuldigen(&z2, &e, &tmp);
    }
    fe_wissel(&x2, &x3, wissel);
    fe_wissel(&z2, &z3, wissel);

    fe25519 z2_inv, resultaat;
    fe_omgekeerde(&z2_inv, &z2);
    fe_vermenigvuldigen(&resultaat, &x2, &z2_inv);
    fe_naar_bytes(&resultaat, uit);
}

/* Bekende testvector uit RFC 7748, paragraaf 5.2 */
static int x25519_zelftest(void)
{
    static const u8 sleutel[32] = {
        0xa5, 0x46, 0xe3, 0x6b, 0xf0, 0x52, 0x7c, 0x9d,
        0x3b, 0x16, 0x15, 0x4b, 0x82, 0x46, 0x5e, 0xdd,
        0x62, 0x14, 0x4c, 0x0a, 0xc1, 0xfc, 0x5a, 0x18,
        0x50, 0x6a, 0x22, 0x44, 0xba, 0x44, 0x9a, 0xc4
    };
    static const u8 punt[32] = {
        0xe6, 0xdb, 0x68, 0x67, 0x58, 0x30, 0x30, 0xdb,
        0x35, 0x94, 0xc1, 0xa4, 0x24, 0xb1, 0x5f, 0x7c,
        0x72, 0x66, 0x24, 0xec, 0x26, 0xb3, 0x35, 0x3b,
        0x10, 0xa9, 0x03, 0xa6, 0xd0, 0xab, 0x1c, 0x4c
    };
    static const u8 verwacht[32] = {
        0xc3, 0xda, 0x55, 0x37, 0x9d, 0xe9, 0xc6, 0x90,
        0x8e, 0x94, 0xea, 0x4d, 0xf2, 0x8d, 0x08, 0x4f,
        0x32, 0xec, 0xcf, 0x03, 0x49, 0x1c, 0x71, 0xf7,
        0x54, 0xb4, 0x07, 0x55, 0x77, 0xa2, 0x85, 0x52
    };
    u8 uit[32];
    x25519(sleutel, punt, uit);
    for (int i = 0; i < 32; i++)
        if (uit[i] != verwacht[i])
            return 0;
    return 1;
}

static void print_hex_kort(const u8 *bytes, int aantal)
{
    for (int i = 0; i < aantal; i++)
        print_hex2(bytes[i]);
    print("...");
}

/* Sessiesleutel afleiden uit het gedeelde geheim en de
 * twee toevalsgetallen, zoals TLS dat met een hash doet.
 * Elke richting krijgt haar eigen sleutel. */
static void handshake_sleutel(const u8 geheim[32],
                              const u8 client_toeval[32],
                              const u8 site_toeval[32],
                              const char *richting, u8 sleutel[32])
{
    u8 invoer[128];
    int pos = 0;
    const char *label = "geert-handshake-";
    while (label[pos]) {
        invoer[pos] = (u8)label[pos];
        pos++;
    }
    while (*richting)
        invoer[pos++] = (u8)*richting++;
    for (int i = 0; i < 32; i++)
        invoer[pos++] = geheim[i];
    for (int i = 0; i < 32; i++)
        invoer[pos++] = client_toeval[i];
    for (int i = 0; i < 32; i++)
        invoer[pos++] = site_toeval[i];
    sha256(invoer, pos, sleutel);
}

/* Een bericht versleutelen + bewaken (ChaCha20-Poly1305)
 * en aan de andere kant controleren + ontsleutelen.
 * Geeft de lengte van de klare tekst, of -1 als het
 * zegel niet klopt. */
static int handshake_bericht(const u8 sleutel[32],
                             const u8 nonce[12],
                             const char *tekst, char *klaar,
                             u8 cijfertekst[96], u8 zegel[16])
{
    int lengte = str_len(tekst);
    if (lengte > 95)
        lengte = 95;
    chacha20(sleutel, nonce, (const u8 *)tekst,
             cijfertekst, lengte);
    zegel_bereken_met_sleutel(sleutel, nonce, cijfertekst,
                              lengte, zegel);
    u8 controle[16];
    zegel_bereken_met_sleutel(sleutel, nonce, cijfertekst,
                              lengte, controle);
    int verschil = 0;
    for (int i = 0; i < 16; i++)
        verschil |= controle[i] ^ zegel[i];
    if (verschil != 0)
        return -1;
    u8 uit[96];
    chacha20(sleutel, nonce, cijfertekst, uit, lengte);
    for (int i = 0; i < lengte; i++)
        klaar[i] = (char)uit[i];
    klaar[lengte] = '\0';
    return lengte;
}

/* Commando 'handshake': een hele TLS-handshake naspelen
 * met Alissa als site, stap voor stap. Licht Vlaams van
 * toon, want dat vindt Geert plezant. */
static void handshake(void)
{
    static const u8 basis[32] = { 9 };
    u8 client_geheim[32], client_openbaar[32];
    u8 site_geheim[32], site_openbaar[32];
    u8 client_toeval[32], site_toeval[32];
    u8 geheim_client[32], geheim_site[32];
    u8 sleutel_heen[32], sleutel_terug[32];

    print("Internet les 9: X25519 + TLS-handshake.\n");
    print("Dag ");
    print(gebruikersnaam);
    print(", plezant dat ge er zijt! Ik speel nu\n");
    print("even de site coldmania.be, en gij zijt de\n");
    print("browser. Seffens praten we versleuteld.\n");

    /* Stap 1: ClientHello */
    toeval_bytes(client_geheim, 32);
    toeval_bytes(client_toeval, 32);
    x25519(client_geheim, basis, client_openbaar);
    print("\nStap 1, gij zegt hallo (ClientHello):\n");
    print("  'Dag site, ik wil https met X25519 en\n");
    print("   ChaCha20-Poly1305.'\n");
    print("  Uw toevalsgetal:    ");
    print_hex_kort(client_toeval, 8);
    print("\n  Uw openbare sleutel: ");
    print_hex_kort(client_openbaar, 8);
    print("\n  Uw geheime sleutel blijft bij u, die\n");
    print("  gaat nooit over de lijn.\n");

    /* Stap 2: ServerHello + certificaat */
    toeval_bytes(site_geheim, 32);
    toeval_bytes(site_toeval, 32);
    x25519(site_geheim, basis, site_openbaar);
    u8 vingerafdruk[32];
    sha256(site_openbaar, 32, vingerafdruk);
    print("\nStap 2, de site antwoordt (ServerHello):\n");
    print("  'Goeiemorgen! X25519 en ChaCha20-\n");
    print("   Poly1305, dat is goed voor mij.'\n");
    print("  Haar toevalsgetal:    ");
    print_hex_kort(site_toeval, 8);
    print("\n  Haar openbare sleutel: ");
    print_hex_kort(site_openbaar, 8);
    print("\n  Certificaat (oefening):\n");
    print("    Naam:       coldmania.be\n");
    print("    Uitgever:   Alissa Oefen-CA\n");
    print("    Vingerafdruk sleutel: ");
    print_hex_kort(vingerafdruk, 8);
    print("\n  Eerlijk: dit paspoort is een oefening.\n");
    print("  Handtekeningen controleren kan ik sinds\n");
    print("  les 10 wel (typ 'handtekening'), X.509\n");
    print("  lezen sinds les 12 ('certificaat lees')\n");
    print("  en ECDSA controleren sinds les 13 ('ecdsa').\n");

    /* Stap 3: sleutel afspreken met X25519 */
    x25519(client_geheim, site_openbaar, geheim_client);
    x25519(site_geheim, client_openbaar, geheim_site);
    int zelfde = 1;
    for (int i = 0; i < 32; i++)
        if (geheim_client[i] != geheim_site[i])
            zelfde = 0;
    print("\nStap 3, sleutel afspreken met X25519:\n");
    print("  Gij rekent met uw geheim en haar\n");
    print("  openbare sleutel. Zij doet het omgekeerde.\n");
    print("  Gedeeld geheim bij u:   ");
    print_hex_kort(geheim_client, 8);
    print("\n  Gedeeld geheim bij haar: ");
    print_hex_kort(geheim_site, 8);
    if (!zelfde) {
        print("\n  Oei, niet hetzelfde. Er ging iets mis.\n");
        return;
    }
    print("\n  Hetzelfde! En niemand die meekeek kent\n");
    print("  het, want de geheimen gingen nooit over\n");
    print("  de lijn. Dat is het knappe van X25519.\n");
    handshake_sleutel(geheim_client, client_toeval,
                      site_toeval, "heen", sleutel_heen);
    handshake_sleutel(geheim_site, client_toeval,
                      site_toeval, "terug", sleutel_terug);
    print("  Daarvan maken we met SHA-256 twee\n");
    print("  sessiesleutels, een voor elke richting.\n");

    /* Stap 4: versleuteld praten */
    u8 nonce_heen[12], nonce_terug[12];
    for (int i = 0; i < 12; i++) {
        nonce_heen[i] = 0;
        nonce_terug[i] = 0;
    }
    nonce_heen[0] = 1;
    nonce_terug[0] = 1;
    char klaar[96];
    u8 cijfertekst[96], zegel[16];
    const char *vraag = "GET / HTTP/1.1 (oefening)";
    int lengte = handshake_bericht(sleutel_heen, nonce_heen,
                                   vraag, klaar,
                                   cijfertekst, zegel);
    print("\nStap 4, nu praten we versleuteld:\n");
    print("  Gij stuurt (alleen cijfertekst te zien):\n    ");
    print_hex_kort(cijfertekst, 12);
    if (lengte < 0) {
        print("\n  Zegel klopt niet, bericht geweigerd!\n");
        return;
    }
    print("\n  De site controleert het Poly1305-zegel,\n");
    print("  ontsleutelt en leest: ");
    print(klaar);
    print("\n");
    const char *antwoord =
        "Hallo Geert, plezant dat ge er zijt!";
    lengte = handshake_bericht(sleutel_terug, nonce_terug,
                               antwoord, klaar,
                               cijfertekst, zegel);
    print("  Zij stuurt versleuteld terug:\n    ");
    print_hex_kort(cijfertekst, 12);
    if (lengte < 0) {
        print("\n  Zegel klopt niet, antwoord geweigerd!\n");
        return;
    }
    print("\n  Gij controleert het zegel, ontsleutelt\n");
    print("  en leest: ");
    print(klaar);
    print("\n");

    /* De nieuwe sleutel bewaren voor 'geheim'/'bewaak' */
    for (int i = 0; i < 32; i++)
        sessiesleutel[i] = sleutel_heen[i];
    sessiesleutel_klaar = 1;

    print(x25519_zelftest()
          ? "\nZelftest: X25519 klopt met de bekende\n"
            "testvector uit RFC 7748 (c3da5537...8552).\n"
            "Dit is dezelfde sleutelafspraak als in\n"
            "echte https, geen speelgoed meer.\n"
          : "\nZelftest: X25519 klopt NIET.\n");
    print("De sessiesleutel van deze handshake staat\n");
    print("nu klaar voor 'geheim' en 'bewaak'.\n");
    print("Eerlijk: dit was een oefening in Geert zelf.\n");
    print("De handshake echt over TCP kan sinds les 11:\n");
    print("typ 'veilig coldmania.be'. Daar controleert\n");
    print("Alissa sinds les 15 ook het certificaat en\n");
    print("CertificateVerify echt.\n");
}

/* --- Internet, les 10: handtekeningen controleren ---
 * Ed25519 (RFC 8032) is een echte digitale handtekening:
 * Alissa tekent met haar geheime sleutel, en iedereen kan
 * met alleen haar openbare sleutel controleren dat het
 * bericht echt van haar komt en niet veranderd is.
 * Zo controleert een browser ook het certificaat van een
 * site: de vertrouwde uitgever tekent de naam en de
 * openbare sleutel van de site, en de browser controleert
 * die handtekening met de sleutel van de uitgever die hij
 * al kent.
 * Eerlijk: Ed25519 zelf is echt en wordt hieronder tegen
 * de testvector uit RFC 8032 gecontroleerd. Maar echte
 * site-certificaten gebruiken meestal ECDSA of RSA in
 * X.509-formaat; dat lezen kan Geert sinds les 12, en
 * de handshake gaat sinds les 11 echt over TCP.
 * Ed25519 heeft SHA-512 nodig, dus die leren we eerst. */

static u64 rotr64(u64 x, int n)
{
    return (x >> n) | (x << (64 - n));
}

static const u64 sha512_k[80] = {
    0x428a2f98d728ae22ULL, 0x7137449123ef65cdULL,
    0xb5c0fbcfec4d3b2fULL, 0xe9b5dba58189dbbcULL,
    0x3956c25bf348b538ULL, 0x59f111f1b605d019ULL,
    0x923f82a4af194f9bULL, 0xab1c5ed5da6d8118ULL,
    0xd807aa98a3030242ULL, 0x12835b0145706fbeULL,
    0x243185be4ee4b28cULL, 0x550c7dc3d5ffb4e2ULL,
    0x72be5d74f27b896fULL, 0x80deb1fe3b1696b1ULL,
    0x9bdc06a725c71235ULL, 0xc19bf174cf692694ULL,
    0xe49b69c19ef14ad2ULL, 0xefbe4786384f25e3ULL,
    0x0fc19dc68b8cd5b5ULL, 0x240ca1cc77ac9c65ULL,
    0x2de92c6f592b0275ULL, 0x4a7484aa6ea6e483ULL,
    0x5cb0a9dcbd41fbd4ULL, 0x76f988da831153b5ULL,
    0x983e5152ee66dfabULL, 0xa831c66d2db43210ULL,
    0xb00327c898fb213fULL, 0xbf597fc7beef0ee4ULL,
    0xc6e00bf33da88fc2ULL, 0xd5a79147930aa725ULL,
    0x06ca6351e003826fULL, 0x142929670a0e6e70ULL,
    0x27b70a8546d22ffcULL, 0x2e1b21385c26c926ULL,
    0x4d2c6dfc5ac42aedULL, 0x53380d139d95b3dfULL,
    0x650a73548baf63deULL, 0x766a0abb3c77b2a8ULL,
    0x81c2c92e47edaee6ULL, 0x92722c851482353bULL,
    0xa2bfe8a14cf10364ULL, 0xa81a664bbc423001ULL,
    0xc24b8b70d0f89791ULL, 0xc76c51a30654be30ULL,
    0xd192e819d6ef5218ULL, 0xd69906245565a910ULL,
    0xf40e35855771202aULL, 0x106aa07032bbd1b8ULL,
    0x19a4c116b8d2d0c8ULL, 0x1e376c085141ab53ULL,
    0x2748774cdf8eeb99ULL, 0x34b0bcb5e19b48a8ULL,
    0x391c0cb3c5c95a63ULL, 0x4ed8aa4ae3418acbULL,
    0x5b9cca4f7763e373ULL, 0x682e6ff3d6b2b8a3ULL,
    0x748f82ee5defb2fcULL, 0x78a5636f43172f60ULL,
    0x84c87814a1f0ab72ULL, 0x8cc702081a6439ecULL,
    0x90befffa23631e28ULL, 0xa4506cebde82bde9ULL,
    0xbef9a3f7b2c67915ULL, 0xc67178f2e372532bULL,
    0xca273eceea26619cULL, 0xd186b8c721c0c207ULL,
    0xeada7dd6cde0eb1eULL, 0xf57d4f7fee6ed178ULL,
    0x06f067aa72176fbaULL, 0x0a637dc5a2c898a6ULL,
    0x113f9804bef90daeULL, 0x1b710b35131c471bULL,
    0x28db77f523047d84ULL, 0x32caab7b40c72493ULL,
    0x3c9ebe0a15c9bebcULL, 0x431d67c49c100d4cULL,
    0x4cc5d4becb3e42b6ULL, 0x597f299cfc657e2aULL,
    0x5fcb6fab3ad6faecULL, 0x6c44198c4a475817ULL
};

static void sha512_blok(u64 staat[8], const u8 blok[128])
{
    u64 w[80];
    for (int i = 0; i < 16; i++) {
        w[i] = 0;
        for (int j = 0; j < 8; j++)
            w[i] = (w[i] << 8) | blok[i * 8 + j];
    }
    for (int i = 16; i < 80; i++) {
        u64 s0 = rotr64(w[i - 15], 1) ^ rotr64(w[i - 15], 8) ^
                 (w[i - 15] >> 7);
        u64 s1 = rotr64(w[i - 2], 19) ^ rotr64(w[i - 2], 61) ^
                 (w[i - 2] >> 6);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    u64 a = staat[0], b = staat[1], c = staat[2], d = staat[3];
    u64 e = staat[4], f = staat[5], g = staat[6], h = staat[7];
    for (int i = 0; i < 80; i++) {
        u64 s1 = rotr64(e, 14) ^ rotr64(e, 18) ^ rotr64(e, 41);
        u64 kies = (e & f) ^ (~e & g);
        u64 t1 = h + s1 + kies + sha512_k[i] + w[i];
        u64 s0 = rotr64(a, 28) ^ rotr64(a, 34) ^ rotr64(a, 39);
        u64 meerderheid = (a & b) ^ (a & c) ^ (b & c);
        u64 t2 = s0 + meerderheid;
        h = g; g = f; f = e; e = d + t1;
        d = c; c = b; b = a; a = t1 + t2;
    }
    staat[0] += a; staat[1] += b; staat[2] += c; staat[3] += d;
    staat[4] += e; staat[5] += f; staat[6] += g; staat[7] += h;
}

static void sha512(const u8 *data, int lengte, u8 uit[64])
{
    u64 staat[8] = {
        0x6a09e667f3bcc908ULL, 0xbb67ae8584caa73bULL,
        0x3c6ef372fe94f82bULL, 0xa54ff53a5f1d36f1ULL,
        0x510e527fade682d1ULL, 0x9b05688c2b3e6c1fULL,
        0x1f83d9abfb41bd6bULL, 0x5be0cd19137e2179ULL
    };
    int offset = 0;
    while (offset + 128 <= lengte) {
        sha512_blok(staat, data + offset);
        offset += 128;
    }
    u8 staart[256];
    int rest = lengte - offset;
    for (int i = 0; i < 256; i++)
        staart[i] = 0;
    for (int i = 0; i < rest; i++)
        staart[i] = data[offset + i];
    staart[rest] = 0x80;
    int staart_lengte = rest < 112 ? 128 : 256;
    u64 bits = (u64)lengte * 8;
    for (int i = 0; i < 8; i++)
        staart[staart_lengte - 1 - i] = (u8)(bits >> (i * 8));
    sha512_blok(staat, staart);
    if (staart_lengte == 256)
        sha512_blok(staat, staart + 128);
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            uit[i * 8 + j] = (u8)(staat[i] >> (56 - j * 8));
}

/* Rekenen modulo L, de orde van de Ed25519-kromme:
 * L = 2^252 + 27742317777372353535851937790883648493.
 * Getallen zijn 32 bytes, kleinste byte eerst. */
static const u8 ed_l[32] = {
    0xed, 0xd3, 0xf5, 0x5c, 0x1a, 0x63, 0x12, 0x58,
    0xd6, 0x9c, 0xf7, 0xa2, 0xde, 0xf9, 0xde, 0x14,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0x10
};

static int sc_groter_gelijk_l(const u8 a[32])
{
    for (int i = 31; i >= 0; i--)
        if (a[i] != ed_l[i])
            return a[i] > ed_l[i];
    return 1;
}

static void sc_trek_l_af(u8 a[32])
{
    int leen = 0;
    for (int i = 0; i < 32; i++) {
        int verschil = (int)a[i] - (int)ed_l[i] - leen;
        if (verschil < 0) {
            verschil += 256;
            leen = 1;
        } else {
            leen = 0;
        }
        a[i] = (u8)verschil;
    }
}

/* Een hash van 64 bytes terugbrengen tot een getal
 * kleiner dan L, bit per bit (zoals RFC 8032 vraagt). */
static void sc_reduceer64(const u8 invoer[64], u8 uit[32])
{
    for (int i = 0; i < 32; i++)
        uit[i] = 0;
    for (int bit = 511; bit >= 0; bit--) {
        int overdracht = 0;
        for (int i = 0; i < 32; i++) {
            int nieuwe = uit[i] >> 7;
            uit[i] = (u8)((uit[i] << 1) | overdracht);
            overdracht = nieuwe;
        }
        uit[0] |= (u8)((invoer[bit / 8] >> (bit % 8)) & 1);
        if (sc_groter_gelijk_l(uit))
            sc_trek_l_af(uit);
    }
}

static void sc_vermenigvuldig_mod(const u8 a[32],
                                  const u8 b[32], u8 uit[32])
{
    u32 acc[64];
    u8 product[64];
    for (int i = 0; i < 64; i++)
        acc[i] = 0;
    for (int i = 0; i < 32; i++)
        for (int j = 0; j < 32; j++)
            acc[i + j] += (u32)a[i] * (u32)b[j];
    for (int i = 0; i < 63; i++) {
        acc[i + 1] += acc[i] >> 8;
        product[i] = (u8)acc[i];
    }
    product[63] = (u8)acc[63];
    sc_reduceer64(product, uit);
}

static void sc_optellen_mod(const u8 a[32], const u8 b[32],
                            u8 uit[32])
{
    int overdracht = 0;
    for (int i = 0; i < 32; i++) {
        int som = (int)a[i] + (int)b[i] + overdracht;
        uit[i] = (u8)som;
        overdracht = som >> 8;
    }
    if (sc_groter_gelijk_l(uit))
        sc_trek_l_af(uit);
}

/* Punten op de Ed25519-kromme -x^2 + y^2 = 1 + d*x^2*y^2,
 * in uitgebreide coordinaten (X, Y, Z, T) met x = X/Z,
 * y = Y/Z en T = X*Y/Z. Zo hoeft optellen geen dure
 * omgekeerde te berekenen; die is alleen nodig om een
 * punt als 32 bytes te schrijven. Het veldwerk modulo
 * 2^255-19 kennen we al van X25519 (les 9). */
typedef struct { fe25519 x, y, z, t; } ed_punt;

static int fe_gelijk(const fe25519 *a, const fe25519 *b)
{
    fe25519 ka, kb;
    fe_kopieer(&ka, a);
    fe_kopieer(&kb, b);
    fe_normaliseer(&ka);
    fe_normaliseer(&kb);
    for (int i = 0; i < 16; i++)
        if (ka.v[i] != kb.v[i])
            return 0;
    return 1;
}

static int fe_is_nul(const fe25519 *a)
{
    fe25519 nul;
    fe_nul(&nul);
    return fe_gelijk(a, &nul);
}

static void fe_macht(fe25519 *uit, const fe25519 *a,
                     const u8 exponent[32])
{
    fe25519 resultaat;
    fe_een(&resultaat);
    for (int bit = 255; bit >= 0; bit--) {
        fe_kwadraat(&resultaat, &resultaat);
        if ((exponent[bit / 8] >> (bit % 8)) & 1)
            fe_vermenigvuldigen(&resultaat, &resultaat, a);
    }
    fe_kopieer(uit, &resultaat);
}

/* d = -121665/121666 modulo 2^255-19 */
static void ed_d(fe25519 *d)
{
    static const u8 bytes[32] = {
        0xa3, 0x78, 0x59, 0x13, 0xca, 0x4d, 0xeb, 0x75,
        0xab, 0xd8, 0x41, 0x41, 0x4d, 0x0a, 0x70, 0x00,
        0x98, 0xe8, 0x79, 0x77, 0x79, 0x40, 0xc7, 0x8c,
        0x73, 0xfe, 0x6f, 0x2b, 0xee, 0x6c, 0x03, 0x52
    };
    fe_van_bytes(d, bytes);
}

static void ed_identiteit(ed_punt *punt)
{
    fe_nul(&punt->x);
    fe_een(&punt->y);
    fe_een(&punt->z);
    fe_nul(&punt->t);
}

/* Twee punten optellen (formules van Hisil e.a.).
 * Werkt ook als beide punten hetzelfde zijn, dus
 * verdubbelen is gewoon een punt bij zichzelf tellen. */
static void ed_optellen(ed_punt *uit, const ed_punt *p,
                        const ed_punt *q)
{
    fe25519 d, a, b, c, dd, e, f, g, h, tmp;
    ed_d(&d);
    fe_aftrekken(&tmp, &p->y, &p->x);
    fe_aftrekken(&a, &q->y, &q->x);
    fe_vermenigvuldigen(&a, &tmp, &a);
    fe_optellen(&tmp, &p->y, &p->x);
    fe_optellen(&b, &q->y, &q->x);
    fe_vermenigvuldigen(&b, &tmp, &b);
    fe_vermenigvuldigen(&tmp, &p->t, &q->t);
    fe_vermenigvuldigen(&tmp, &tmp, &d);
    fe_optellen(&c, &tmp, &tmp);          /* 2*d*T1*T2 */
    fe_vermenigvuldigen(&tmp, &p->z, &q->z);
    fe_optellen(&dd, &tmp, &tmp);         /* 2*Z1*Z2 */
    fe_aftrekken(&e, &b, &a);
    fe_aftrekken(&f, &dd, &c);
    fe_optellen(&g, &dd, &c);
    fe_optellen(&h, &b, &a);
    fe_vermenigvuldigen(&uit->x, &e, &f);
    fe_vermenigvuldigen(&uit->y, &g, &h);
    fe_vermenigvuldigen(&uit->t, &e, &h);
    fe_vermenigvuldigen(&uit->z, &f, &g);
}

/* Een punt als 32 bytes schrijven: de y-coordinaat,
 * met in het hoogste bit het teken van x. */
static void ed_naar_bytes(const ed_punt *punt, u8 bytes[32])
{
    fe25519 z_inv, x, y;
    fe_omgekeerde(&z_inv, &punt->z);
    fe_vermenigvuldigen(&x, &punt->x, &z_inv);
    fe_vermenigvuldigen(&y, &punt->y, &z_inv);
    fe_normaliseer(&x);
    fe_naar_bytes(&y, bytes);
    if (x.v[0] & 1)
        bytes[31] |= 0x80;
}

/* 32 bytes teruglezen als punt. Geeft 0 als de bytes
 * geen punt op de kromme zijn. */
static int ed_van_bytes(ed_punt *punt, const u8 bytes[32])
{
    /* x^2 = (y^2 - 1) / (d*y^2 + 1); de wortel trekken
     * we met de macht (p+3)/8, en als dat het tegengestelde
     * geeft, vermenigvuldigen we met sqrt(-1). */
    static const u8 macht[32] = {
        0xfe, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x0f
    };
    static const u8 sqrt_min1[32] = {
        0xb0, 0xa0, 0x0e, 0x4a, 0x27, 0x1b, 0xee, 0xc4,
        0x78, 0xe4, 0x2f, 0xad, 0x06, 0x18, 0x43, 0x2f,
        0xa7, 0xd7, 0xfb, 0x3d, 0x99, 0x00, 0x4d, 0x2b,
        0x0b, 0xdf, 0xc1, 0x4f, 0x80, 0x24, 0x83, 0x2b
    };
    int teken = (bytes[31] >> 7) & 1;
    fe25519 y, d, yy, u, v, v_inv, verhouding, x, x2, tmp;
    fe_van_bytes(&y, bytes);
    ed_d(&d);
    fe_kwadraat(&yy, &y);
    fe_een(&tmp);
    fe_aftrekken(&u, &yy, &tmp);
    fe_vermenigvuldigen(&v, &d, &yy);
    fe_optellen(&v, &v, &tmp);
    fe_omgekeerde(&v_inv, &v);
    fe_vermenigvuldigen(&verhouding, &u, &v_inv);
    fe_macht(&x, &verhouding, macht);
    fe_kwadraat(&x2, &x);
    if (!fe_gelijk(&x2, &verhouding)) {
        fe25519 i;
        fe_van_bytes(&i, sqrt_min1);
        fe_vermenigvuldigen(&x, &x, &i);
        fe_kwadraat(&x2, &x);
        if (!fe_gelijk(&x2, &verhouding))
            return 0;
    }
    if (fe_is_nul(&x) && teken)
        return 0;
    fe_normaliseer(&x);
    if ((int)(x.v[0] & 1) != teken) {
        fe25519 nul;
        fe_nul(&nul);
        fe_aftrekken(&x, &nul, &x);
    }
    fe_kopieer(&punt->x, &x);
    fe_kopieer(&punt->y, &y);
    fe_een(&punt->z);
    fe_vermenigvuldigen(&punt->t, &x, &y);
    return 1;
}

/* Het basispunt B van Ed25519, als bytes geschreven */
static void ed_basis(ed_punt *punt)
{
    u8 bytes[32];
    bytes[0] = 0x58;
    for (int i = 1; i < 32; i++)
        bytes[i] = 0x66;
    ed_van_bytes(punt, bytes);
}

/* Een punt vermenigvuldigen met een getal van 32 bytes:
 * bit per bit verdubbelen en optellen. */
static void ed_scalair_mul(ed_punt *uit, const u8 getal[32],
                           const ed_punt *punt)
{
    ed_punt resultaat;
    ed_identiteit(&resultaat);
    for (int bit = 255; bit >= 0; bit--) {
        ed_optellen(&resultaat, &resultaat, &resultaat);
        if ((getal[bit / 8] >> (bit % 8)) & 1)
            ed_optellen(&resultaat, &resultaat, punt);
    }
    *uit = resultaat;
}

static int ed_punten_gelijk(const ed_punt *p, const ed_punt *q)
{
    fe25519 links, rechts;
    fe_vermenigvuldigen(&links, &p->x, &q->z);
    fe_vermenigvuldigen(&rechts, &q->x, &p->z);
    if (!fe_gelijk(&links, &rechts))
        return 0;
    fe_vermenigvuldigen(&links, &p->y, &q->z);
    fe_vermenigvuldigen(&rechts, &q->y, &p->z);
    return fe_gelijk(&links, &rechts);
}

/* Tekenen zoals RFC 8032: uit de geheime sleutel (32
 * bytes toeval) komen met SHA-512 een geheim getal a en
 * een voorvoegsel. De openbare sleutel is A = a*B.
 * r komt uit het voorvoegsel en het bericht, R = r*B,
 * k is de hash van R, A en het bericht, en
 * S = r + k*a modulo L. De handtekening is R gevolgd
 * door S, samen 64 bytes. */
static void ed25519_teken(const u8 geheim[32],
                          const u8 *bericht, int lengte,
                          u8 openbaar[32],
                          u8 handtekening[64])
{
    if (lengte > 96)
        lengte = 96;
    u8 hash[64], a[32], invoer[160], r[32], k[32];
    sha512(geheim, 32, hash);
    for (int i = 0; i < 32; i++)
        a[i] = hash[i];
    a[0] &= 248;
    a[31] &= 63;
    a[31] |= 64;
    ed_punt basis, punt;
    ed_basis(&basis);
    ed_scalair_mul(&punt, a, &basis);
    ed_naar_bytes(&punt, openbaar);

    for (int i = 0; i < 32; i++)
        invoer[i] = hash[32 + i];
    for (int i = 0; i < lengte; i++)
        invoer[32 + i] = bericht[i];
    sha512(invoer, 32 + lengte, hash);
    sc_reduceer64(hash, r);
    ed_scalair_mul(&punt, r, &basis);
    ed_naar_bytes(&punt, handtekening);

    for (int i = 0; i < 32; i++) {
        invoer[i] = handtekening[i];
        invoer[32 + i] = openbaar[i];
    }
    for (int i = 0; i < lengte; i++)
        invoer[64 + i] = bericht[i];
    sha512(invoer, 64 + lengte, hash);
    sc_reduceer64(hash, k);
    u8 product[32], s[32];
    sc_vermenigvuldig_mod(k, a, product);
    sc_optellen_mod(r, product, s);
    for (int i = 0; i < 32; i++)
        handtekening[32 + i] = s[i];
}

/* Controleren: klopt [S]B = R + [k]A, met k de hash van
 * R, de openbare sleutel en het bericht? Alleen wie het
 * geheime getal a kent, kan een S maken die klopt. */
static int ed25519_controleer(const u8 openbaar[32],
                              const u8 *bericht, int lengte,
                              const u8 handtekening[64])
{
    if (lengte > 96)
        lengte = 96;
    if (sc_groter_gelijk_l(handtekening + 32))
        return 0;
    ed_punt a_punt, r_punt, basis, links, rechts, tmp_punt;
    if (!ed_van_bytes(&a_punt, openbaar))
        return 0;
    if (!ed_van_bytes(&r_punt, handtekening))
        return 0;
    u8 invoer[160], hash[64], k[32];
    for (int i = 0; i < 32; i++) {
        invoer[i] = handtekening[i];
        invoer[32 + i] = openbaar[i];
    }
    for (int i = 0; i < lengte; i++)
        invoer[64 + i] = bericht[i];
    sha512(invoer, 64 + lengte, hash);
    sc_reduceer64(hash, k);
    ed_basis(&basis);
    ed_scalair_mul(&links, handtekening + 32, &basis);
    ed_scalair_mul(&tmp_punt, k, &a_punt);
    ed_optellen(&rechts, &r_punt, &tmp_punt);
    return ed_punten_gelijk(&links, &rechts);
}

/* Zelftest tegen test 1 uit RFC 8032, paragraaf 7.1:
 * leeg bericht, bekende sleutel en handtekening. */
static int ed25519_zelftest(void)
{
    static const u8 geheim[32] = {
        0x9d, 0x61, 0xb1, 0x9d, 0xef, 0xfd, 0x5a, 0x60,
        0xba, 0x84, 0x4a, 0xf4, 0x92, 0xec, 0x2c, 0xc4,
        0x44, 0x49, 0xc5, 0x69, 0x7b, 0x32, 0x69, 0x19,
        0x70, 0x3b, 0xac, 0x03, 0x1c, 0xae, 0x7f, 0x60
    };
    static const u8 verwacht_openbaar[32] = {
        0xd7, 0x5a, 0x98, 0x01, 0x82, 0xb1, 0x0a, 0xb7,
        0xd5, 0x4b, 0xfe, 0xd3, 0xc9, 0x64, 0x07, 0x3a,
        0x0e, 0xe1, 0x72, 0xf3, 0xda, 0xa6, 0x23, 0x25,
        0xaf, 0x02, 0x1a, 0x68, 0xf7, 0x07, 0x51, 0x1a
    };
    static const u8 verwacht_handtekening[64] = {
        0xe5, 0x56, 0x43, 0x00, 0xc3, 0x60, 0xac, 0x72,
        0x90, 0x86, 0xe2, 0xcc, 0x80, 0x6e, 0x82, 0x8a,
        0x84, 0x87, 0x7f, 0x1e, 0xb8, 0xe5, 0xd9, 0x74,
        0xd8, 0x73, 0xe0, 0x65, 0x22, 0x49, 0x01, 0x55,
        0x5f, 0xb8, 0x82, 0x15, 0x90, 0xa3, 0x3b, 0xac,
        0xc6, 0x1e, 0x39, 0x70, 0x1c, 0xf9, 0xb4, 0x6b,
        0xd2, 0x5b, 0xf5, 0xf0, 0x59, 0x5b, 0xbe, 0x24,
        0x65, 0x51, 0x41, 0x43, 0x8e, 0x7a, 0x10, 0x0b
    };
    u8 openbaar[32], handtekening[64];
    ed25519_teken(geheim, (const u8 *)"", 0,
                  openbaar, handtekening);
    for (int i = 0; i < 32; i++)
        if (openbaar[i] != verwacht_openbaar[i])
            return 0;
    for (int i = 0; i < 64; i++)
        if (handtekening[i] != verwacht_handtekening[i])
            return 0;
    if (!ed25519_controleer(openbaar, (const u8 *)"", 0,
                            handtekening))
        return 0;
    handtekening[40] ^= 1;   /* knoeien moet geweigerd worden */
    return !ed25519_controleer(openbaar, (const u8 *)"", 0,
                               handtekening);
}

/* Commando 'handtekening <tekst>': Alissa tekent een
 * bericht met Ed25519 en controleert het daarna, ook
 * na knoeien. Licht Vlaams van toon, zoals Geert wil. */
static void handtekening(const char *arg)
{
    const char *bericht = arg[0] ? arg :
        "Hallo Geert, ik ben Alissa!";
    int lengte = str_len(bericht);
    u8 geheim[32], openbaar[32], teken[64];
    toeval_bytes(geheim, 32);
    ed25519_teken(geheim, (const u8 *)bericht, lengte,
                  openbaar, teken);

    print("Internet les 10: handtekeningen (Ed25519).\n");
    print("Dag ");
    print(gebruikersnaam);
    print(", plezant dat ge er zijt! Ik teken\n");
    print("nu een bericht met mijn geheime sleutel.\n");
    print("Bericht: ");
    print(bericht);
    print("\nMijn openbare sleutel: ");
    print_hex_kort(openbaar, 8);
    print("\nHandtekening (64 bytes): ");
    print_hex_kort(teken, 8);
    print("\nControle met alleen mijn openbare sleutel: ");
    print(ed25519_controleer(openbaar,
                             (const u8 *)bericht, lengte,
                             teken)
          ? "klopt!\nEcht van Alissa, en niet veranderd.\n"
          : "klopt NIET. Oei, er ging iets mis.\n");

    char geknoeid[96];
    for (int i = 0; i < lengte && i < 95; i++)
        geknoeid[i] = bericht[i];
    geknoeid[lengte < 95 ? lengte : 95] = '\0';
    geknoeid[0] = geknoeid[0] == 'X' ? 'Y' : 'X';
    print("Nu verander ik stiekem een letter en\n");
    print("controleer ik opnieuw: ");
    print(ed25519_controleer(openbaar,
                             (const u8 *)geknoeid,
                             str_len(geknoeid), teken)
          ? "klopt?! Dat mag niet kunnen.\n"
          : "geweigerd!\nZo hoort het: knoeien valt meteen op.\n");

    print("Zo werkt een certificaat ook: de uitgever\n");
    print("tekent de naam en de openbare sleutel van\n");
    print("de site. De browser kent de uitgever al en\n");
    print("controleert de handtekening. Klopt ze niet,\n");
    print("dan waarschuwt hij je en stopt hij.\n");
    print(ed25519_zelftest()
          ? "Zelftest: Ed25519 klopt met de testvector\n"
            "uit RFC 8032 (d75a9801...f707511a).\n"
          : "Zelftest: Ed25519 klopt NIET.\n");
    print("Eerlijk: dit algoritme is echt, maar site-\n");
    print("certificaten gebruiken meestal ECDSA of RSA\n");
    print("in X.509-formaat. Dat lezen kan sinds les 12\n");
    print("en ECDSA controleren sinds les 13 ('ecdsa');\n");
    print("de handshake over TCP kan sinds les 11,\n");
    print("seffens zijn we er.\n");
}

/* --- Internet, les 11: TLS-handshake echt over TCP ---
 * Nu gaat de handshake van les 9 echt over de lijn:
 *  - ClientHello met een X25519 key share (les 9),
 *    ServerHello terug van de server;
 *  - sleutels afleiden met HKDF (HMAC-SHA256), zoals
 *    TLS 1.3 dat doet: handshake-sleutels, daarna
 *    applicatie-sleutels, elk met eigen sleutel en IV;
 *  - het Finished-bericht van de server controleren
 *    (bewijs dat hij dezelfde sleutels heeft);
 *  - daarna een HTTP-verzoek versleuteld sturen en het
 *    antwoord versleuteld ontvangen, met
 *    ChaCha20-Poly1305 (les 7 en 8) en een volgnummer
 *    in de nonce, zoals echte TLS-records.
 * Eerlijk: het certificaat van de site controleren kan
 * Geert nog niet (ECDSA/RSA-handtekening en keten
 * controleren zijn volgende lessen; X.509 lezen kan
 * sinds les 12). Versleuteld praten
 * lukt dus wel, maar dat de site echt is wie hij zegt,
 * is nog niet bewezen. Een echte site zoals
 * coldmania.be stuurt een certificaat mee; dan stopt
 * Alissa eerlijk in plaats van te doen alsof het klopt.
 * Getest tegen een lokale test-peer die dezelfde
 * TLS 1.3-achtige handshake doet zonder certificaat. */

static void hmac_sha256(const u8 *sleutel, int sleutel_lengte,
                        const u8 *data, int data_lengte,
                        u8 uit[32])
{
    u8 blok[64];
    u8 binnen[64 + 512];
    u8 hash_binnen[32];
    for (int i = 0; i < 64; i++)
        blok[i] = 0;
    if (sleutel_lengte > 64) {
        sha256(sleutel, sleutel_lengte, blok);
    } else {
        for (int i = 0; i < sleutel_lengte; i++)
            blok[i] = sleutel[i];
    }
    if (data_lengte > 512)
        data_lengte = 512;
    for (int i = 0; i < 64; i++)
        binnen[i] = (u8)(blok[i] ^ 0x36);
    for (int i = 0; i < data_lengte; i++)
        binnen[64 + i] = data[i];
    sha256(binnen, 64 + data_lengte, hash_binnen);
    for (int i = 0; i < 64; i++)
        binnen[i] = (u8)(blok[i] ^ 0x5c);
    for (int i = 0; i < 32; i++)
        binnen[64 + i] = hash_binnen[i];
    sha256(binnen, 64 + 32, uit);
}

/* HKDF-Extract: zout en invoer mengen tot een geheim */
static void hkdf_extract(const u8 zout[32], const u8 invoer[32],
                         u8 uit[32])
{
    hmac_sha256(zout, 32, invoer, 32, uit);
}

/* HKDF-Expand-Label zoals TLS 1.3: label krijgt "tls13 "
 * ervoor, context is meestal een transcript-hash. */
static void hkdf_expand_label(const u8 geheim[32],
                              const char *label,
                              const u8 *context, int context_lengte,
                              u8 *uit, int uit_lengte)
{
    u8 info[160];
    int pos = 0;
    zet16be(info, (u16)uit_lengte);
    pos = 2;
    int label_lengte = 6 + str_len(label);   /* "tls13 " + label */
    info[pos++] = (u8)label_lengte;
    const char *voor = "tls13 ";
    for (int i = 0; i < 6; i++)
        info[pos++] = (u8)voor[i];
    while (*label)
        info[pos++] = (u8)*label++;
    info[pos++] = (u8)context_lengte;
    for (int i = 0; i < context_lengte; i++)
        info[pos++] = context[i];
    /* Een HKDF-blok van 32 bytes is genoeg voor onze
     * sleutels (32), IV's (12) en Finished (32). */
    info[pos++] = 1;
    u8 blok[32];
    hmac_sha256(geheim, 32, info, pos, blok);
    for (int i = 0; i < uit_lengte; i++)
        uit[i] = blok[i];
}

/* Derive-Secret: geheim + label + transcript-hash */
static void derive_secret(const u8 geheim[32], const char *label,
                          const u8 transcript_hash[32], u8 uit[32])
{
    hkdf_expand_label(geheim, label, transcript_hash, 32, uit, 32);
}

/* --- AEAD voor TLS-records: ChaCha20-Poly1305 met de
 * record-kop als openlijke data (AAD) en het volgnummer
 * in de nonce, zoals RFC 8446 voorschrijft. --- */
#define TLS_MAX_RECORD 4096
static u8 tls_mac_data[TLS_MAX_RECORD + 64];

static void tls_nonce(const u8 iv[12], u32 volgnummer,
                      u8 nonce[12])
{
    for (int i = 0; i < 12; i++)
        nonce[i] = iv[i];
    for (int i = 0; i < 4; i++)
        nonce[11 - i] ^= (u8)(volgnummer >> (8 * i));
}

static void tls_aead_zegel(const u8 sleutel[32],
                           const u8 nonce[12],
                           const u8 *aad, int aad_lengte,
                           const u8 *cijfertekst, int lengte,
                           u8 zegel[16])
{
    u8 blok[64];
    chacha20_blok(sleutel, nonce, 0, blok);
    int pos = 0;
    for (int i = 0; i < aad_lengte; i++)
        tls_mac_data[pos++] = aad[i];
    while (pos % 16 != 0)
        tls_mac_data[pos++] = 0;
    for (int i = 0; i < lengte; i++)
        tls_mac_data[pos++] = cijfertekst[i];
    while (pos % 16 != 0)
        tls_mac_data[pos++] = 0;
    bewaar32_le(tls_mac_data + pos, (u32)aad_lengte);
    pos += 4;
    bewaar32_le(tls_mac_data + pos, 0);
    pos += 4;
    bewaar32_le(tls_mac_data + pos, (u32)lengte);
    pos += 4;
    bewaar32_le(tls_mac_data + pos, 0);
    pos += 4;
    poly1305(blok, tls_mac_data, pos, zegel);
}

/* Versleutel een record; uit krijgt cijfertekst + zegel.
 * Geeft de totale lengte (lengte + 16). */
static int tls_aead_versleutel(const u8 sleutel[32],
                               const u8 iv[12], u32 volgnummer,
                               const u8 kop[5],
                               const u8 *klaar, int lengte,
                               u8 *uit)
{
    u8 nonce[12];
    tls_nonce(iv, volgnummer, nonce);
    chacha20(sleutel, nonce, klaar, uit, lengte);
    tls_aead_zegel(sleutel, nonce, kop, 5, uit, lengte,
                   uit + lengte);
    return lengte + 16;
}

/* Ontsleutel een record; geeft de lengte van de klare
 * tekst, of -1 als het zegel niet klopt (geknoeid). */
static int tls_aead_ontsleutel(const u8 sleutel[32],
                               const u8 iv[12], u32 volgnummer,
                               const u8 kop[5],
                               const u8 *cijfertekst, int lengte,
                               u8 *klaar)
{
    if (lengte < 16)
        return -1;
    int klaar_lengte = lengte - 16;
    u8 nonce[12];
    tls_nonce(iv, volgnummer, nonce);
    u8 zegel[16];
    tls_aead_zegel(sleutel, nonce, kop, 5, cijfertekst,
                   klaar_lengte, zegel);
    int verschil = 0;
    for (int i = 0; i < 16; i++)
        verschil |= zegel[i] ^ cijfertekst[klaar_lengte + i];
    if (verschil != 0)
        return -1;
    chacha20(sleutel, nonce, cijfertekst, klaar, klaar_lengte);
    return klaar_lengte;
}

/* --- TLS-records over de TCP-verbinding van les 4 ---
 * Ontvangen bytes komen in http_antwoord terecht (de
 * TCP-laag verzamelt ze daar); tls_pos is hoever wij
 * al gelezen hebben in die stroom. */
static int tls_pos;
static u8 tls_record[TLS_MAX_RECORD + 32];
static u8 tls_payload[TLS_MAX_RECORD];
static u8 tls_klaar[TLS_MAX_RECORD];

static int tcp_stuur_bytes(const u8 *data, int lengte)
{
    int pos = 0;
    while (pos < lengte) {
        int stuk = lengte - pos;
        if (stuk > 1200)
            stuk = 1200;
        if (!tcp_stuur(TCP_PSH | TCP_ACK,
                       (const char *)(data + pos), stuk, 0))
            return 0;
        tcp_seq += (u32)stuk;
        pos += stuk;
    }
    return 1;
}

static int tls_wacht_bytes(int nodig, int timeout_ms)
{
    int gewacht = 0;
    while (http_lengte - tls_pos < nodig) {
        if (tcp_reset || tcp_server_gesloten)
            return 0;
        if (gewacht >= timeout_ms)
            return 0;
        /* Stroom opschuiven als de buffer bijna vol is */
        if (tls_pos > 0 && http_lengte > HTTP_MAX - 2048) {
            int rest = http_lengte - tls_pos;
            for (int i = 0; i < rest; i++)
                http_antwoord[i] = http_antwoord[tls_pos + i];
            http_lengte = rest;
            http_antwoord[http_lengte] = '\0';
            tls_pos = 0;
        }
        rtl_wacht(net_io, 250, tcp_verwerk);
        gewacht += 250;
    }
    return 1;
}

/* Een TLS-record lezen. Geeft de payload-lengte, of -1
 * bij timeout/sluiting, -2 als het record te groot is. */
static int tls_lees_record(u8 *type_uit, u8 kop_uit[5],
                           int timeout_ms)
{
    if (!tls_wacht_bytes(5, timeout_ms))
        return -1;
    const u8 *stroom = (const u8 *)http_antwoord + tls_pos;
    for (int i = 0; i < 5; i++)
        kop_uit[i] = stroom[i];
    *type_uit = stroom[0];
    int lengte = lees16be(stroom + 3);
    if (lengte > TLS_MAX_RECORD)
        return -2;
    if (!tls_wacht_bytes(5 + lengte, timeout_ms))
        return -1;
    stroom = (const u8 *)http_antwoord + tls_pos;
    for (int i = 0; i < lengte; i++)
        tls_payload[i] = stroom[5 + i];
    tls_pos += 5 + lengte;
    return lengte;
}

static int tls_stuur_record(u8 type, const u8 *payload,
                            int lengte)
{
    tls_record[0] = type;
    tls_record[1] = 0x03;
    tls_record[2] = 0x03;
    zet16be(tls_record + 3, (u16)lengte);
    for (int i = 0; i < lengte; i++)
        tls_record[5 + i] = payload[i];
    return tcp_stuur_bytes(tls_record, 5 + lengte);
}

/* Versleuteld record sturen: klare tekst + type-byte
 * erachter, zoals TLS 1.3 dat doet. */
static int tls_stuur_versleuteld(const u8 sleutel[32],
                                 const u8 iv[12],
                                 u32 volgnummer, u8 binnen_type,
                                 const u8 *klaar, int lengte)
{
    static u8 binnen[TLS_MAX_RECORD];
    for (int i = 0; i < lengte; i++)
        binnen[i] = klaar[i];
    binnen[lengte] = binnen_type;
    int totaal = lengte + 1 + 16;
    tls_record[0] = 23;                    /* application_data */
    tls_record[1] = 0x03;
    tls_record[2] = 0x03;
    zet16be(tls_record + 3, (u16)totaal);
    tls_aead_versleutel(sleutel, iv, volgnummer, tls_record,
                        binnen, lengte + 1, tls_record + 5);
    return tcp_stuur_bytes(tls_record, 5 + totaal);
}

/* Transcript: alle handshake-berichten achter elkaar,
 * voor de hashes in de sleutelafleiding. */
static u8 tls_transcript[8192];
static int tls_transcript_lengte;
static int tls_transcript_vol;

static void tls_transcript_voeg(const u8 *bericht, int lengte)
{
    for (int i = 0; i < lengte; i++) {
        if (tls_transcript_lengte >= (int)sizeof(tls_transcript)) {
            tls_transcript_vol = 1;
            return;
        }
        tls_transcript[tls_transcript_lengte++] = bericht[i];
    }
}

static void tls_transcript_hash(u8 uit[32])
{
    sha256(tls_transcript, tls_transcript_lengte, uit);
}

/* ClientHello bouwen (handshake-bericht, zonder record-kop) */
static int tls_client_hello(const char *host, int is_ip,
                            const u8 toeval[32],
                            const u8 openbaar[32], u8 *msg)
{
    int pos = 0;
    msg[pos++] = 1;                        /* ClientHello */
    int lengte_pos = pos;
    pos += 3;
    msg[pos++] = 0x03;
    msg[pos++] = 0x03;                     /* legacy version */
    for (int i = 0; i < 32; i++)
        msg[pos++] = toeval[i];
    msg[pos++] = 0;                        /* geen session id */
    zet16be(msg + pos, 2);
    pos += 2;
    zet16be(msg + pos, 0x1303);            /* ChaCha20-Poly1305 */
    pos += 2;
    msg[pos++] = 1;                        /* compressie: alleen nul */
    msg[pos++] = 0;
    int ext_lengte_pos = pos;
    pos += 2;
    if (!is_ip) {                          /* server_name (SNI) */
        int naam_lengte = str_len(host);
        zet16be(msg + pos, 0);
        pos += 2;
        zet16be(msg + pos, (u16)(naam_lengte + 5));
        pos += 2;
        zet16be(msg + pos, (u16)(naam_lengte + 3));
        pos += 2;
        msg[pos++] = 0;
        zet16be(msg + pos, (u16)naam_lengte);
        pos += 2;
        for (int i = 0; i < naam_lengte; i++)
            msg[pos++] = (u8)host[i];
    }
    /* supported_groups: alleen x25519 */
    zet16be(msg + pos, 10);
    pos += 2;
    zet16be(msg + pos, 4);
    pos += 2;
    zet16be(msg + pos, 2);
    pos += 2;
    zet16be(msg + pos, 0x001d);
    pos += 2;
    /* signature_algorithms: ecdsa, ed25519, rsa */
    zet16be(msg + pos, 13);
    pos += 2;
    zet16be(msg + pos, 8);
    pos += 2;
    zet16be(msg + pos, 6);
    pos += 2;
    zet16be(msg + pos, 0x0403);
    pos += 2;
    zet16be(msg + pos, 0x0804);
    pos += 2;
    zet16be(msg + pos, 0x0401);
    pos += 2;
    /* supported_versions: TLS 1.3 */
    zet16be(msg + pos, 43);
    pos += 2;
    zet16be(msg + pos, 3);
    pos += 2;
    msg[pos++] = 2;
    zet16be(msg + pos, 0x0304);
    pos += 2;
    /* key_share: onze X25519 openbare sleutel */
    zet16be(msg + pos, 51);
    pos += 2;
    zet16be(msg + pos, 38);
    pos += 2;
    zet16be(msg + pos, 36);
    pos += 2;
    zet16be(msg + pos, 0x001d);
    pos += 2;
    zet16be(msg + pos, 32);
    pos += 2;
    for (int i = 0; i < 32; i++)
        msg[pos++] = openbaar[i];
    zet16be(msg + ext_lengte_pos,
            (u16)(pos - ext_lengte_pos - 2));
    int bericht_lengte = pos - 4;
    msg[lengte_pos] = (u8)(bericht_lengte >> 16);
    msg[lengte_pos + 1] = (u8)(bericht_lengte >> 8);
    msg[lengte_pos + 2] = (u8)bericht_lengte;
    return pos;
}

/* ServerHello lezen: haal de X25519 key share van de
 * server eruit. Geeft 1 als alles klopt. */
static int tls_server_hello(const u8 *msg, int lengte,
                            u8 server_openbaar[32])
{
    if (lengte < 4 + 2 + 32 + 1 + 2 + 1 + 2)
        return 0;
    if (msg[0] != 2)                       /* ServerHello */
        return 0;
    int bericht_lengte = (msg[1] << 16) | (msg[2] << 8) | msg[3];
    if (bericht_lengte != lengte - 4)
        return 0;
    int pos = 4;
    if (msg[pos] != 0x03 || msg[pos + 1] != 0x03)
        return 0;
    pos += 2 + 32;                         /* versie + toeval */
    int sid_lengte = msg[pos++];
    pos += sid_lengte;
    if (pos + 2 + 1 + 2 > lengte)
        return 0;
    if (lees16be(msg + pos) != 0x1303)     /* onze cipher */
        return 0;
    pos += 2;
    pos++;                                 /* compressie */
    int ext_lengte = lees16be(msg + pos);
    pos += 2;
    int ext_einde = pos + ext_lengte;
    if (ext_einde > lengte)
        return 0;
    int gevonden = 0;
    while (pos + 4 <= ext_einde) {
        int type = lees16be(msg + pos);
        int ext_len = lees16be(msg + pos + 2);
        pos += 4;
        if (pos + ext_len > ext_einde)
            return 0;
        if (type == 51) {                  /* key_share */
            if (ext_len != 2 + 2 + 32)
                return 0;
            if (lees16be(msg + pos) != 0x001d)
                return 0;
            if (lees16be(msg + pos + 2) != 32)
                return 0;
            for (int i = 0; i < 32; i++)
                server_openbaar[i] = msg[pos + 4 + i];
            gevonden = 1;
        }
        if (type == 43) {                  /* supported_versions */
            if (ext_len != 2 || lees16be(msg + pos) != 0x0304)
                return 0;
        }
        pos += ext_len;
    }
    return gevonden;
}

static void tls_sluit(void)
{
    if (!tcp_reset && tcp_verbonden) {
        tcp_stuur(TCP_FIN | TCP_ACK, 0, 0, 0);
        tcp_seq++;
        rtl_wacht(net_io, 500, tcp_verwerk);
    }
    tcp_verbonden = 0;
}


/* --- Internet, les 15: certificaatcontrole in 'veilig' ---
 * De server stuurt in de versleutelde handshake een
 * Certificate-bericht (keten: site -> tussen-CA -> root)
 * en daarna CertificateVerify: een handtekening met de
 * geheime sleutel van de site over alles wat tot dan
 * gezegd is. Alissa controleert nu echt:
 *  - de keten tot de ingebouwde vertrouwde root van
 *    les 14 (vingerafdruk), elke ECDSA-handtekening en
 *    uitgever-naam, CA-rechten en geldigheid (datum);
 *  - dat de gevraagde naam in subjectAltName staat;
 *  - CertificateVerify (ECDSA P-256, schema 0x0403) over
 *    64 spaties + "TLS 1.3, server CertificateVerify" +
 *    nulbyte + transcript-hash, zoals RFC 8446 vraagt.
 * Klopt iets niet, dan weigert ze met een duidelijke
 * melding en een TLS-alert, en praat ze niet verder.
 * Eerlijk: alleen ECDSA P-256-ketens tot onze ene
 * ingebouwde oefen-root. Echte sites vragen een hele
 * root-lijst, RSA/Ed25519, controle op ingetrokken
 * certificaten en grotere records; dat moet nog. */
static int lees24be(const u8 *p)
{
    return (p[0] << 16) | (p[1] << 8) | p[2];
}

static cert_info tls_certs[6];
static cert_info tls_root;

/* Certificate-bericht controleren. Geeft 0 als de keten
 * klopt, anders een korte reden in het Nederlands.
 * site_sleutel krijgt de openbare sleutel van de site. */
static const char *tls_keten_controleer(const u8 *msg, int lengte,
                                        const char *host, int is_ip,
                                        u8 site_sleutel[65],
                                        int *aantal_uit)
{
    if (is_ip)
        return "een IP-naam in het certificaat kan ik "
               "nog niet controleren";
    if (lengte < 4 + 1 + 3)
        return "het Certificate-bericht is te kort";
    int pos = 4;
    int context_lengte = msg[pos++];
    if (context_lengte != 0)
        return "het Certificate-bericht heeft een "
               "onbekende context";
    int lijst_lengte = lees24be(msg + pos);
    pos += 3;
    if (pos + lijst_lengte != lengte)
        return "de certificaatlijst heeft een foute lengte";
    int einde = pos + lijst_lengte;
    int aantal = 0;
    while (pos < einde) {
        if (aantal >= 6)
            return "de keten is te lang voor mij";
        if (pos + 3 > einde)
            return "een certificaat in de lijst is afgekapt";
        int cert_lengte = lees24be(msg + pos);
        pos += 3;
        if (cert_lengte < 1 || pos + cert_lengte + 2 > einde)
            return "een certificaat in de lijst is afgekapt";
        const u8 *der = msg + pos;
        pos += cert_lengte;
        int ext_lengte = lees16be(msg + pos);
        pos += 2;
        if (pos + ext_lengte > einde)
            return "certificaat-extensies zijn afgekapt";
        pos += ext_lengte;
        if (!cert_parse(der, cert_lengte, &tls_certs[aantal]))
            return "een certificaat is geen ECDSA "
                   "P-256 X.509 dat ik kan lezen";
        aantal++;
    }
    if (pos != einde || aantal < 1)
        return "de certificaatlijst klopt niet";
    *aantal_uit = aantal;
    int nu;
    if (!nu_minuten(&nu))
        return "de klok van de computer klopt niet";
    if (!cert_naam_klopt(&tls_certs[0], host))
        return "de naam in het certificaat is niet "
               "de site die je vroeg";
    if (cert_is_ca(&tls_certs[0]))
        return "het site-certificaat doet alsof het "
               "een CA is";
    for (int i = 0; i < aantal; i++)
        if (!cert_geldig_op(&tls_certs[i], nu))
            return "een certificaat in de keten is "
                   "verlopen of nog niet geldig";
    for (int i = 0; i + 1 < aantal; i++) {
        if (!cert_is_ca(&tls_certs[i + 1]))
            return "een uitgever in de keten mag geen "
                   "CA zijn";
        if (!cert_naam_zelfde(&tls_certs[i].uitgever,
                              &tls_certs[i + 1].onderwerp))
            return "de uitgever-naam klopt niet met "
                   "het certificaat erboven";
        if (!cert_handtekening_klopt(&tls_certs[i],
                                     tls_certs[i + 1].sleutel))
            return "een handtekening in de keten "
                   "klopt niet";
    }
    /* Laatste schakel: tot de ingebouwde vertrouwde root. */
    if (!cert_parse(keten_root_der,
                    (int)sizeof(keten_root_der), &tls_root))
        return "mijn ingebouwde root is kapot";
    cert_info *laatste = &tls_certs[aantal - 1];
    u8 vingerafdruk[32];
    sha256(laatste->der, laatste->der_lengte, vingerafdruk);
    int is_root = 1;
    for (int i = 0; i < 32; i++)
        if (vingerafdruk[i] != keten_root_vingerafdruk[i])
            is_root = 0;
    if (is_root) {
        if (!cert_is_ca(laatste) ||
            !cert_naam_zelfde(&laatste->uitgever,
                              &laatste->onderwerp) ||
            !cert_handtekening_klopt(laatste, laatste->sleutel))
            return "de root in de keten klopt niet";
    } else {
        if (!cert_naam_zelfde(&laatste->uitgever,
                              &tls_root.onderwerp) ||
            !cert_handtekening_klopt(laatste, tls_root.sleutel))
            return "de keten eindigt niet bij een "
                   "root die ik vertrouw";
    }
    for (int i = 0; i < 65; i++)
        site_sleutel[i] = tls_certs[0].sleutel[i];
    return 0;
}

/* CertificateVerify controleren: bewijs dat de server de
 * geheime sleutel van het certificaat echt heeft. */
static const char *tls_verify_controleer(
    const u8 *msg, int lengte, const u8 site_sleutel[65],
    const u8 transcript_hash[32])
{
    if (lengte < 4 + 2 + 2)
        return "het CertificateVerify-bericht is te kort";
    if (lees16be(msg + 4) != 0x0403)
        return "CertificateVerify gebruikt geen "
               "ECDSA P-256 met SHA-256";
    int sig_lengte = lees16be(msg + 6);
    if (8 + sig_lengte != lengte)
        return "de CertificateVerify-handtekening "
               "heeft een foute lengte";
    der_doos sig, r_doos, s_doos;
    const u8 *cursor = msg + 8;
    const u8 *einde = cursor + sig_lengte;
    if (!der_volgende(&cursor, einde, &sig) || sig.tag != 0x30 ||
        cursor != einde)
        return "de CertificateVerify-handtekening "
               "is kapot";
    cursor = sig.inhoud;
    einde = cursor + sig.inhoud_lengte;
    u8 r[32], s[32];
    if (!der_volgende(&cursor, einde, &r_doos) ||
        !der_volgende(&cursor, einde, &s_doos) ||
        cursor != einde ||
        !ecdsa_der_getal(&r_doos, r) ||
        !ecdsa_der_getal(&s_doos, s))
        return "de CertificateVerify-handtekening "
               "is kapot";
    static const char context[] =
        "TLS 1.3, server CertificateVerify";
    u8 inhoud[64 + 40 + 1 + 32];
    int pos = 0;
    for (int i = 0; i < 64; i++)
        inhoud[pos++] = ' ';
    for (int i = 0; context[i]; i++)
        inhoud[pos++] = (u8)context[i];
    inhoud[pos++] = 0;
    for (int i = 0; i < 32; i++)
        inhoud[pos++] = transcript_hash[i];
    u8 hash[32];
    sha256(inhoud, pos, hash);
    if (!ecdsa_p256_controleer(site_sleutel, hash, r, s))
        return "CertificateVerify klopt niet: de "
               "server heeft de sleutel van het "
               "certificaat niet";
    return 0;
}

/* Commando 'veilig <adres>': TLS-handshake echt over TCP,
 * daarna een versleuteld HTTP-verzoek. Zonder adres
 * probeert hij coldmania.be (poort 443). */
static void veilig(const char *arg)
{
    char invoer[160];
    const char *gevraagd = (arg && *arg) ? arg : "coldmania.be";
    int i = 0;
    while (gevraagd[i] && gevraagd[i] != ' ' && i < 159) {
        invoer[i] = gevraagd[i];
        i++;
    }
    invoer[i] = '\0';
    const char *rest = invoer;
    if (begint_met_ci(rest, "https://"))
        rest += 8;
    else if (begint_met_ci(rest, "http://"))
        rest += 7;

    char host[64];
    char pad[128];
    int poort = 443;
    int h = 0;
    while (rest[h] && rest[h] != '/' && rest[h] != ':' && h < 63) {
        host[h] = rest[h];
        h++;
    }
    host[h] = '\0';
    const char *na_host = rest + h;
    if (*na_host == ':') {
        na_host++;
        poort = 0;
        int cijfers = 0;
        while (*na_host >= '0' && *na_host <= '9') {
            poort = poort * 10 + (*na_host - '0');
            na_host++;
            cijfers++;
        }
        if (!cijfers || poort < 1 || poort > 65535) {
            print("Die poort klopt niet. Bijvoorbeeld:\n");
            print("veilig coldmania.be\n");
            return;
        }
    }
    if (*na_host == '/')
        kopieer_tekst(pad, na_host, sizeof(pad));
    else if (*na_host == '\0')
        kopieer_tekst(pad, "/", sizeof(pad));
    else {
        print("Dat adres snap ik niet. Bijvoorbeeld:\n");
        print("veilig coldmania.be\n");
        return;
    }
    u8 server_ip[4];
    int is_ip = ip_letterlijk(host, server_ip);
    char schoon[64];
    if (!is_ip && !dns_naam_geldig(host, schoon, sizeof(schoon))) {
        print("Dat ziet er niet uit als een geldig adres, ");
        print(gebruikersnaam);
        print(".\nBijvoorbeeld: veilig coldmania.be\n");
        return;
    }
    if (!is_ip)
        kopieer_tekst(host, schoon, sizeof(host));

    print("Internet les 15: veilig met certificaat-\n");
    print("controle (handshake over TCP: les 11).\n");
    print("Dag ");
    print(gebruikersnaam);
    print(", plezant! Seffens praten we versleuteld\n");
    print("met ");
    print(host);
    print(".\n");
    if (!netwerk_klaar())
        return;
    if (!is_ip) {
        int uitkomst = dns_opzoeken(host, server_ip, 0);
        if (uitkomst != 1) {
            print("DNS: ik vind ");
            print(host);
            print(" niet.\nEerlijk: geen verbinding.\n");
            return;
        }
        print("DNS: ");
        print(host);
        print(" woont op ");
        print_ip(server_ip);
        print(".\n");
    }
    u8 server_mac[6];
    if (!volgende_hop_mac(server_ip, server_mac, 0)) {
        print("Geen ARP-antwoord, dus ik kan de server\n");
        print("niet bereiken. Eerlijk: geen verbinding.\n");
        return;
    }
    print("TCP: hallo zeggen tegen ");
    print_ip(server_ip);
    print(" poort ");
    print_number(poort);
    print(" (SYN)...\n");
    if (!tcp_verbind(server_ip, server_mac, (u16)poort)) {
        print(tcp_reset ? "De server weigerde de verbinding (RST).\n"
                        : "Geen antwoord op mijn SYN.\n");
        print("Eerlijk: geen verbinding, geen pagina.\n");
        return;
    }
    tls_pos = 0;
    print("TCP verbonden. Nu de TLS-handshake:\n");

    /* ClientHello met verse X25519-sleutel */
    static const u8 basis[32] = { 9 };
    u8 client_geheim[32], client_openbaar[32], client_toeval[32];
    toeval_bytes(client_geheim, 32);
    toeval_bytes(client_toeval, 32);
    x25519(client_geheim, basis, client_openbaar);
    static u8 hello_msg[512];
    int hello_lengte = tls_client_hello(host, is_ip, client_toeval,
                                        client_openbaar, hello_msg);
    tls_transcript_lengte = 0;
    tls_transcript_vol = 0;
    tls_transcript_voeg(hello_msg, hello_lengte);
    if (!tls_stuur_record(22, hello_msg, hello_lengte)) {
        print("ClientHello versturen lukte niet.\n");
        tls_sluit();
        return;
    }
    print("1. ClientHello gestuurd: TLS 1.3, X25519\n");
    print("   key share ");
    print_hex_kort(client_openbaar, 8);
    print("\n");

    /* ServerHello terug */
    u8 type, kop[5];
    int record_lengte = tls_lees_record(&type, kop, 8000);
    if (record_lengte < 0 || type != 22) {
        print("Geen ServerHello ontvangen");
        if (type == 21)
            print(" (de server stuurde een alert)");
        print(".\nEerlijk: handshake mislukt.\n");
        tls_sluit();
        return;
    }
    static u8 server_hello_msg[512];
    if (record_lengte > (int)sizeof(server_hello_msg)) {
        print("ServerHello is te groot voor mij.\n");
        tls_sluit();
        return;
    }
    for (int j = 0; j < record_lengte; j++)
        server_hello_msg[j] = tls_payload[j];
    u8 server_openbaar[32];
    if (!tls_server_hello(server_hello_msg, record_lengte,
                          server_openbaar)) {
        print("ServerHello klopt niet (geen TLS 1.3 met\n");
        print("X25519 en ChaCha20-Poly1305).\n");
        print("Eerlijk: handshake mislukt.\n");
        tls_sluit();
        return;
    }
    tls_transcript_voeg(server_hello_msg, record_lengte);
    print("2. ServerHello ontvangen: TLS 1.3 en\n");
    print("   ChaCha20-Poly1305 afgesproken, server\n");
    print("   key share ");
    print_hex_kort(server_openbaar, 8);
    print("\n");

    /* Sleutels afleiden zoals TLS 1.3 (HKDF-SHA256) */
    u8 gedeeld[32];
    x25519(client_geheim, server_openbaar, gedeeld);
    u8 vingerafdruk[32];
    sha256(gedeeld, 32, vingerafdruk);
    u8 nul32[32];
    for (int j = 0; j < 32; j++)
        nul32[j] = 0;
    u8 leeg_hash[32];
    sha256((const u8 *)"", 0, leeg_hash);
    u8 vroeg[32], afgeleid[32], handshake_geheim[32];
    hkdf_extract(nul32, nul32, vroeg);
    derive_secret(vroeg, "derived", leeg_hash, afgeleid);
    hkdf_extract(afgeleid, gedeeld, handshake_geheim);
    u8 transcript_hash[32];
    tls_transcript_hash(transcript_hash);
    u8 c_hs_geheim[32], s_hs_geheim[32];
    derive_secret(handshake_geheim, "c hs traffic",
                  transcript_hash, c_hs_geheim);
    derive_secret(handshake_geheim, "s hs traffic",
                  transcript_hash, s_hs_geheim);
    u8 c_hs_sleutel[32], c_hs_iv[12], s_hs_sleutel[32], s_hs_iv[12];
    hkdf_expand_label(c_hs_geheim, "key", nul32, 0, c_hs_sleutel, 32);
    hkdf_expand_label(c_hs_geheim, "iv", nul32, 0, c_hs_iv, 12);
    hkdf_expand_label(s_hs_geheim, "key", nul32, 0, s_hs_sleutel, 32);
    hkdf_expand_label(s_hs_geheim, "iv", nul32, 0, s_hs_iv, 12);
    print("3. Gedeeld geheim uit X25519, vingerafdruk ");
    print_hex_kort(vingerafdruk, 8);
    print("\n   Handshake-sleutels afgeleid met HKDF.\n");

    /* Versleutelde handshake van de server, les 15:
     * EncryptedExtensions, Certificate (keten controleren),
     * CertificateVerify (handtekening over de handshake)
     * en Finished. Berichten mogen over records verdeeld
     * of samen in een record zitten; we verzamelen ze. */
    static u8 hs_buf[8192];
    int hs_lengte = 0, hs_pos = 0;
    u32 server_hs_seq = 0;
    int cert_ok = 0, verify_ok = 0, finished_ok = 0;
    int cert_aantal = 0;
    u8 site_sleutel[65];
    while (!finished_ok) {
        /* Eerst volledige berichten uit de buffer halen. */
        while (hs_pos + 4 <= hs_lengte) {
            int bericht_type = hs_buf[hs_pos];
            int bericht_lengte = lees24be(hs_buf + hs_pos + 1);
            if (hs_pos + 4 + bericht_lengte > hs_lengte)
                break;              /* nog niet compleet */
            const u8 *bericht = hs_buf + hs_pos;
            int totaal = 4 + bericht_lengte;
            if (bericht_type == 8) {       /* EncryptedExtensions */
                if (cert_ok) {
                    print("EncryptedExtensions te laat.\n");
                    tls_sluit();
                    return;
                }
                tls_transcript_voeg(bericht, totaal);
            } else if (bericht_type == 11) {   /* Certificate */
                if (cert_ok) {
                    print("Tweede Certificate-bericht.\n");
                    tls_sluit();
                    return;
                }
                const char *fout = tls_keten_controleer(
                    bericht, totaal, host, is_ip,
                    site_sleutel, &cert_aantal);
                if (fout) {
                    static const u8 alert[2] = { 2, 42 };
                    tls_stuur_versleuteld(c_hs_sleutel, c_hs_iv,
                                          0, 21, alert, 2);
                    print("4. Certificaat GEWEIGERD:\n   ");
                    print(fout);
                    print(".\nAlissa: hop, ik praat niet verder "
                          "met\n");
                    print("een site die ik niet kan vertrouwen.\n");
                    tls_sluit();
                    return;
                }
                cert_ok = 1;
                tls_transcript_voeg(bericht, totaal);
                print("4. Certificaatketen klopt: ");
                print_number(cert_aantal);
                print(" certificaten in de keten,\n");
                print("   naam ");
                print(host);
                print(", datum geldig,\n");
                print("   tot de ingebouwde vertrouwde root.\n");
            } else if (bericht_type == 15) {  /* CertificateVerify */
                if (!cert_ok || verify_ok) {
                    print("CertificateVerify zonder geldig\n");
                    print("certificaat ervoor. Geweigerd.\n");
                    tls_sluit();
                    return;
                }
                tls_transcript_hash(transcript_hash);
                const char *fout = tls_verify_controleer(
                    bericht, totaal, site_sleutel,
                    transcript_hash);
                if (fout) {
                    static const u8 alert[2] = { 2, 42 };
                    tls_stuur_versleuteld(c_hs_sleutel, c_hs_iv,
                                          0, 21, alert, 2);
                    print("5. CertificateVerify GEWEIGERD:\n   ");
                    print(fout);
                    print(".\nAlissa: ik stop de verbinding.\n");
                    tls_sluit();
                    return;
                }
                verify_ok = 1;
                tls_transcript_voeg(bericht, totaal);
                print("5. CertificateVerify klopt: de server\n");
                print("   heeft echt de sleutel van het\n");
                print("   certificaat. Plezant!\n");
            } else if (bericht_type == 20) {          /* Finished */
                if (!cert_ok || !verify_ok) {
                    print("De server stuurt geen (geldig)\n");
                    print("certificaat met CertificateVerify.\n");
                    print("Eerlijk: zonder dat bewijs praat ik\n");
                    print("niet verder. Verbinding gestopt.\n");
                    tls_sluit();
                    return;
                }
                if (bericht_lengte != 32) {
                    print("Finished van de server klopt niet.\n");
                    tls_sluit();
                    return;
                }
                u8 finished_sleutel[32], verwacht[32];
                hkdf_expand_label(s_hs_geheim, "finished",
                                  nul32, 0, finished_sleutel, 32);
                tls_transcript_hash(transcript_hash);
                hmac_sha256(finished_sleutel, 32,
                            transcript_hash, 32, verwacht);
                int verschil = 0;
                for (int j = 0; j < 32; j++)
                    verschil |= verwacht[j] ^ bericht[4 + j];
                if (verschil != 0 || tls_transcript_vol) {
                    print("Finished van de server klopt NIET!\n");
                    print("Eerlijk: ik stop de verbinding.\n");
                    tls_sluit();
                    return;
                }
                tls_transcript_voeg(bericht, totaal);
                finished_ok = 1;
            } else {
                print("Onbekend handshake-bericht van server.\n");
                tls_sluit();
                return;
            }
            hs_pos += totaal;
            if (finished_ok)
                break;
        }
        if (finished_ok)
            break;
        if (hs_pos > 0) {          /* buffer opschuiven */
            int rest = hs_lengte - hs_pos;
            for (int j = 0; j < rest; j++)
                hs_buf[j] = hs_buf[hs_pos + j];
            hs_lengte = rest;
            hs_pos = 0;
        }
        record_lengte = tls_lees_record(&type, kop, 8000);
        if (record_lengte < 0) {
            print("Geen versleutelde handshake ontvangen.\n");
            print("Eerlijk: handshake mislukt.\n");
            tls_sluit();
            return;
        }
        if (type == 20)
            continue;                      /* ChangeCipherSpec */
        if (type != 23) {
            print("Onverwacht record van de server.\n");
            tls_sluit();
            return;
        }
        int klaar_lengte = tls_aead_ontsleutel(
            s_hs_sleutel, s_hs_iv, server_hs_seq, kop,
            tls_payload, record_lengte, tls_klaar);
        server_hs_seq++;
        if (klaar_lengte < 1) {
            print("Zegel van de server klopt NIET!\n");
            print("Er is geknoeid of de sleutels verschillen.\n");
            print("Eerlijk: ik stop de verbinding.\n");
            tls_sluit();
            return;
        }
        int einde = klaar_lengte;
        while (einde > 0 && tls_klaar[einde - 1] == 0)
            einde--;
        if (einde < 1 || tls_klaar[einde - 1] != 22) {
            print("Onverwacht versleuteld bericht.\n");
            tls_sluit();
            return;
        }
        int inhoud_lengte = einde - 1;
        if (hs_lengte + inhoud_lengte > (int)sizeof(hs_buf)) {
            print("Handshake van de server is te groot\n");
            print("voor mij. Eerlijk: ik stop.\n");
            tls_sluit();
            return;
        }
        for (int j = 0; j < inhoud_lengte; j++)
            hs_buf[hs_lengte++] = tls_klaar[j];
    }
    print("6. Finished van de server klopt: hij heeft\n");
    print("   dezelfde sleutels als wij.\n");

    /* Applicatie-sleutels afleiden */
    u8 master_geheim[32], c_app_geheim[32], s_app_geheim[32];
    derive_secret(handshake_geheim, "derived", leeg_hash, afgeleid);
    hkdf_extract(afgeleid, nul32, master_geheim);
    tls_transcript_hash(transcript_hash);
    derive_secret(master_geheim, "c ap traffic",
                  transcript_hash, c_app_geheim);
    derive_secret(master_geheim, "s ap traffic",
                  transcript_hash, s_app_geheim);
    u8 c_app_sleutel[32], c_app_iv[12];
    u8 s_app_sleutel[32], s_app_iv[12];
    hkdf_expand_label(c_app_geheim, "key", nul32, 0,
                      c_app_sleutel, 32);
    hkdf_expand_label(c_app_geheim, "iv", nul32, 0, c_app_iv, 12);
    hkdf_expand_label(s_app_geheim, "key", nul32, 0,
                      s_app_sleutel, 32);
    hkdf_expand_label(s_app_geheim, "iv", nul32, 0, s_app_iv, 12);

    /* Ons Finished-bericht, versleuteld met handshake-sleutel */
    u8 finished_msg[36];
    finished_msg[0] = 20;
    finished_msg[1] = 0;
    finished_msg[2] = 0;
    finished_msg[3] = 32;
    u8 finished_sleutel[32];
    hkdf_expand_label(c_hs_geheim, "finished", nul32, 0,
                      finished_sleutel, 32);
    hmac_sha256(finished_sleutel, 32, transcript_hash, 32,
                finished_msg + 4);
    if (!tls_stuur_versleuteld(c_hs_sleutel, c_hs_iv, 0, 22,
                               finished_msg, 36)) {
        print("Ons Finished versturen lukte niet.\n");
        tls_sluit();
        return;
    }
    print("7. Ons Finished versleuteld gestuurd.\n");
    print("   Applicatie-sleutels klaar (HKDF).\n");

    /* HTTP-verzoek versleuteld sturen */
    char verzoek[384];
    int n = voeg_toe(verzoek, 0, "GET ");
    n = voeg_toe(verzoek, n, pad);
    n = voeg_toe(verzoek, n, " HTTP/1.1\r\nHost: ");
    n = voeg_toe(verzoek, n, host);
    if (poort != 443) {
        n = voeg_toe(verzoek, n, ":");
        n = voeg_getal_toe(verzoek, n, poort);
    }
    n = voeg_toe(verzoek, n,
                 "\r\nUser-Agent: Geert-Browser/1.0 (Netscape-stijl)"
                 "\r\nAccept: text/html, text/plain"
                 "\r\nConnection: close\r\n\r\n");
    u32 client_app_seq = 0;
    if (!tls_stuur_versleuteld(c_app_sleutel, c_app_iv,
                               client_app_seq, 23,
                               (const u8 *)verzoek, n)) {
        print("Versleuteld verzoek versturen lukte niet.\n");
        tls_sluit();
        return;
    }
    client_app_seq++;
    print("8. HTTP GET ");
    print(pad);
    print(" versleuteld gestuurd.\n");

    /* Antwoord versleuteld ontvangen en ontsleutelen */
    static char antwoord[TLS_MAX_RECORD];
    int antwoord_lengte = 0;
    u32 server_app_seq = 0;
    int alert_gezien = 0;
    while (!alert_gezien &&
           antwoord_lengte < (int)sizeof(antwoord) - 1) {
        record_lengte = tls_lees_record(
            &type, kop, antwoord_lengte > 0 ? 3000 : 8000);
        if (record_lengte < 0)
            break;
        if (type == 20)
            continue;
        if (type != 23)
            break;
        int klaar_lengte = tls_aead_ontsleutel(
            s_app_sleutel, s_app_iv, server_app_seq, kop,
            tls_payload, record_lengte, tls_klaar);
        server_app_seq++;
        if (klaar_lengte < 1) {
            print("Zegel van het antwoord klopt NIET!\n");
            print("Eerlijk: antwoord geweigerd.\n");
            tls_sluit();
            return;
        }
        int einde = klaar_lengte;
        while (einde > 0 && tls_klaar[einde - 1] == 0)
            einde--;
        if (einde < 1)
            continue;
        int binnen_type = tls_klaar[einde - 1];
        int inhoud_lengte = einde - 1;
        if (binnen_type == 21) {           /* alert: close_notify */
            alert_gezien = 1;
            break;
        }
        if (binnen_type != 23)
            continue;                      /* bijv. session ticket */
        for (int j = 0; j < inhoud_lengte &&
             antwoord_lengte < (int)sizeof(antwoord) - 1; j++)
            antwoord[antwoord_lengte++] = (char)tls_klaar[j];
    }
    antwoord[antwoord_lengte] = '\0';
    if (antwoord_lengte == 0) {
        print("Geen versleuteld antwoord ontvangen.\n");
        print("Eerlijk: geen pagina om te tonen.\n");
        tls_sluit();
        return;
    }
    print("9. Antwoord ontsleuteld: ");
    print_number(antwoord_lengte);
    print(" bytes, zegels klopten.\n");

    /* Netjes afsluiten: close_notify + FIN */
    static const u8 close_notify[2] = { 1, 0 };
    tls_stuur_versleuteld(c_app_sleutel, c_app_iv,
                          client_app_seq, 21, close_notify, 2);
    tls_sluit();

    for (int j = 0; j < antwoord_lengte; j++)
        http_antwoord[j] = antwoord[j];
    http_lengte = antwoord_lengte;
    http_antwoord[http_lengte] = '\0';
    http_afgekapt = 0;
    http_verwerk_antwoord();

    char adres[224];
    int a = voeg_toe(adres, 0, "https://");
    a = voeg_toe(adres, a, host);
    if (poort != 443) {
        a = voeg_toe(adres, a, ":");
        a = voeg_getal_toe(adres, a, poort);
    }
    voeg_toe(adres, a, pad);
    browser_venster(adres);
    print("Terug bij Alissa, ");
    print(gebruikersnaam);
    print(". ");
    print(http_status);
    print("\nVersleuteld gepraat, en het certificaat\n");
    print("is echt gecontroleerd: keten, naam, datum\n");
    print("en CertificateVerify (les 15). Eerlijk: dat\n");
    print("kan nu alleen tot mijn ene ingebouwde\n");
    print("oefen-root; echte sites vragen een hele\n");
    print("root-lijst. Waarmee kan ik helpen?\n");
}


static void internet(void)
{
    struct netwerkkaart kaart = zoek_netwerkkaart();
    if (!kaart.gevonden) {
        print("Ik zie nog geen netwerkkaart.\n");
        print("In QEMU kan je er een bijzetten, bijvoorbeeld\n");
        print("een RTL8139 of Intel e1000. Zonder kaart kan\n");
        print("Geert geen internet leren.\n");
        return;
    }
    print("Netwerkkaart gevonden: ");
    print(kaart.naam);
    print("\n  PCI-bus ");
    print_number(kaart.bus);
    print(", slot ");
    print_number(kaart.slot);
    print(", IRQ ");
    print_number(kaart.irq);
    print("\n  Adres (BAR0): ");
    print_hex32(kaart.bar0);
    print("\n");
    if (kaart.mac_ok) {
        print("  MAC-adres: ");
        print_mac(kaart.mac);
        print("\n");
    }
    if (!kaart.is_rtl) {
        print("Internet les 2 (pakketten + DHCP) kan ik nu\n");
        print("alleen met de RTL8139. Voor de e1000 komt de\n");
        print("driver in een latere les, dus nog geen IP.\n");
        return;
    }

    /* Les 2: echt pakketten sturen en een IP-adres vragen */
    u16 io = (u16)(kaart.bar0 & ~3u);
    net_io = io;
    for (int i = 0; i < 6; i++)
        net_mac[i] = kaart.mac[i];
    rtl_init(io);
    net_actief = 1;
    print("Internet les 2: pakketten sturen en ontvangen.\n");
    print("DHCP Discover verstuurd (broadcast):\n");
    print("  'Hallo netwerk, mag ik een IP-adres?'\n");
    int uitkomst = dhcp_doe(io, kaart.mac);
    if (uitkomst == -1) {
        print("Het pakket kon niet verstuurd worden.\n");
        print("Eerlijk: geen verbinding en geen IP-adres.\n");
        return;
    }
    if (uitkomst == 0) {
        print("Geen DHCP-antwoord ontvangen.\n");
        print("Eerlijk: geen verbinding en geen IP-adres.\n");
        print("In QEMU heb je user networking nodig, bijv.:\n");
        print("-netdev user,id=net0 -device rtl8139,netdev=net0\n");
        return;
    }
    print("DHCP Offer ontvangen, aangeboden IP: ");
    print_ip(dhcp_ip);
    print("\nDHCP Request verstuurd: 'Ja, dat IP wil ik.'\n");
    if (uitkomst == 1) {
        print("Geen DHCP ACK ontvangen, dus het IP is nog\n");
        print("niet bevestigd. Eerlijk: nog geen echte\n");
        print("verbinding, alleen een aanbod.\n");
        return;
    }
    print("DHCP ACK ontvangen. Mijn IP-adres is: ");
    print_ip(dhcp_ip);
    print("\n  Subnetmasker: ");
    print_ip(dhcp_mask);
    print("\n  Router:       ");
    print_ip(dhcp_router);
    print("\n  DNS-server:   ");
    print_ip(dhcp_dns);
    print("\nDat is een echte verbinding met het netwerk!\n");
    print("Typ 'dns coldmania.be' om met les 3 (ARP + DNS)\n");
    print("op te zoeken waar je site woont, of open met\n");
    print("les 4 (TCP + browser) een http-site:\n");
    print("browser example.com\n");
    print("Versleuteld kan ook: veilig coldmania.be\n");
    print("Alissa controleert dan ook het certificaat\n");
    print("(les 15, tot haar ingebouwde oefen-root).\n");
}

static int grap_index = 0;
static const char *grappen[] = {
    "Waarom kunnen computers niet zwemmen? Ze zinken als een baksteen... euh, als een harde schijf.\n",
    "Ik vertelde de computer een grap over UDP. Het maakt niet uit of je hem ontvangt.\n",
    "Waarom was de programmeur verdrietig? Hij had te veel problemen... en geen enkele opgelost.\n",
    "Wat zegt een nul tegen een acht? Leuke riem!\n",
};


/* --- Setup-assistent bij eerste opstart, zoals een nieuwe iMac ---
 * Eerlijk: dit is tekst die doet alsof de assistent praat.
 * Echte spraak en een microfoon kan nog niet in tekstmodus. */

/* 'Stem'-signaal: vrolijke piepjes bij elke vraag, alsof de
 * assistent begint te praten. Echte spraak kan nog niet zonder
 * geluidsdriver; dit is de eerste stap. */
static void stem_signaal(int stap)
{
    /* Vrouwenstem: hoger en vriendelijker; mannenstem: lager */
    int basis = (vrouwenstem ? 660 : 330) + stap * 60;
    speaker_noot(basis, 90);
    speaker_noot(basis * 3 / 2, 130);
}

static int vraag_ja_nee(const char *vraag)
{
    char buf[16];
    for (;;) {
        print("\x0e Alissa: ");
        print(vraag);
        print(" (ja/nee) ");
        lees_regel(buf, sizeof(buf));
        if (str_equal_ci(buf, "ja") || str_equal_ci(buf, "j") || !*buf)
            return 1;
        if (str_equal_ci(buf, "nee") || str_equal_ci(buf, "n"))
            return 0;
        print("\x0e Alissa: Typ 'ja' of 'nee', alsjeblieft.\n");
    }
}

static void setup_assistent(int eerste_keer)
{
    char buf[64];
    clear_screen();
    teken_menubalk();
    cursor_x = 0;
    cursor_y = 2;
    if (eerste_keer) {
        print("\x0e Alissa: Hallo! Ik ben Alissa,\n");
        print("             je assistent met vrouwenstem.\n");
        print("\x0e Alissa: Het hart van Geert heet Coldcore.\n");
        print("\x0e Alissa: Ik help je Geert instellen, net als\n");
        print("             bij een nieuwe iMac. Het duurt maar even.\n");
        print("\x0e Alissa: Mijn echte stem heb ik nog niet, dus\n");
        print("             ik praat met piepjes en grote tekst.\n\n");
    } else {
        print("\x0e Alissa: We doen de instellingen opnieuw.\n\n");
    }

    /* Stap 1: naam */
    stem_signaal(1);
    print("\x0e Alissa: Hoe heet je? ");
    lees_regel(buf, sizeof(buf));
    if (*buf)
        kopieer_tekst(gebruikersnaam, buf, sizeof(gebruikersnaam));
    print("\x0e Alissa: Hallo ");
    print(gebruikersnaam);
    print(", leuk je te ontmoeten!\n\n");

    /* Stap 2: favoriete kleur */
    stem_signaal(2);
    static const char *kleuren[] = {
        "zwart", "blauw", "groen", "cyaan", "rood", "paars", "bruin"
    };
    for (;;) {
        print("\x0e Alissa: Wat is je favoriete kleur?\n");
        print("             zwart, blauw, groen, cyaan, rood, paars, bruin\n");
        print("\x0e Alissa: Typ een kleur (leeg = zwart): ");
        lees_regel(buf, sizeof(buf));
        if (!*buf) {
            zet_kleur(0);
            kopieer_tekst(kleur_naam, "zwart", sizeof(kleur_naam));
            break;
        }
        int gevonden = -1;
        for (int i = 0; i < 7; i++)
            if (str_equal_ci(buf, kleuren[i]))
                gevonden = i;
        if (gevonden >= 0) {
            zet_kleur(gevonden);
            kopieer_tekst(kleur_naam, kleuren[gevonden],
                          sizeof(kleur_naam));
            break;
        }
        print("\x0e Alissa: Die kleur ken ik niet, probeer opnieuw.\n");
    }
    print("\x0e Alissa: Mooi, je scherm is nu ");
    print(kleur_naam);
    print(".\n\n");

    /* Stap 3: muziek en grapjes */
    stem_signaal(3);
    wil_muziek = vraag_ja_nee("Hou je van muziek?");
    print(wil_muziek ? "Alissa: Leuk, dan speel ik straks een liedje.\n"
                     : "Alissa: Oke, geen muziek. Rustig aan.\n");
    stem_signaal(4);
    wil_grapjes = vraag_ja_nee("Hou je van grapjes?");
    print(wil_grapjes ? "Alissa: Top, ik ken er een paar goeie.\n\n"
                      : "Alissa: Oke, serieus blijven. Begrepen.\n\n");

    /* Stap 4: slotcode (optioneel) */
    stem_signaal(5);
    print("\x0e Alissa: Wil je een slotcode om je scherm te\n");
    print("             vergrendelen? Typ een code, of druk op\n");
    print("             Enter voor geen slot.\n");
    print("\x0e Alissa: Slotcode: ");
    lees_regel_verborgen(buf, sizeof(buf));
    if (*buf) {
        kopieer_tekst(slot_code, buf, sizeof(slot_code));
        heeft_slot = 1;
        print("\x0e Alissa: Slotcode bewaard. Vergrendelen kan\n");
        print("             straks met het commando 'slot'.\n\n");
    } else {
        heeft_slot = 0;
        slot_code[0] = '\0';
        print("\x0e Alissa: Geen slot, dat kan later nog met 'slot'.\n\n");
    }

    /* Stap 5: stemkeuze */
    stem_signaal(6);
    for (;;) {
        print("\x0e Alissa: Welke stem wil je dat ik heb?\n");
        print("             Typ 'vrouw' of 'man' (leeg = vrouw): ");
        lees_regel(buf, sizeof(buf));
        if (!*buf || str_equal_ci(buf, "vrouw") ||
            str_equal_ci(buf, "vrouwenstem")) {
            vrouwenstem = 1;
            break;
        }
        if (str_equal_ci(buf, "man") || str_equal_ci(buf, "mannenstem")) {
            vrouwenstem = 0;
            break;
        }
        print("\x0e Alissa: Typ 'vrouw' of 'man', alsjeblieft.\n");
    }
    print("\x0e Alissa: Goed, ik praat met een ");
    print(vrouwenstem ? "vrouwenstem" : "mannenstem");
    print(".\n\n");
    stem_signaal(7);

    /* Bevestiging */
    stem_signaal(6);
    print("\x0e Alissa: Klaar, ");
    print(gebruikersnaam);
    print("! Je instellingen:\n");
    print("  Naam: ");
    print(gebruikersnaam);
    print("\n  Kleur: ");
    print(kleur_naam);
    print("\n  Muziek: ");
    print(wil_muziek ? "ja" : "nee");
    print("\n  Grapjes: ");
    print(wil_grapjes ? "ja" : "nee");
    print("\n  Slot: ");
    print(heeft_slot ? "aan" : "uit");
    print("\n  Stem: ");
    print(vrouwenstem ? "vrouwenstem" : "mannenstem");
    print("\n\n");
    if (wil_grapjes) {
        print("\x0e Alissa: En zoals beloofd, een grapje:\n");
        print(grappen[grap_index]);
        grap_index = (grap_index + 1) % 4;
        put_char('\n');
    }
    if (wil_muziek) {
        print("\x0e Alissa: En een kort liedje voor je...\n");
        speaker_noot(262, 250);
        speaker_noot(330, 250);
        speaker_noot(392, 250);
        speaker_noot(523, 450);
    }
    print("\x0e Alissa: Hallo ");
    print(gebruikersnaam);
    print(", ik ben Alissa.\n");
    print("Waarmee kan ik helpen?\n");
    print("Typ 'help' voor de commando's, 'bureaublad' voor\n");
    print("je bureaublad of 'instellingen' om dit opnieuw te doen.\n\n");
}

static void over_mij(void)
{
    print("Dit weet ik over jou, ");
    print(gebruikersnaam);
    print(":\n");
    print("  Naam: ");
    print(gebruikersnaam);
    print("\n  Favoriete kleur: ");
    print(kleur_naam);
    print("\n  Muziek: ");
    print(wil_muziek ? "ja" : "nee");
    print("\n  Grapjes: ");
    print(wil_grapjes ? "ja" : "nee");
    print("\n  Slot: ");
    print(heeft_slot ? "aan" : "uit");
    print("\n  Stem: ");
    print(vrouwenstem ? "vrouwenstem" : "mannenstem");
    print("\nWijzigen kan met: instellingen\n");
}

/* --- Les: bestanden en mappen ---
 * Mappen en bestanden staan in het geheugen en worden met
 * 'bewaar' (les 10) ook op schijf gezet, zodat ze na
 * herstart terugkomen.
 * Er is een startmap; nieuwe mappen hangen daaronder (plat,
 * geen mappen in mappen). */
#define MAX_MAPPEN    8
#define MAX_BESTANDEN 16

static char map_namen[MAX_MAPPEN][24] = { "start" };
static int aantal_mappen = 1;
static int huidige_map = 0;             /* 0 = startmap */

static struct {
    int map;
    int actief;
    char naam[24];
    char inhoud[64];
} bestanden_lijst[MAX_BESTANDEN];

/* Haal het eerste woord uit arg; geef de rest terug (na de spaties) */
static const char *eerste_woord(const char *arg, char *woord, int max)
{
    int i = 0;
    while (arg[i] && arg[i] != ' ' && i < max - 1) {
        woord[i] = arg[i];
        i++;
    }
    woord[i] = '\0';
    const char *rest = arg + i;
    while (*rest == ' ')
        rest++;
    return rest;
}

static int zoek_map(const char *naam)
{
    for (int i = 0; i < aantal_mappen; i++)
        if (str_equal_ci(map_namen[i], naam))
            return i;
    return -1;
}

static int zoek_bestand(const char *naam)
{
    for (int i = 0; i < MAX_BESTANDEN; i++)
        if (bestanden_lijst[i].actief &&
            bestanden_lijst[i].map == huidige_map &&
            str_equal_ci(bestanden_lijst[i].naam, naam))
            return i;
    return -1;
}

/* Hulpfuncties voor de grafische Bestanden-app */
static int gfx_aantal_mappen(void) { return aantal_mappen; }
static int gfx_huidige_map(void) { return huidige_map; }
static const char *gfx_map_naam(int i)
{
    return (i >= 0 && i < aantal_mappen) ? map_namen[i] : "";
}
static void gfx_ga_naar_map(int i)
{
    if (i >= 0 && i < aantal_mappen)
        huidige_map = i;
}
static int gfx_aantal_bestanden(void)
{
    int aantal = 0;
    for (int i = 0; i < MAX_BESTANDEN; i++)
        if (bestanden_lijst[i].actief &&
            bestanden_lijst[i].map == huidige_map)
            aantal++;
    return aantal;
}
static int gfx_bestand_index(int nth)
{
    for (int i = 0; i < MAX_BESTANDEN; i++)
        if (bestanden_lijst[i].actief &&
            bestanden_lijst[i].map == huidige_map && nth-- == 0)
            return i;
    return -1;
}
static const char *gfx_bestand_naam(int idx)
{
    return (idx >= 0 && idx < MAX_BESTANDEN)
               ? bestanden_lijst[idx].naam : "";
}
static const char *gfx_bestand_inhoud(int idx)
{
    return (idx >= 0 && idx < MAX_BESTANDEN)
               ? bestanden_lijst[idx].inhoud : "";
}

static void toon_pad(void)
{
    print("start");
    if (huidige_map != 0) {
        put_char('/');
        print(map_namen[huidige_map]);
    }
}

static void map_maken(const char *arg)
{
    char naam[24];
    char buf[24];
    if (!arg || !*arg) {
        print("Hoe moet de map heten? ");
        lees_regel(buf, sizeof(buf));
        arg = buf;
    }
    eerste_woord(arg, naam, sizeof(naam));
    if (!*naam) {
        print("Geen naam ingevuld. Bijvoorbeeld: map documenten\n");
        return;
    }
    if (zoek_map(naam) >= 0) {
        print("Map '");
        print(naam);
        print("' bestaat al. Typ 'ga ");
        print(naam);
        print("' om erin te gaan.\n");
        return;
    }
    if (aantal_mappen >= MAX_MAPPEN) {
        print("Je hebt al ");
        print_number(MAX_MAPPEN);
        print(" mappen, dat is het maximum.\n");
        return;
    }
    kopieer_tekst(map_namen[aantal_mappen], naam,
                  sizeof(map_namen[aantal_mappen]));
    aantal_mappen++;
    print("Map gemaakt: start/");
    print(naam);
    print("\nErin gaan kan met: ga ");
    print(naam);
    put_char('\n');
}

static void mappen(void)
{
    print("Je mappen (* = waar je nu bent):\n");
    for (int i = 0; i < aantal_mappen; i++) {
        int aantal = 0;
        for (int j = 0; j < MAX_BESTANDEN; j++)
            if (bestanden_lijst[j].actief && bestanden_lijst[j].map == i)
                aantal++;
        print(i == huidige_map ? " * " : "   ");
        print(map_namen[i]);
        print(" (");
        print_number(aantal);
        print(aantal == 1 ? " bestand)\n" : " bestanden)\n");
    }
    print("Nieuwe map: map <naam>, erin gaan: ga <naam>\n");
}

static void waar(void)
{
    print("Je bent in map: ");
    toon_pad();
    put_char('\n');
}

static void ga(const char *arg)
{
    char naam[24];
    if (!arg || !*arg) {
        print("Waar wil je heen? Bijvoorbeeld: ga documenten\n");
        print("Of typ 'ga terug' voor de startmap.\n");
        return;
    }
    eerste_woord(arg, naam, sizeof(naam));
    if (str_equal_ci(naam, "terug") || str_equal_ci(naam, "start")) {
        if (huidige_map == 0) {
            print("Je bent al in de startmap, ");
            print(gebruikersnaam);
            print(".\n");
            return;
        }
        huidige_map = 0;
        print("Terug in map: ");
        toon_pad();
        put_char('\n');
        return;
    }
    int map = zoek_map(naam);
    if (map < 0) {
        print("Map '");
        print(naam);
        print("' bestaat nog niet.\nMaak hem met: map ");
        print(naam);
        print("\nOf typ 'mappen' om je mappen te zien.\n");
        return;
    }
    huidige_map = map;
    print("Je bent nu in map: ");
    toon_pad();
    put_char('\n');
}

static void bestand(const char *arg)
{
    char naam[24];
    const char *tekst = arg ? eerste_woord(arg, naam, sizeof(naam)) : "";
    if (!*naam || !*tekst) {
        print("Zo bewaar je een bestand: bestand <naam> <tekst>\n");
        print("Bijvoorbeeld: bestand brief Hallo Geert!\n");
        return;
    }
    int plek = zoek_bestand(naam);
    int nieuw = (plek < 0);
    if (nieuw) {
        for (int i = 0; i < MAX_BESTANDEN; i++)
            if (!bestanden_lijst[i].actief) {
                plek = i;
                break;
            }
        if (plek < 0) {
            print("Je hebt al ");
            print_number(MAX_BESTANDEN);
            print(" bestanden, dat is het maximum.\n");
            print("Wis er eerst een met: wis bestand <naam>\n");
            return;
        }
    }
    bestanden_lijst[plek].map = huidige_map;
    bestanden_lijst[plek].actief = 1;
    kopieer_tekst(bestanden_lijst[plek].naam, naam,
                  sizeof(bestanden_lijst[plek].naam));
    kopieer_tekst(bestanden_lijst[plek].inhoud, tekst,
                  sizeof(bestanden_lijst[plek].inhoud));
    print(nieuw ? "Bestand bewaard: " : "Bestand bijgewerkt: ");
    toon_pad();
    put_char('/');
    print(bestanden_lijst[plek].naam);
    print("\nLezen kan met: lees ");
    print(bestanden_lijst[plek].naam);
    put_char('\n');
}

static void bestanden(void)
{
    int aantal = 0;
    for (int i = 0; i < MAX_BESTANDEN; i++)
        if (bestanden_lijst[i].actief &&
            bestanden_lijst[i].map == huidige_map)
            aantal++;
    if (aantal == 0) {
        print("Map ");
        toon_pad();
        print(" is leeg, ");
        print(gebruikersnaam);
        print(".\nBewaar een bestand met: bestand <naam> <tekst>\n");
        return;
    }
    print("Bestanden in ");
    toon_pad();
    print(":\n");
    for (int i = 0; i < MAX_BESTANDEN; i++) {
        if (!bestanden_lijst[i].actief ||
            bestanden_lijst[i].map != huidige_map)
            continue;
        print("  ");
        print(bestanden_lijst[i].naam);
        print(" (");
        print_number(str_len(bestanden_lijst[i].inhoud));
        print(" tekens)\n");
    }
    print("Lezen kan met: lees <naam>\n");
}

static void lees(const char *arg)
{
    char naam[24];
    if (!arg || !*arg) {
        print("Welk bestand wil je lezen? Bijvoorbeeld: lees brief\n");
        print("Typ 'bestanden' om te zien wat er in ");
        toon_pad();
        print(" staat.\n");
        return;
    }
    eerste_woord(arg, naam, sizeof(naam));
    int plek = zoek_bestand(naam);
    if (plek < 0) {
        print("Bestand '");
        print(naam);
        print("' staat niet in ");
        toon_pad();
        print(".\nTyp 'bestanden' om te zien wat er wel staat.\n");
        return;
    }
    print(bestanden_lijst[plek].naam);
    print(":\n");
    print(bestanden_lijst[plek].inhoud);
    put_char('\n');
}

static void wis_bestand(const char *arg)
{
    char naam[24];
    if (!arg || !*arg) {
        print("Welk bestand wil je wissen?\n");
        print("Bijvoorbeeld: wis bestand brief\n");
        return;
    }
    eerste_woord(arg, naam, sizeof(naam));
    int plek = zoek_bestand(naam);
    if (plek < 0) {
        print("Bestand '");
        print(naam);
        print("' staat niet in ");
        toon_pad();
        print(", dus niets gewist.\n");
        return;
    }
    bestanden_lijst[plek].actief = 0;
    print("Bestand gewist: ");
    toon_pad();
    put_char('/');
    print(naam);
    put_char('\n');
}


/* --- Eigen programma's (nieuwe reeks les 18 van 20) ---
 * Een eigen programma is een bestand met .programma
 * erachter in de huidige map, met commando's gescheiden
 * door puntkomma's. Maken:
 *   maak programma ochtend zeg Goeiemorgen; vandaag
 * Draaien: draai ochtend (of start ochtend, of kies
 * het in Spotlight via ZOEK in de menubalk).
 * 'eigenprogrammas' toont de lijst. Met 'bewaar'
 * gaan ze mee op schijf, want het zijn gewone
 * bestanden. Veiligheid: een eigen programma mag
 * geen slotcode zetten, niet herstarten, geen
 * grafisch/netwerk/interactief commando starten en
 * zichzelf niet eindeloos opnieuw draaien (maximaal
 * 2 diep). Eerlijk: dit zijn reeksen commando's die
 * Alissa regel voor regel uitvoert, nog geen losse
 * machinecode zoals echte programma's op een iMac. */
static int eigen_is_programma_naam(const char *naam)
{
    int lengte = str_len(naam);
    const char *staart = ".programma";
    if (lengte <= 10)
        return 0;
    for (int i = 0; i < 10; i++)
        if (klein(naam[lengte - 10 + i]) != staart[i])
            return 0;
    return 1;
}
static int gfx_eigen_aantal(void)
{
    int aantal = 0;
    for (int i = 0; i < MAX_BESTANDEN; i++)
        if (bestanden_lijst[i].actief &&
            bestanden_lijst[i].map == huidige_map &&
            eigen_is_programma_naam(bestanden_lijst[i].naam))
            aantal++;
    return aantal;
}
static const char *gfx_eigen_naam(int nth)
{
    for (int i = 0; i < MAX_BESTANDEN; i++)
        if (bestanden_lijst[i].actief &&
            bestanden_lijst[i].map == huidige_map &&
            eigen_is_programma_naam(bestanden_lijst[i].naam) &&
            nth-- == 0)
            return bestanden_lijst[i].naam;
    return "";
}
static const char *gfx_eigen_inhoud(int nth)
{
    for (int i = 0; i < MAX_BESTANDEN; i++)
        if (bestanden_lijst[i].actief &&
            bestanden_lijst[i].map == huidige_map &&
            eigen_is_programma_naam(bestanden_lijst[i].naam) &&
            nth-- == 0)
            return bestanden_lijst[i].inhoud;
    return "";
}
static int gfx_eigen_wis(int nth)
{
    for (int i = 0; i < MAX_BESTANDEN; i++)
        if (bestanden_lijst[i].actief &&
            bestanden_lijst[i].map == huidige_map &&
            eigen_is_programma_naam(bestanden_lijst[i].naam) &&
            nth-- == 0) {
            bestanden_lijst[i].actief = 0;
            return 1;
        }
    return 0;
}
static int eigen_naam_ok(const char *naam)
{
    int lengte = str_len(naam);
    if (lengte < 2 || lengte > 12)
        return 0;
    if (!((naam[0] >= 'a' && naam[0] <= 'z') ||
          (naam[0] >= 'A' && naam[0] <= 'Z')))
        return 0;
    for (int i = 1; naam[i]; i++) {
        char c = naam[i];
        if (!((c >= 'a' && c <= 'z') ||
              (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') || c == '-'))
            return 0;
    }
    return 1;
}
static void eigen_bestandsnaam(const char *naam, char *uit, int max)
{
    int n = 0;
    while (naam[n] && n < max - 11) {
        uit[n] = naam[n];
        n++;
    }
    const char *staart = ".programma";
    for (int i = 0; staart[i] && n < max - 1; i++)
        uit[n++] = staart[i];
    uit[n] = '\0';
}
static int eigen_commando_ok(const char *cmd)
{
    char woord[24];
    eerste_woord(cmd, woord, sizeof(woord));
    static const char *const verboden[] = {
        "slot", "wachtwoord", "herstart", "instellingen",
        "grafisch", "muis", "programma's", "programmas",
        "launchpad", "apps", "missie", "spotlight",
        "zoekprogramma", "monitor", "activiteit",
        "taakbeheer", "winkel", "appstore",
        "bibliotheek", "mijnapps", "studio",
        "centrum", "bedieningspaneel",
        "programmawinkel", "installeer", "verwijder",
        "verwijderprogramma", "browser", "open", "veilig",
        "internet", "netwerk", "dns", "zoek", "spel",
        "stopwatch", "timer", "maak", "maakprogramma",
        "geschiedenis", "historiek", "opnieuw", "start",
        "wis", "logo", "coldmania", "bureaublad",
        "werkplek", "hernoem", "kopieerprogramma",
        "backupprogramma", "herstelprogramma",
        "exporteer", "importeer", "maakcode",
        "draaicode", "later", "snelstart", "code",
        "debugcode", "codeinfo", "kopieercode",
        "wiscode", "startvolgorde", "versieprogramma",
        "beschrijfprogramma", "vergelijkprogramma",
        "samenvoegprogramma", "willekeurigprogramma",
        "telprogramma", "langsteprogramma",
        "kortsteprogramma", "alfabetischprogramma",
        "vindcode", "telcode", "langstecode",
        "draaialleprogrammas", "wisalleprogrammas",
        "programmarapport", 0
    };
    if (!*woord)
        return 1;               /* lege regel overslaan */
    for (int i = 0; verboden[i]; i++)
        if (str_equal_ci(woord, verboden[i]))
            return 0;
    return 1;
}
static int eigen_regels_ok(const char *regels)
{
    char kopie[64];
    kopieer_tekst(kopie, regels, sizeof(kopie));
    int begin = 0;
    for (int i = 0; ; i++) {
        if (kopie[i] == ';' || kopie[i] == '\0') {
            char einde = kopie[i];
            kopie[i] = '\0';
            const char *regel = kopie + begin;
            while (*regel == ' ')
                regel++;
            if (*regel && !eigen_commando_ok(regel))
                return 0;
            if (!einde)
                break;
            begin = i + 1;
        }
    }
    return 1;
}
/* --- Variabelen en herhalen (les 2 van 10) ---
 * Een programma kan nu iets onthouden en herhalen,
 * zoals echte programma's:
 *   zet naam = Geert; zeg Hallo $naam
 *   herhaal 3 zeg Hoera
 * 'zet' en 'herhaal' kunnen ook los in tekst, en
 * 'variabelen' toont wat Alissa onthoudt (maximaal
 * 8, alleen deze sessie). Een onbekende $naam blijft
 * letterlijk staan, zodat je de fout ziet. Herhaal
 * kan 1 tot 10 keer en mag geen verboden commando
 * of opnieuw 'herhaal' bevatten. */
#define MAX_VARIABELEN 8
/* Meegegeven woord bij 'draai groet Alissa' (les 5):
 * in het programma wordt $1 dat woord. */
static char programma_argument[33];
static char var_namen[MAX_VARIABELEN][13];
static char var_waarden[MAX_VARIABELEN][33];
static int aantal_variabelen = 0;
static const char *variabele_zoek(const char *naam)
{
    for (int i = 0; i < aantal_variabelen; i++)
        if (str_equal_ci(naam, var_namen[i]))
            return var_waarden[i];
    return 0;
}
static void variabele_uitbreiden(const char *in, char *uit,
                                 int max)
{
    int n = 0;
    for (int i = 0; in[i] && n < max - 1; i++) {
        if (in[i] == '$' && in[i + 1] == '1' &&
            programma_argument[0]) {
            for (int k = 0; programma_argument[k] &&
                 n < max - 1; k++)
                uit[n++] = programma_argument[k];
            i++;
            continue;
        }
        if (in[i] == '$' &&
            ((in[i + 1] >= 'a' && in[i + 1] <= 'z') ||
             (in[i + 1] >= 'A' && in[i + 1] <= 'Z'))) {
            char naam[13];
            int j = 0;
            while (j < 12 &&
                   ((in[i + 1 + j] >= 'a' &&
                     in[i + 1 + j] <= 'z') ||
                    (in[i + 1 + j] >= 'A' &&
                     in[i + 1 + j] <= 'Z') ||
                    (in[i + 1 + j] >= '0' &&
                     in[i + 1 + j] <= '9') ||
                    in[i + 1 + j] == '-')) {
                naam[j] = in[i + 1 + j];
                j++;
            }
            naam[j] = '\0';
            const char *waarde = variabele_zoek(naam);
            if (waarde) {
                for (int k = 0; waarde[k] && n < max - 1; k++)
                    uit[n++] = waarde[k];
                i += j;
                continue;
            }
        }
        uit[n++] = in[i];
    }
    uit[n] = '\0';
}
/* --- Rekenen in programma's (les 7 van 10) ---
 * Een programma kan nu zelf rekenen, zoals echte
 * programma's:
 *   zet score = 5 + 3; zeg Score: $score
 *   zet score = $score + 1
 *   als $score > 5 zeg Goed; anders zeg Jammer
 * Alleen hele getallen met + - * x / (delen door
 * nul en te grote getallen weigert Alissa netjes).
 * Tekst blijft gewoon tekst: zet naam = Geert. */
static int som_uitrekenen(const char *tekst, int *uit)
{
    const char *p = tekst;
    int a, b;
    if (!lees_getal(&p, &a) || a > 99999 || a < -99999)
        return 0;
    while (*p == ' ')
        p++;
    if (!*p) {                  /* gewoon een getal */
        *uit = a;
        return 1;
    }
    char op = *p;
    if (op == 'x' || op == 'X')
        op = '*';
    if (op != '+' && op != '-' && op != '*' && op != '/')
        return 0;
    p++;
    if (!lees_getal(&p, &b) || b > 99999 || b < -99999)
        return 0;
    while (*p == ' ')
        p++;
    if (*p)
        return 0;               /* rommel erachter */
    if (op == '+')
        *uit = a + b;
    else if (op == '-')
        *uit = a - b;
    else if (op == '*')
        *uit = a * b;
    else if (b == 0)
        return 0;               /* delen door nul */
    else
        *uit = a / b;
    return 1;
}
static int tekst_is_getal(const char *tekst, int *uit)
{
    const char *p = tekst;
    int waarde;
    if (!lees_getal(&p, &waarde))
        return 0;
    while (*p == ' ')
        p++;
    if (*p)
        return 0;
    *uit = waarde;
    return 1;
}
static void zet_commando(const char *arg)
{
    char naam[24];
    const char *rest = arg ? eerste_woord(arg, naam,
                                          sizeof(naam))
                           : "";
    while (*rest == ' ' || *rest == '=')
        rest++;
    if (str_equal_ci(naam, "wis")) {
        char wis_naam[24];
        eerste_woord(rest, wis_naam, sizeof(wis_naam));
        for (int i = 0; i < aantal_variabelen; i++)
            if (str_equal_ci(wis_naam, var_namen[i])) {
                for (int j = i; j < aantal_variabelen - 1; j++) {
                    kopieer_tekst(var_namen[j], var_namen[j + 1],
                                  sizeof(var_namen[j]));
                    kopieer_tekst(var_waarden[j],
                                  var_waarden[j + 1],
                                  sizeof(var_waarden[j]));
                }
                aantal_variabelen--;
                print("Variabele gewist: ");
                print(wis_naam);
                print("\n");
                return;
            }
        print("Die variabele ken ik niet, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    if (!eigen_naam_ok(naam) || !*rest ||
        str_len(rest) > 32) {
        print("Zo onthoudt Alissa iets:\n");
        print("zet naam = Geert\n");
        print("Daarna: zeg Hallo $naam\n");
        print("Rekenen kan ook: zet score = 5 + 3\n");
        print("Naam 2 tot 12 tekens, waarde maximaal 32.\n");
        return;
    }
    for (int i = 0; rest[i]; i++)
        if (rest[i] == '|' || rest[i] == ';') {
            print("Een | of ; mag niet in een waarde, ");
            print(gebruikersnaam);
            print(".\n");
            return;
        }
    /* $score erin vullen en een som meteen
     * uitrekenen (les 7): zet score = $score + 1 */
    char uitgebreid[64];
    variabele_uitbreiden(rest, uitgebreid,
                         sizeof(uitgebreid));
    char waarde[33];
    int uitkomst, gerekend = 0;
    if (som_uitrekenen(uitgebreid, &uitkomst) &&
        str_len(uitgebreid) > 1) {
        voeg_getal_toe(waarde, 0, uitkomst);
        gerekend = 1;
    } else {
        kopieer_tekst(waarde, uitgebreid, sizeof(waarde));
    }
    int plek = -1;
    for (int i = 0; i < aantal_variabelen; i++)
        if (str_equal_ci(naam, var_namen[i]))
            plek = i;
    if (plek < 0) {
        if (aantal_variabelen >= MAX_VARIABELEN) {
            print("Ik onthoud al 8 variabelen, ");
            print(gebruikersnaam);
            print(".\nWis er een: zet wis <naam>\n");
            return;
        }
        plek = aantal_variabelen++;
    }
    kopieer_tekst(var_namen[plek], naam,
                  sizeof(var_namen[plek]));
    kopieer_tekst(var_waarden[plek], waarde,
                  sizeof(var_waarden[plek]));
    print(naam);
    print(" = ");
    print(waarde);
    if (gerekend) {
        print(" (");
        print(uitgebreid);
        print(" uitgerekend)");
    }
    print(" (onthouden, typ 'variabelen')\n");
}
static void variabelen_lijst(void)
{
    if (!aantal_variabelen) {
        print("Nog geen variabelen, ");
        print(gebruikersnaam);
        print(".\nProbeer: zet naam = Geert\n");
        print("Daarna: zeg Hallo $naam\n");
        return;
    }
    print("Variabelen die Alissa onthoudt:\n");
    for (int i = 0; i < aantal_variabelen; i++) {
        print("  $");
        print(var_namen[i]);
        print(" = ");
        print(var_waarden[i]);
        print("\n");
    }
    print("Wissen kan met: zet wis <naam>\n");
}
static void herhaal_commando(const char *arg)
{
    char getal[24] = "";
    const char *rest = arg ? eerste_woord(arg, getal,
                                          sizeof(getal))
                           : "";
    int aantal = 0;
    for (int i = 0; getal[i]; i++) {
        if (getal[i] < '0' || getal[i] > '9') {
            aantal = -1;
            break;
        }
        aantal = aantal * 10 + (getal[i] - '0');
    }
    char woord[24];
    eerste_woord(rest, woord, sizeof(woord));
    if (aantal < 1 || aantal > 10 || !*rest ||
        str_equal_ci(woord, "herhaal") ||
        !eigen_commando_ok(rest)) {
        print("Zo herhaal je iets (1 tot 10 keer):\n");
        print("herhaal 3 zeg Hoera\n");
        print("Geen slot, herstart, grafisch, netwerk\n");
        print("of opnieuw herhaal erin.\n");
        return;
    }
    for (int i = 0; i < aantal; i++) {
        char uitgebreid[96];
        variabele_uitbreiden(rest, uitgebreid,
                             sizeof(uitgebreid));
        voer_commando_uit(uitgebreid);
    }
}
/* --- Kiezen met als/anders (les 6 van 10) ---
 * Een programma kan nu zelf kiezen, zoals echte
 * programma's:
 *   maak programma keuze als $1 = ja zeg Goed zo;
 *                        anders zeg Jammer
 *   draai keuze ja      -> Goed zo
 *   draai keuze nee     -> Jammer
 * 'als <woord> = <woord> <commando>' voert het
 * commando alleen uit als de woorden gelijk zijn
 * (hoofdletters tellen niet). De volgende regel
 * 'anders <commando>' doet het omgekeerde. Los in
 * tekst kan het ook. Geen verboden commando en
 * geen opnieuw als/anders/herhaal erin. */
static int als_laatste = -1;  /* -1 nog geen, 0 nee, 1 ja */
static int als_commando_ok(const char *cmd)
{
    char woord[24];
    eerste_woord(cmd, woord, sizeof(woord));
    return *woord && eigen_commando_ok(cmd) &&
           !str_equal_ci(woord, "als") &&
           !str_equal_ci(woord, "anders") &&
           !str_equal_ci(woord, "herhaal") &&
           !str_equal_ci(woord, "zolang");
}
static void als_uitleg(void)
{
    print("Zo kiest een programma zelf:\n");
    print("als $1 = ja zeg Goed zo; anders zeg Jammer\n");
    print("Groter/kleiner kan ook (les 7):\n");
    print("zet score = 5 + 3\n");
    print("als $score > 5 zeg Goed; anders zeg Jammer\n");
    print("Ook <, >= en <=, of groter/kleiner dan.\n");
    print("In een programma: maak programma keuze\n");
    print("als $1 = ja zeg Goed zo; anders zeg Jammer\n");
    print("Daarna: draai keuze ja  of  draai keuze nee\n");
}
/* Voorwaarde lezen en uitrekenen, gedeeld door
 * 'als' (les 6) en 'zolang' (les 9):
 *   $score < 3 <commando>
 * Geeft 1 als het klopt, 0 als het niet klopt,
 * -1 bij een foute regel en -2 als groter/kleiner
 * met woorden in plaats van getallen geprobeerd
 * wordt. Het commando erachter komt in *rest. */
static int voorwaarde_evalueer(const char *uitgebreid,
                               const char **rest)
{
    /* Links, teken (= > < >= <= of groter/kleiner
     * dan) en rechts eruit halen; spaties rond het
     * teken mogen, maar hoeven niet. */
    char links[24], rechts[24];
    const char *p = uitgebreid;
    int n = 0;
    while (*p && *p != ' ' && *p != '=' && *p != '>' &&
           *p != '<' && n < 23)
        links[n++] = *p++;
    links[n] = '\0';
    while (*p == ' ')
        p++;
    int teken = 0;              /* 0 =  1 >  2 <  3 >=  4 <= */
    if (p[0] == '>' && p[1] == '=') {
        teken = 3;
        p += 2;
    } else if (p[0] == '<' && p[1] == '=') {
        teken = 4;
        p += 2;
    } else if (*p == '>') {
        teken = 1;
        p++;
    } else if (*p == '<') {
        teken = 2;
        p++;
    } else if (*p == '=') {
        p++;
    } else {
        char woord[24];
        const char *na = eerste_woord(p, woord,
                                      sizeof(woord));
        if (str_equal_ci(woord, "groter") ||
            str_equal_ci(woord, "kleiner")) {
            teken = str_equal_ci(woord, "groter") ? 1 : 2;
            p = na;
            while (*p == ' ')
                p++;
            char dan[24];
            const char *na_dan = eerste_woord(p, dan,
                                              sizeof(dan));
            if (str_equal_ci(dan, "dan"))
                p = na_dan;
        }
    }
    while (*p == ' ')
        p++;
    n = 0;
    while (*p && *p != ' ' && n < 23)
        rechts[n++] = *p++;
    rechts[n] = '\0';
    while (*p == ' ')
        p++;
    *rest = p;
    if (!*links || !*rechts || !*p)
        return -1;
    int lgetal, rgetal;
    int beide_getal = tekst_is_getal(links, &lgetal) &&
                      tekst_is_getal(rechts, &rgetal);
    if (teken && !beide_getal)
        return -2;
    if (teken == 1)
        return lgetal > rgetal;
    if (teken == 2)
        return lgetal < rgetal;
    if (teken == 3)
        return lgetal >= rgetal;
    if (teken == 4)
        return lgetal <= rgetal;
    if (beide_getal)
        return lgetal == rgetal;
    return str_equal_ci(links, rechts) ? 1 : 0;
}
static void als_commando(const char *arg)
{
    char uitgebreid[96];
    variabele_uitbreiden(arg ? arg : "", uitgebreid,
                         sizeof(uitgebreid));
    const char *rest;
    int uitkomst = voorwaarde_evalueer(uitgebreid, &rest);
    if (uitkomst == -2) {
        als_laatste = -1;
        print("Groter/kleiner kan alleen met getallen, ");
        print(gebruikersnaam);
        print(".\n");
        als_uitleg();
        return;
    }
    if (uitkomst < 0 || !als_commando_ok(rest)) {
        als_laatste = -1;
        als_uitleg();
        return;
    }
    als_laatste = uitkomst;
    if (als_laatste)
        voer_commando_uit(rest);
}
static void anders_commando(const char *arg)
{
    char uitgebreid[96];
    variabele_uitbreiden(arg ? arg : "", uitgebreid,
                         sizeof(uitgebreid));
    if (als_laatste < 0) {
        print("Anders kan alleen na een als-regel, ");
        print(gebruikersnaam);
        print(".\n");
        als_uitleg();
        return;
    }
    int doen = als_laatste == 0;
    als_laatste = -1;
    if (!als_commando_ok(uitgebreid)) {
        als_uitleg();
        return;
    }
    if (doen)
        voer_commando_uit(uitgebreid);
}

/* --- Doorgaan met zolang (les 9 van 10) ---
 * Een programma kan nu doorgaan zolang iets
 * klopt, zoals echte programma's:
 *   maak programma tel zet sc = 0;
 *     zolang $sc < 3 zet sc = $sc + 1; zeg Klaar: $sc
 *   draai tel  -> sc wordt 1, 2 en 3.
 * Los in tekst kan het ook. Maximaal 10 keer,
 * zodat een programma nooit eindeloos blijft
 * draaien; daarna stopt Alissa en zegt ze dat.
 * Geen verboden commando en geen opnieuw
 * zolang/herhaal/als/anders erin. */
static void zolang_uitleg(void)
{
    print("Zo gaat een programma door zolang iets klopt:\n");
    print("zet score = 0\n");
    print("zolang $score < 3 zet score = $score + 1\n");
    print("Ook =, >, >= en <= kunnen, of groter/kleiner\n");
    print("dan. Maximaal 10 keer, daarna stopt Alissa.\n");
    print("In een programma: maak programma tel\n");
    print("zet sc = 0; zolang $sc < 3 zet sc = $sc + 1;\n");
    print("zeg Klaar: $sc\n");
    print("Daarna: draai tel\n");
}
static void zolang_commando(const char *arg)
{
    int gedaan = 0;
    for (;;) {
        /* Elke keer opnieuw invullen: $score is
         * intussen misschien veranderd. */
        char uitgebreid[96];
        variabele_uitbreiden(arg ? arg : "", uitgebreid,
                             sizeof(uitgebreid));
        const char *rest;
        int uitkomst = voorwaarde_evalueer(uitgebreid,
                                           &rest);
        if (uitkomst == -2) {
            print("Groter/kleiner kan alleen met "
                  "getallen, ");
            print(gebruikersnaam);
            print(".\n");
            zolang_uitleg();
            return;
        }
        if (uitkomst < 0 || !als_commando_ok(rest)) {
            zolang_uitleg();
            return;
        }
        if (!uitkomst)
            break;
        if (gedaan >= 10) {
            print("Stop: zolang deed het al 10 keer en\n");
            print("het klopt nog altijd, ");
            print(gebruikersnaam);
            print(".\nZo blijft een programma nooit\n");
            print("eindeloos draaien.\n");
            return;
        }
        voer_commando_uit(rest);
        gedaan++;
    }
    print("Zolang klaar: ");
    print_number(gedaan);
    print(gedaan == 1 ? " keer gedaan.\n"
                      : " keer gedaan.\n");
}

/* --- Programma's vragen iets (les 8 van 10) ---
 * Een programma kan nu iets vragen en met het
 * antwoord verder werken, zoals echte programma's:
 *   maak programma groet2 vraag naam Hoe heet je?;
 *                         zeg Hallo $naam
 *   draai groet2  -> Alissa vraagt, jij typt, en
 *                    $naam is je antwoord.
 * Los in tekst kan het ook. Antwoord maximaal 32
 * tekens, geen | of ; erin. */
static void vraag_commando(const char *arg)
{
    char naam[24];
    const char *rest = arg ? eerste_woord(arg, naam,
                                          sizeof(naam))
                           : "";
    while (*rest == ' ')
        rest++;
    if (!eigen_naam_ok(naam) || !*rest ||
        str_len(rest) > 48) {
        print("Zo vraagt een programma iets:\n");
        print("vraag naam Hoe heet je?\n");
        print("Daarna: zeg Hallo $naam\n");
        print("In een programma: maak programma groet2\n");
        print("vraag naam Hoe heet je?; zeg Hallo $naam\n");
        return;
    }
    char uitgebreid[64];
    variabele_uitbreiden(rest, uitgebreid,
                         sizeof(uitgebreid));
    print(uitgebreid);
    print("\n> ");
    char antwoord[33];
    lees_regel(antwoord, sizeof(antwoord));
    if (!*antwoord) {
        print("Geen antwoord, dus niks onthouden, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    for (int i = 0; antwoord[i]; i++)
        if (antwoord[i] == '|' || antwoord[i] == ';') {
            print("Een | of ; mag niet in een antwoord, ");
            print(gebruikersnaam);
            print(".\n");
            return;
        }
    char samen[64];
    int n = 0;
    while (naam[n] && n < 20) { samen[n] = naam[n]; n++; }
    const char *midden = " = ";
    for (int i = 0; midden[i] && n < 63; i++)
        samen[n++] = midden[i];
    for (int i = 0; antwoord[i] && n < 63; i++)
        samen[n++] = antwoord[i];
    samen[n] = '\0';
    zet_commando(samen);
}
static void eigen_programma_maak(const char *arg)
{
    char naam[24];
    const char *regels = arg ? eerste_woord(arg, naam, sizeof(naam))
                             : "";
    if (!eigen_naam_ok(naam) || !*regels) {
        print("Zo maak je een eigen programma:\n");
        print("maak programma ochtend zeg Hallo; vandaag\n");
        print("Naam: 2 tot 12 letters/cijfers, daarna de\n");
        print("commando's met puntkomma's ertussen.\n");
        print("$1 is het woord bij draaien: draai groet Alissa\n");
        return;
    }
    if (str_len(regels) >= 64) {
        print("Dat programma is te lang, ");
        print(gebruikersnaam);
        print(" (maximaal 63 tekens).\n");
        print("Maak het korter, bijvoorbeeld:\n");
        print("maak programma ochtend zeg Hallo; vandaag\n");
        return;
    }
    for (int i = 0; regels[i]; i++) {
        if (regels[i] == '|') {
            print("Een | mag niet in een programma, ");
            print(gebruikersnaam);
            print(" (past niet in de opslag).\n");
            return;
        }
    }
    if (!eigen_regels_ok(regels)) {
        print("Dat mag niet in een eigen programma, ");
        print(gebruikersnaam);
        print(".\nGeen slot, herstart, grafisch, netwerk\n");
        print("of interactief commando. Probeer:\n");
        print("maak programma ochtend zeg Hallo; vandaag\n");
        return;
    }
    char bestandsnaam[24];
    eigen_bestandsnaam(naam, bestandsnaam, sizeof(bestandsnaam));
    int plek = zoek_bestand(bestandsnaam);
    int nieuw = plek < 0;
    if (nieuw) {
        for (int i = 0; i < MAX_BESTANDEN; i++)
            if (!bestanden_lijst[i].actief) {
                plek = i;
                break;
            }
        if (plek < 0) {
            print("Je hebt al ");
            print_number(MAX_BESTANDEN);
            print(" bestanden, dat is het maximum.\n");
            print("Wis er eerst een met: wis bestand <naam>\n");
            return;
        }
    }
    bestanden_lijst[plek].map = huidige_map;
    bestanden_lijst[plek].actief = 1;
    kopieer_tekst(bestanden_lijst[plek].naam, bestandsnaam,
                  sizeof(bestanden_lijst[plek].naam));
    kopieer_tekst(bestanden_lijst[plek].inhoud, regels,
                  sizeof(bestanden_lijst[plek].inhoud));
    print(nieuw ? "Eigen programma gemaakt: "
                : "Eigen programma bijgewerkt: ");
    print(naam);
    print("\nDraaien kan met: draai ");
    print(naam);
    print("\nOf kies het in Spotlight (ZOEK in de\n");
    print("menubalk). 'bewaar' zet het op schijf.\n");
}
static void eigen_programma_lijst(void)
{
    int aantal = gfx_eigen_aantal();
    if (!aantal) {
        print("Nog geen eigen programma in ");
        toon_pad();
        print(", ");
        print(gebruikersnaam);
        print(".\nMaak er een met:\n");
        print("maak programma ochtend zeg Hallo; vandaag\n");
        return;
    }
    print("Je eigen programma's in ");
    toon_pad();
    print(":\n");
    for (int i = 0; i < aantal; i++) {
        const char *vol = gfx_eigen_naam(i);
        char naam[24];
        int lengte = str_len(vol) - 10;
        int j = 0;
        while (j < lengte && j < 23) {
            naam[j] = vol[j];
            j++;
        }
        naam[j] = '\0';
        print("  ");
        print(naam);
        print(" - draai ");
        print(naam);
        print("\n");
    }
    print("Maken kan met: maak programma <naam> <regels>\n");
    print("Woord meegeven kan ook: draai <naam> <woord> ($1)\n");
    print("Programma's draaien elkaar: zet draai <naam>\n");
    print("als regel in een ander programma.\n");
}
/* Voorbeeld uit Alissa Studio (les 2): maakt het
 * programma 'groet' met zet, $naam en herhaal.
 * 1 = gemaakt, 0 = stond er al, -1 = bestanden vol. */
static int gfx_studio_voorbeeld(void)
{
    if (zoek_bestand("groet.programma") >= 0)
        return 0;
    int plek = -1;
    for (int i = 0; i < MAX_BESTANDEN; i++)
        if (!bestanden_lijst[i].actief) {
            plek = i;
            break;
        }
    if (plek < 0)
        return -1;
    bestanden_lijst[plek].map = huidige_map;
    bestanden_lijst[plek].actief = 1;
    kopieer_tekst(bestanden_lijst[plek].naam,
                  "groet.programma",
                  sizeof(bestanden_lijst[plek].naam));
    kopieer_tekst(bestanden_lijst[plek].inhoud,
                  "zet naam = Geert; zeg Hallo $naam; "
                  "herhaal 3 zeg Hoera",
                  sizeof(bestanden_lijst[plek].inhoud));
    return 1;
}
/* Programma's draaien elkaar (les 10 van 10):
 * een regel 'draai groet' in een programma draait
 * dat andere programma, met woord als $1. Maximaal
 * 3 programma's tegelijk in elkaar, en een kring
 * (jezelf opnieuw draaien, ook via een ander
 * programma) stopt Alissa netjes. */
static int eigen_diepte = 0;
static char eigen_draaiende[3][24];
static void eigen_programma_draai(const char *arg)
{
    char naam[24];
    if (!arg || !*arg) {
        eigen_programma_lijst();
        return;
    }
    /* Achter de naam mag een woord mee (les 5):
     * 'draai groet Alissa' vult $1 in het programma. */
    const char *woord = eerste_woord(arg, naam, sizeof(naam));
    while (*woord == ' ')
        woord++;
    char bestandsnaam[24];
    if (eigen_is_programma_naam(naam))
        kopieer_tekst(bestandsnaam, naam, sizeof(bestandsnaam));
    else
        eigen_bestandsnaam(naam, bestandsnaam,
                           sizeof(bestandsnaam));
    int plek = zoek_bestand(bestandsnaam);
    if (plek < 0) {
        print("Eigen programma '");
        print(naam);
        print("' staat niet in ");
        toon_pad();
        print(", ");
        print(gebruikersnaam);
        print(".\nTyp 'eigenprogrammas' voor de lijst, of\n");
        print("maak het met: maak programma ");
        print(naam);
        print(" zeg Hallo; vandaag\n");
        return;
    }
    for (int i = 0; i < eigen_diepte; i++) {
        if (str_equal_ci(naam, eigen_draaiende[i])) {
            print("Stop: programma '");
            print(naam);
            print("' draait al, ");
            print(gebruikersnaam);
            print(".\nEen kring mag niet, zo blijft niks\n");
            print("eindeloos draaien.\n");
            return;
        }
    }
    if (eigen_diepte >= 3) {
        print("Stop: al 3 programma's in elkaar, ");
        print(gebruikersnaam);
        print(".\nMeer tegelijk draaien kan nog niet.\n");
        return;
    }
    char regels[64];
    kopieer_tekst(regels, bestanden_lijst[plek].inhoud,
                  sizeof(regels));
    char oud_argument[33];
    kopieer_tekst(oud_argument, programma_argument,
                  sizeof(oud_argument));
    kopieer_tekst(programma_argument, woord,
                  sizeof(programma_argument));
    print("Alissa draait je programma '");
    print(naam);
    if (programma_argument[0]) {
        print("' met woord '");
        print(programma_argument);
        print("' ($1):\n");
    } else {
        print("':\n");
    }
    kopieer_tekst(eigen_draaiende[eigen_diepte], naam,
                  sizeof(eigen_draaiende[0]));
    eigen_diepte++;
    als_laatste = -1;
    int begin = 0, gedaan = 0;
    for (int i = 0; ; i++) {
        if (regels[i] == ';' || regels[i] == '\0') {
            char einde = regels[i];
            regels[i] = '\0';
            char *regel = regels + begin;
            while (*regel == ' ')
                regel++;
            int lengte = str_len(regel);
            while (lengte > 0 && regel[lengte - 1] == ' ')
                regel[--lengte] = '\0';
            if (*regel) {
                char uitgebreid[96];
                variabele_uitbreiden(regel, uitgebreid,
                                     sizeof(uitgebreid));
                print("> ");
                print(uitgebreid);
                print("\n");
                char eerste[24];
                eerste_woord(regel, eerste, sizeof(eerste));
                if ((str_equal_ci(eerste, "herhaal") ||
                     str_equal_ci(eerste, "zolang")) &&
                    eigen_commando_ok(regel)) {
                    /* Ruw doorgeven (les 9): herhaal en
                     * zolang vullen $score elke keer
                     * opnieuw in, anders telt een
                     * teller maar een keer. */
                    voer_commando_uit(regel);
                    gedaan++;
                } else if (eigen_commando_ok(uitgebreid)) {
                    voer_commando_uit(uitgebreid);
                    gedaan++;
                } else {
                    print("Overgeslagen: dat mag niet in een\n");
                    print("eigen programma.\n");
                }
            }
            if (!einde)
                break;
            begin = i + 1;
        }
    }
    if (eigen_diepte == 1) {
        char melding[64];
        int mn = 0;
        mn = voeg_toe(melding, mn, "Programma ");
        mn = voeg_toe(melding, mn, naam);
        mn = voeg_toe(melding, mn, " is klaar");
        melding_voeg_toe(melding);
        recent_voeg_toe(naam);
        {
            char logregel[64];
            struct rtc lt;
            rtc_lees(&lt);
            int ln = voeg_twee_toe(logregel, 0, lt.hour);
            ln = voeg_toe(logregel, ln, ":");
            ln = voeg_twee_toe(logregel, ln, lt.min);
            ln = voeg_toe(logregel, ln, " ");
            ln = voeg_toe(logregel, ln, naam);
            ln = voeg_toe(logregel, ln, " klaar (");
            ln = voeg_getal_toe(logregel, ln, gedaan);
            ln = voeg_toe(logregel, ln, " commando's)");
            log_voeg_toe(logregel);
        }
    }
    eigen_diepte--;
    kopieer_tekst(programma_argument, oud_argument,
                  sizeof(programma_argument));
    print("Programma '");
    print(naam);
    print("' klaar (");
    print_number(gedaan);
    print(gedaan == 1 ? " commando).\n" : " commando's).\n");
}

/* --- Programmawinkel (nieuwe reeks les 20 van 20) ---
 * Installeren zet een echt eigen programma neer
 * (bestand .programma in de huidige map, zoals
 * les 18): Spotlight vindt het, 'draai ochtend'
 * voert het uit en 'bewaar' zet het op schijf.
 * Verwijderen haalt alleen een winkelprogramma
 * weg; een eigen programma met dezelfde naam maar
 * andere regels blijft staan. In tekst: 'winkel
 * lijst', 'installeer ochtend', 'verwijder
 * ochtend'. Eerlijk: programma's van commando's
 * die Alissa uitvoert, nog geen machinecode. */
static int winkel_zoek(const char *naam)
{
    for (int i = 0; i < AANTAL_WINKEL; i++)
        if (str_equal_ci(naam, winkel_namen[i]))
            return i;
    return -1;
}
static int winkel_plek(int i)
{
    char bestandsnaam[24];
    eigen_bestandsnaam(winkel_namen[i], bestandsnaam,
                       sizeof(bestandsnaam));
    return zoek_bestand(bestandsnaam);
}
static int gfx_winkel_geinstalleerd(int i)
{
    int plek = winkel_plek(i);
    return plek >= 0 &&
           str_equal_ci(bestanden_lijst[plek].inhoud,
                        winkel_regels[i]);
}
static int gfx_winkel_aantal_geinstalleerd(void)
{
    int aantal = 0;
    for (int i = 0; i < AANTAL_WINKEL; i++)
        if (gfx_winkel_geinstalleerd(i))
            aantal++;
    return aantal;
}
/* 1 = geinstalleerd, 0 = was er al, -1 = vol,
 * -2 = eigen programma met dezelfde naam */
static int gfx_winkel_installeer(int i)
{
    if (gfx_winkel_geinstalleerd(i))
        return 0;
    if (winkel_plek(i) >= 0)
        return -2;
    int plek = -1;
    for (int j = 0; j < MAX_BESTANDEN; j++)
        if (!bestanden_lijst[j].actief) {
            plek = j;
            break;
        }
    if (plek < 0)
        return -1;
    char bestandsnaam[24];
    eigen_bestandsnaam(winkel_namen[i], bestandsnaam,
                       sizeof(bestandsnaam));
    bestanden_lijst[plek].map = huidige_map;
    bestanden_lijst[plek].actief = 1;
    kopieer_tekst(bestanden_lijst[plek].naam, bestandsnaam,
                  sizeof(bestanden_lijst[plek].naam));
    kopieer_tekst(bestanden_lijst[plek].inhoud,
                  winkel_regels[i],
                  sizeof(bestanden_lijst[plek].inhoud));
    return 1;
}
static int gfx_winkel_verwijder(int i)
{
    if (!gfx_winkel_geinstalleerd(i))
        return 0;
    bestanden_lijst[winkel_plek(i)].actief = 0;
    return 1;
}
static void winkel_lijst(void)
{
    print("Programmawinkel van Alissa:\n");
    for (int i = 0; i < AANTAL_WINKEL; i++) {
        print("  ");
        print(winkel_namen[i]);
        print(gfx_winkel_geinstalleerd(i)
                  ? " [geinstalleerd] - "
                  : " - ");
        print(winkel_uitleg[i]);
        print("\n");
    }
    print("Installeren: installeer ochtend\n");
    print("Draaien: draai ochtend (of DRAAI in de winkel)\n");
    print("Verwijderen: verwijder ochtend\n");
    print("Grafisch kan ook: typ 'winkel' of klik\n");
    print("WINKEL in de menubalk. 'bewaar' zet\n");
    print("geinstalleerde programma's op schijf.\n");
}
static void winkel_installeer(const char *arg)
{
    char naam[24];
    eerste_woord(arg ? arg : "", naam, sizeof(naam));
    int i = winkel_zoek(naam);
    if (i < 0) {
        print("Dat programma staat niet in de winkel, ");
        print(gebruikersnaam);
        print(".\n");
        winkel_lijst();
        return;
    }
    int uitkomst = gfx_winkel_installeer(i);
    if (uitkomst == 1) {
        print("Geinstalleerd: ");
        print(winkel_namen[i]);
        print("\nDraaien kan met: draai ");
        print(winkel_namen[i]);
        print("\n'bewaar' zet het op schijf.\n");
    } else if (uitkomst == 0) {
        print(winkel_namen[i]);
        print(" was al geinstalleerd, ");
        print(gebruikersnaam);
        print(". Draaien kan met: draai ");
        print(winkel_namen[i]);
        print("\n");
    } else if (uitkomst == -2) {
        print("Er staat al een eigen programma '");
        print(winkel_namen[i]);
        print("' met andere regels, ");
        print(gebruikersnaam);
        print(".\nDat laat ik staan. Wis het eerst met:\n");
        print("wis bestand ");
        print(winkel_namen[i]);
        print(".programma\n");
    } else {
        print("Je bestanden zitten vol, ");
        print(gebruikersnaam);
        print(". Wis er eerst een.\n");
    }
}
static void winkel_verwijder(const char *arg)
{
    char naam[24];
    eerste_woord(arg ? arg : "", naam, sizeof(naam));
    int i = winkel_zoek(naam);
    if (i < 0) {
        print("Dat programma staat niet in de winkel, ");
        print(gebruikersnaam);
        print(".\n");
        winkel_lijst();
        return;
    }
    if (gfx_winkel_verwijder(i)) {
        print("Verwijderd: ");
        print(winkel_namen[i]);
        print("\nOpnieuw installeren kan met: installeer ");
        print(winkel_namen[i]);
        print("\n");
    } else if (winkel_plek(i) >= 0) {
        print("'");
        print(winkel_namen[i]);
        print("' is je eigen programma met andere\n");
        print("regels, dat verwijder ik niet uit de\n");
        print("winkel. Wis het zelf met: wis bestand ");
        print(winkel_namen[i]);
        print(".programma\n");
    } else {
        print(winkel_namen[i]);
        print(" was niet geinstalleerd, ");
        print(gebruikersnaam);
        print(".\n");
    }
}


/* --- Lessen 1-20 in een keer: uiterlijk mooier en
 * programma's echt draaien ---
 * Thema licht/donker/metal, accentkleur, extra
 * achtergronden regenboog/nacht, widget en Werkplek
 * maken het bureaublad mooier. Info, hernoemen,
 * kopieren, backup, testen, favorieten, groepen,
 * zoeken in regels, statistieken, snelstart, later
 * draaien, logboek en rechten maken programma's
 * makkelijker te beheren. Bytecode is de grote stap:
 * een klein machineprogramma dat Coldcore zelf
 * uitvoert met registers en sprongen. Eerlijk: dat
 * is nog geen Windows- of Mac-machinecode. Exporteren
 * en importeren delen programma's als tekstbestand. */
static void naam_met_staart(const char *naam,
                            const char *staart,
                            char *uit, int max)
{
    int n = 0;
    while (naam[n] && n < max - 1) {
        uit[n] = naam[n];
        n++;
    }
    for (int i = 0; staart[i] && n < max - 1; i++)
        uit[n++] = staart[i];
    uit[n] = '\0';
}
static int eigen_plek(const char *naam)
{
    char bestandsnaam[24];
    eigen_bestandsnaam(naam, bestandsnaam,
                       sizeof(bestandsnaam));
    return zoek_bestand(bestandsnaam);
}
static int regels_tellen(const char *inhoud)
{
    int regels = 1;
    if (!inhoud || !*inhoud)
        return 0;
    for (int i = 0; inhoud[i]; i++)
        if (inhoud[i] == ';')
            regels++;
    return regels;
}
static int bestand_zet(const char *bestandsnaam,
                       const char *inhoud)
{
    int plek = zoek_bestand(bestandsnaam);
    if (plek < 0) {
        for (int i = 0; i < MAX_BESTANDEN; i++)
            if (!bestanden_lijst[i].actief) {
                plek = i;
                break;
            }
    }
    if (plek < 0)
        return 0;
    bestanden_lijst[plek].map = huidige_map;
    bestanden_lijst[plek].actief = 1;
    kopieer_tekst(bestanden_lijst[plek].naam, bestandsnaam,
                  sizeof(bestanden_lijst[plek].naam));
    kopieer_tekst(bestanden_lijst[plek].inhoud, inhoud,
                  sizeof(bestanden_lijst[plek].inhoud));
    return 1;
}
static void bewaar_tip(void)
{
    print("'bewaar' zet het op schijf, ");
    print(gebruikersnaam);
    print(".\n");
}
static void thema_commando(const char *arg)
{
    char woord[24];
    eerste_woord(arg ? arg : "", woord, sizeof(woord));
    if (!*woord) {
        print("Thema van je bureaublad: ");
        print(thema_namen[thema_mode]);
        print("\nKies: thema licht, thema donker of\n");
        print("thema metal. 'thema volgende' klapt om.\n");
        print("Kijk in 'grafisch': menubalk, kaarten,\n");
        print("vensters en dock veranderen mee.\n");
        bewaar_tip();
        return;
    }
    if (str_equal_ci(woord, "volgende")) {
        thema_zet((thema_mode + 1) % 3);
    } else {
        int gevonden = -1;
        for (int i = 0; i < 3; i++)
            if (str_equal_ci(woord, thema_namen[i]))
                gevonden = i;
        if (gevonden < 0) {
            print("Thema '");
            print(woord);
            print("' ken ik niet, ");
            print(gebruikersnaam);
            print(".\nKies licht, donker of metal.\n");
            return;
        }
        thema_zet(gevonden);
    }
    print("Thema is nu ");
    print(thema_namen[thema_mode]);
    print(". Typ 'grafisch' om het te zien.\n");
    bewaar_tip();
}
static void accent_commando(const char *arg)
{
    char woord[24];
    eerste_woord(arg ? arg : "", woord, sizeof(woord));
    if (!*woord) {
        print("Accentkleur: ");
        print(accent_namen[accent_idx]);
        print("\nKies: accent blauw, rood, oranje,\n");
        print("groen, paars of roze.\n");
        print("'accent volgende' klapt om.\n");
        bewaar_tip();
        return;
    }
    if (str_equal_ci(woord, "volgende")) {
        accent_zet((accent_idx + 1) % 6);
    } else {
        int gevonden = -1;
        for (int i = 0; i < 6; i++)
            if (str_equal_ci(woord, accent_namen[i]))
                gevonden = i;
        if (gevonden < 0) {
            print("Kleur '");
            print(woord);
            print("' ken ik niet, ");
            print(gebruikersnaam);
            print(".\nKies blauw, rood, oranje, groen,\n");
            print("paars of roze.\n");
            return;
        }
        accent_zet(gevonden);
    }
    print("Accentkleur is nu ");
    print(accent_namen[accent_idx]);
    print(".\nTyp 'grafisch' om het te zien.\n");
    bewaar_tip();
}
static void widget_commando(const char *arg)
{
    char woord[24];
    eerste_woord(arg ? arg : "", woord, sizeof(woord));
    if (!*woord) {
        print("Widget rechtsboven: ");
        print(widget_namen[widget_mode]);
        print("\nKies: widget programmas, taken,\n");
        print("gewicht, klok of uit.\n");
        print("Klikken op de widget opent de Werkplek.\n");
        bewaar_tip();
        return;
    }
    int gevonden = -1;
    for (int i = 0; i < 5; i++)
        if (str_equal_ci(woord, widget_namen[i]))
            gevonden = i;
    if (gevonden < 0) {
        print("Widget '");
        print(woord);
        print("' ken ik niet, ");
        print(gebruikersnaam);
        print(".\nKies programmas, taken, gewicht,\n");
        print("klok of uit.\n");
        return;
    }
    widget_mode = gevonden;
    print("Widget toont nu: ");
    print(widget_namen[widget_mode]);
    print(".\nTyp 'grafisch' om het te zien.\n");
    bewaar_tip();
}
static void info_commando(const char *arg)
{
    char naam[24];
    eerste_woord(arg ? arg : "", naam, sizeof(naam));
    if (!*naam) {
        print("Info over welk programma, ");
        print(gebruikersnaam);
        print("?\nBijvoorbeeld: info reken of info ochtend\n");
        return;
    }
    const char *app = gfx_programma_zoek(naam);
    if (app) {
        int i = gfx_programma_index(naam);
        print("Programma ");
        print(app);
        print(" (ingebouwd in Geert)\n");
        print("  draait nu: ");
        print(i >= 0 && gfx_draait[i] ? "ja" : "nee");
        print("\n  gestart deze sessie: ");
        print_number(i >= 0 ? gfx_start_aantal[i] : 0);
        print("\n  favoriet: ");
        print(is_favoriet(app) ? "ja" : "nee");
        print("\nStarten kan met: start ");
        print(naam);
        print("\n");
        return;
    }
    int plek = eigen_plek(naam);
    char codenaam[24];
    naam_met_staart(naam, ".code", codenaam, sizeof(codenaam));
    int codeplek = zoek_bestand(codenaam);
    if (plek < 0 && codeplek < 0) {
        print("Programma '");
        print(naam);
        print("' vind ik niet, ");
        print(gebruikersnaam);
        print(".\nTyp 'programma' of 'eigenprogrammas'\n");
        print("voor de lijsten.\n");
        return;
    }
    if (plek >= 0) {
        const char *inhoud = bestanden_lijst[plek].inhoud;
        print("Eigen programma ");
        print(naam);
        print("\n  regels: ");
        print_number(regels_tellen(inhoud));
        print("\n  tekens: ");
        print_number(str_len(inhoud));
        print("\n  versie: ");
        if (versie_van(naam))
            print_number(versie_van(naam));
        else
            print("geen");
        print("\n  beschrijving: ");
        print(beschrijf_van(naam) ? beschrijf_van(naam)
                                  : "geen");
        print("\n  groep: ");
        print(groep_van(naam) ? groep_van(naam) : "geen");
        print("\n  favoriet: ");
        print(is_favoriet(naam) ? "ja" : "nee");
        print("\n  snelkoppeling: ");
        print(vast_index(naam) >= 0 ? "ja" : "nee");
        print("\n  opstartprogramma: ");
        print(str_equal_ci(opstart_naam, naam) ? "ja" : "nee");
        print("\n  snelstart: ");
        int snel = 0;
        for (int i = 0; i < 4; i++)
            if (str_equal_ci(snelstart_namen[i], naam))
                snel = i + 1;
        if (snel)
            print_number(snel);
        else
            print("geen");
        char backupnaam[24];
        naam_met_staart(naam, ".backup", backupnaam,
                        sizeof(backupnaam));
        print("\n  backup: ");
        print(zoek_bestand(backupnaam) >= 0 ? "ja" : "nee");
        print("\nDraaien kan met: draai ");
        print(naam);
        print("\n");
    }
    if (codeplek >= 0) {
        print("Machineprogramma ");
        print(naam);
        print(".code (bytecode)\n  instructies: ");
        print_number(regels_tellen(
            bestanden_lijst[codeplek].inhoud));
        print("\nDraaien kan met: draaicode ");
        print(naam);
        print("\n");
    }
}
static void hernoem_commando(const char *arg)
{
    char oud[24], nieuw[24];
    const char *rest = eerste_woord(arg ? arg : "", oud,
                                    sizeof(oud));
    eerste_woord(rest, nieuw, sizeof(nieuw));
    if (!*oud || !*nieuw) {
        print("Hernoemen doe je zo, ");
        print(gebruikersnaam);
        print(":\nhernoem ochtend morgen\n");
        return;
    }
    int plek = eigen_plek(oud);
    if (plek < 0) {
        print("Eigen programma '");
        print(oud);
        print("' vind ik niet, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    if (!eigen_naam_ok(nieuw) || eigen_plek(nieuw) >= 0 ||
        gfx_programma_zoek(nieuw)) {
        print("Naam '");
        print(nieuw);
        print("' kan niet, ");
        print(gebruikersnaam);
        print(".\n2 tot 12 letters, nog niet in gebruik.\n");
        return;
    }
    char bestandsnaam[24];
    eigen_bestandsnaam(nieuw, bestandsnaam,
                       sizeof(bestandsnaam));
    kopieer_tekst(bestanden_lijst[plek].naam, bestandsnaam,
                  sizeof(bestanden_lijst[plek].naam));
    for (int i = 0; i < aantal_vast; i++)
        if (str_equal_ci(vast_namen[i], oud))
            kopieer_tekst(vast_namen[i], nieuw,
                          sizeof(vast_namen[i]));
    for (int i = 0; i < aantal_icoon; i++)
        if (str_equal_ci(icoon_namen[i], oud))
            kopieer_tekst(icoon_namen[i], nieuw,
                          sizeof(icoon_namen[i]));
    if (str_equal_ci(opstart_naam, oud))
        kopieer_tekst(opstart_naam, nieuw,
                      sizeof(opstart_naam));
    for (int i = 0; i < aantal_favoriet; i++)
        if (str_equal_ci(favoriet_namen[i], oud))
            kopieer_tekst(favoriet_namen[i], nieuw,
                          sizeof(favoriet_namen[i]));
    for (int i = 0; i < aantal_groep; i++)
        if (str_equal_ci(groep_programmas[i], oud))
            kopieer_tekst(groep_programmas[i], nieuw,
                          sizeof(groep_programmas[i]));
    for (int i = 0; i < aantal_versie; i++)
        if (str_equal_ci(versie_namen[i], oud))
            kopieer_tekst(versie_namen[i], nieuw,
                          sizeof(versie_namen[i]));
    for (int i = 0; i < aantal_beschrijf; i++)
        if (str_equal_ci(beschrijf_namen[i], oud))
            kopieer_tekst(beschrijf_namen[i], nieuw,
                          sizeof(beschrijf_namen[i]));
    for (int i = 0; i < 4; i++)
        if (str_equal_ci(snelstart_namen[i], oud))
            kopieer_tekst(snelstart_namen[i], nieuw,
                          sizeof(snelstart_namen[i]));
    for (int i = 0; i < aantal_recent; i++)
        if (str_equal_ci(recent_namen[i], oud))
            kopieer_tekst(recent_namen[i], nieuw,
                          sizeof(recent_namen[i]));
    if (str_equal_ci(later_naam, oud))
        kopieer_tekst(later_naam, nieuw, sizeof(later_naam));
    print("Programma '");
    print(oud);
    print("' heet nu '");
    print(nieuw);
    print("'.\nSnelkoppeling, favoriet, groep en\n");
    print("snelstart zijn mee hernoemd.\n");
    bewaar_tip();
}
static void kopieer_commando(const char *arg)
{
    char oud[24], nieuw[24];
    const char *rest = eerste_woord(arg ? arg : "", oud,
                                    sizeof(oud));
    eerste_woord(rest, nieuw, sizeof(nieuw));
    if (!*oud || !*nieuw) {
        print("Kopieren doe je zo, ");
        print(gebruikersnaam);
        print(":\nkopieerprogramma ochtend ochtend2\n");
        return;
    }
    int plek = eigen_plek(oud);
    if (plek < 0) {
        print("Eigen programma '");
        print(oud);
        print("' vind ik niet, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    if (!eigen_naam_ok(nieuw) || eigen_plek(nieuw) >= 0 ||
        gfx_programma_zoek(nieuw)) {
        print("Naam '");
        print(nieuw);
        print("' kan niet, ");
        print(gebruikersnaam);
        print(".\n2 tot 12 letters, nog niet in gebruik.\n");
        return;
    }
    char bestandsnaam[24], inhoud[64];
    eigen_bestandsnaam(nieuw, bestandsnaam,
                       sizeof(bestandsnaam));
    kopieer_tekst(inhoud, bestanden_lijst[plek].inhoud,
                  sizeof(inhoud));
    if (!bestand_zet(bestandsnaam, inhoud)) {
        print("Geen plek meer voor bestanden, ");
        print(gebruikersnaam);
        print(".\nWis eerst een bestand.\n");
        return;
    }
    print("Gekopieerd: ");
    print(oud);
    print(" -> ");
    print(nieuw);
    print("\nDraaien kan met: draai ");
    print(nieuw);
    print("\n");
    bewaar_tip();
}
static void backup_commando(const char *arg)
{
    char naam[24];
    eerste_woord(arg ? arg : "", naam, sizeof(naam));
    int plek = *naam ? eigen_plek(naam) : -1;
    if (plek < 0) {
        print("Backup maken doe je zo, ");
        print(gebruikersnaam);
        print(":\nbackupprogramma ochtend\n");
        return;
    }
    char backupnaam[24], inhoud[64];
    naam_met_staart(naam, ".backup", backupnaam,
                    sizeof(backupnaam));
    kopieer_tekst(inhoud, bestanden_lijst[plek].inhoud,
                  sizeof(inhoud));
    if (!bestand_zet(backupnaam, inhoud)) {
        print("Geen plek meer voor bestanden, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    print("Backup van '");
    print(naam);
    print("' staat klaar (");
    print(backupnaam);
    print(").\nTerugzetten kan met: herstelprogramma ");
    print(naam);
    print("\n");
    bewaar_tip();
}
static void herstel_commando(const char *arg)
{
    char naam[24];
    eerste_woord(arg ? arg : "", naam, sizeof(naam));
    char backupnaam[24];
    naam_met_staart(naam, ".backup", backupnaam,
                    sizeof(backupnaam));
    int plek = *naam ? zoek_bestand(backupnaam) : -1;
    if (plek < 0) {
        print("Geen backup van '");
        print(naam);
        print("' gevonden, ");
        print(gebruikersnaam);
        print(".\nMaak er een met: backupprogramma ");
        print(naam);
        print("\n");
        return;
    }
    char inhoud[64];
    kopieer_tekst(inhoud, bestanden_lijst[plek].inhoud,
                  sizeof(inhoud));
    if (!eigen_regels_ok(inhoud)) {
        print("Die backup heeft regels die niet\n");
        print("mogen in een eigen programma.\n");
        print("Ik zet hem niet terug, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    char bestandsnaam[24];
    eigen_bestandsnaam(naam, bestandsnaam,
                       sizeof(bestandsnaam));
    if (!bestand_zet(bestandsnaam, inhoud)) {
        print("Geen plek meer voor bestanden, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    print("Programma '");
    print(naam);
    print("' is teruggezet uit de backup.\n");
    bewaar_tip();
}
static int commando_bekend(const char *woord)
{
    static const char *const extra[] = {
        "zet", "zeg", "herhaal", "als", "anders",
        "vraag", "zolang", "draai", "variabelen", 0
    };
    for (int i = 0; commando_namen[i]; i++)
        if (str_equal_ci(woord, commando_namen[i]))
            return 1;
    for (int i = 0; extra[i]; i++)
        if (str_equal_ci(woord, extra[i]))
            return 1;
    return 0;
}
static void test_commando(const char *arg)
{
    char naam[24];
    eerste_woord(arg ? arg : "", naam, sizeof(naam));
    int plek = *naam ? eigen_plek(naam) : -1;
    if (plek < 0) {
        print("Testen doe je zo, ");
        print(gebruikersnaam);
        print(":\ntestprogramma ochtend\n");
        return;
    }
    char kopie[64];
    kopieer_tekst(kopie, bestanden_lijst[plek].inhoud,
                  sizeof(kopie));
    int problemen = 0, regels = 0, begin = 0;
    print("Alissa test programma '");
    print(naam);
    print("':\n");
    for (int i = 0; ; i++) {
        if (kopie[i] == ';' || kopie[i] == '\0') {
            char einde = kopie[i];
            kopie[i] = '\0';
            const char *regel = kopie + begin;
            while (*regel == ' ')
                regel++;
            if (*regel) {
                char woord[24];
                eerste_woord(regel, woord, sizeof(woord));
                regels++;
                if (!eigen_commando_ok(regel)) {
                    print("  regel ");
                    print_number(regels);
                    print(": '");
                    print(woord);
                    print("' mag niet in een programma\n");
                    problemen++;
                } else if (!commando_bekend(woord)) {
                    print("  regel ");
                    print_number(regels);
                    print(": '");
                    print(woord);
                    print("' ken ik niet als commando\n");
                    problemen++;
                }
            }
            if (!einde)
                break;
            begin = i + 1;
        }
    }
    if (problemen == 0) {
        print("  ");
        print_number(regels);
        print(" regels, alles in orde. OK!\n");
        print("Draaien kan met: draai ");
        print(naam);
        print("\n");
    } else {
        print_number(problemen);
        print(problemen == 1 ? " probleem" : " problemen");
        print(" gevonden, ");
        print(gebruikersnaam);
        print(".\nPas het programma aan in Studio.\n");
    }
}
static void favorieten_lijst(void)
{
    print("Je favoriete programma's:\n");
    if (!aantal_favoriet)
        print("  nog geen, zet er een met:\n"
              "  favoriet ochtend\n");
    for (int i = 0; i < aantal_favoriet; i++) {
        print("  * ");
        print(favoriet_namen[i]);
        print("\n");
    }
    print("In Launchpad: klik FAVORIET.\n");
    print("Weghalen: favoriet wis <naam>\n");
}
static void favoriet_commando(const char *arg)
{
    char woord[24];
    const char *rest = eerste_woord(arg ? arg : "", woord,
                                    sizeof(woord));
    if (!*woord || str_equal_ci(woord, "lijst")) {
        favorieten_lijst();
        return;
    }
    if (str_equal_ci(woord, "wis")) {
        char naam[24];
        eerste_woord(rest, naam, sizeof(naam));
        int idx = *naam ? favoriet_index(naam) : -1;
        if (idx < 0) {
            print("'");
            print(naam);
            print("' is geen favoriet, ");
            print(gebruikersnaam);
            print(".\n");
            return;
        }
        for (int i = idx; i + 1 < aantal_favoriet; i++)
            kopieer_tekst(favoriet_namen[i],
                          favoriet_namen[i + 1],
                          sizeof(favoriet_namen[i]));
        aantal_favoriet--;
        print("'");
        print(naam);
        print("' is geen favoriet meer.\n");
        bewaar_tip();
        return;
    }
    if (!gfx_programma_zoek(woord) && eigen_plek(woord) < 0) {
        print("Programma '");
        print(woord);
        print("' vind ik niet, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    if (is_favoriet(woord)) {
        print("'");
        print(woord);
        print("' is al favoriet, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    if (aantal_favoriet >= MAX_FAVORIET) {
        print("Maximaal ");
        print_number(MAX_FAVORIET);
        print(" favorieten, ");
        print(gebruikersnaam);
        print(".\nHaal er eerst een weg.\n");
        return;
    }
    const char *app = gfx_programma_zoek(woord);
    kopieer_tekst(favoriet_namen[aantal_favoriet],
                  app ? app : woord,
                  sizeof(favoriet_namen[0]));
    aantal_favoriet++;
    print("'");
    print(woord);
    print("' is nu favoriet, met een gele ster\n");
    print("in Launchpad en op je bureaublad.\n");
    bewaar_tip();
}
static void groep_commando(const char *arg)
{
    char woord[24], tweede[24];
    const char *rest = eerste_woord(arg ? arg : "", woord,
                                    sizeof(woord));
    eerste_woord(rest, tweede, sizeof(tweede));
    if (!*woord || str_equal_ci(woord, "lijst")) {
        print("Groepen van je programma's:\n");
        if (!aantal_groep)
            print("  nog geen, zet er een met:\n"
                  "  groep ochtend routine\n");
        for (int i = 0; i < aantal_groep; i++) {
            print("  ");
            print(groep_programmas[i]);
            print(" -> ");
            print(groep_namen[i]);
            print("\n");
        }
        print("Weghalen: groep wis <programma>\n");
        return;
    }
    if (str_equal_ci(woord, "wis")) {
        int idx = -1;
        for (int i = 0; i < aantal_groep; i++)
            if (str_equal_ci(groep_programmas[i], tweede))
                idx = i;
        if (idx < 0) {
            print("'");
            print(tweede);
            print("' zit in geen groep, ");
            print(gebruikersnaam);
            print(".\n");
            return;
        }
        for (int i = idx; i + 1 < aantal_groep; i++) {
            kopieer_tekst(groep_programmas[i],
                          groep_programmas[i + 1],
                          sizeof(groep_programmas[i]));
            kopieer_tekst(groep_namen[i],
                          groep_namen[i + 1],
                          sizeof(groep_namen[i]));
        }
        aantal_groep--;
        print("'");
        print(tweede);
        print("' zit in geen groep meer.\n");
        bewaar_tip();
        return;
    }
    if (!*tweede) {
        if (eigen_plek(woord) >= 0 ||
            gfx_programma_zoek(woord)) {
            print("'");
            print(woord);
            print("' zit in groep: ");
            print(groep_van(woord) ? groep_van(woord)
                                   : "geen");
            print("\n");
            return;
        }
        int gevonden = 0;
        print("Programma's in groep '");
        print(woord);
        print("':\n");
        for (int i = 0; i < aantal_groep; i++)
            if (str_equal_ci(groep_namen[i], woord)) {
                print("  ");
                print(groep_programmas[i]);
                print("\n");
                gevonden++;
            }
        if (!gevonden)
            print("  geen, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    if (eigen_plek(woord) < 0) {
        print("Eigen programma '");
        print(woord);
        print("' vind ik niet, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    if (!eigen_naam_ok(tweede)) {
        print("Groepsnaam '");
        print(tweede);
        print("' kan niet, ");
        print(gebruikersnaam);
        print(".\n2 tot 12 letters of cijfers.\n");
        return;
    }
    for (int i = 0; i < aantal_groep; i++)
        if (str_equal_ci(groep_programmas[i], woord)) {
            kopieer_tekst(groep_namen[i], tweede,
                          sizeof(groep_namen[i]));
            print("'");
            print(woord);
            print("' zit nu in groep '");
            print(tweede);
            print("'.\n");
            bewaar_tip();
            return;
        }
    if (aantal_groep >= MAX_GROEP) {
        print("Maximaal ");
        print_number(MAX_GROEP);
        print(" programma's in groepen, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    kopieer_tekst(groep_programmas[aantal_groep], woord,
                  sizeof(groep_programmas[0]));
    kopieer_tekst(groep_namen[aantal_groep], tweede,
                  sizeof(groep_namen[0]));
    aantal_groep++;
    print("'");
    print(woord);
    print("' zit nu in groep '");
    print(tweede);
    print("'.\n");
    bewaar_tip();
}
static void vindprogramma_commando(const char *arg)
{
    char term[24];
    eerste_woord(arg ? arg : "", term, sizeof(term));
    if (!*term) {
        print("Zoeken in programma-regels doe je zo, ");
        print(gebruikersnaam);
        print(":\nvindprogramma melk\n");
        return;
    }
    int gevonden = 0;
    for (int i = 0; i < gfx_eigen_aantal(); i++) {
        const char *vol = gfx_eigen_naam(i);
        const char *inhoud = gfx_eigen_inhoud(i);
        if (!gfx_bevat_ci(vol, term) &&
            !(inhoud && gfx_bevat_ci(inhoud, term)))
            continue;
        char naam[24];
        int nl = str_len(vol);
        if (nl > 10)
            nl -= 10;
        int j = 0;
        while (j < nl && j < 23) {
            naam[j] = vol[j];
            j++;
        }
        naam[j] = '\0';
        print("  ");
        print(naam);
        print(": ");
        print(inhoud ? inhoud : "");
        print("\n");
        gevonden++;
    }
    if (!gevonden) {
        print("Niks gevonden met '");
        print(term);
        print("' in je programma's, ");
        print(gebruikersnaam);
        print(".\n");
    } else {
        print_number(gevonden);
        print(gevonden == 1 ? " programma" : " programma's");
        print(" met '");
        print(term);
        print("' erin.\n");
    }
}
static void programmastats_commando(void)
{
    int regels = 0, code = 0;
    for (int i = 0; i < gfx_eigen_aantal(); i++)
        regels += regels_tellen(gfx_eigen_inhoud(i));
    for (int i = 0; i < MAX_BESTANDEN; i++) {
        const char *naam = bestanden_lijst[i].naam;
        int l = str_len(naam);
        if (bestanden_lijst[i].actief &&
            bestanden_lijst[i].map == huidige_map &&
            l > 5 && str_equal_ci(naam + l - 5, ".code"))
            code++;
    }
    print("Programma's in Geert:\n");
    print("  ingebouwd: ");
    print_number(AANTAL_PROGRAMMAS);
    print("\n  eigen: ");
    print_number(gfx_eigen_aantal());
    print(" (");
    print_number(regels);
    print(" regels samen)\n  machineprogramma's: ");
    print_number(code);
    print("\n  draaien nu: ");
    print_number(gfx_aantal_draait());
    print("\n  favorieten: ");
    print_number(aantal_favoriet);
    print("\n  in groepen: ");
    print_number(aantal_groep);
    print("\n  recent gebruikt: ");
    print_number(aantal_recent);
    print("\n  in logboek: ");
    print_number(aantal_log);
    print("\n  snelkoppelingen: ");
    print_number(aantal_vast);
    print("\nThema ");
    print(thema_namen[thema_mode]);
    print(", accent ");
    print(accent_namen[accent_idx]);
    print(",\nachtergrond ");
    print(achtergrond_namen[achtergrond_thema]);
    print(", widget ");
    print(widget_namen[widget_mode]);
    print(".\n");
}
static void snelstart_commando(const char *arg)
{
    char woord[24], tweede[24];
    const char *rest = eerste_woord(arg ? arg : "", woord,
                                    sizeof(woord));
    eerste_woord(rest, tweede, sizeof(tweede));
    if (!*woord || str_equal_ci(woord, "lijst")) {
        print("Snelstart op je bureaublad:\n");
        for (int i = 0; i < 4; i++) {
            print("  toets ");
            print_number(i + 1);
            print(": ");
            print(snelstart_namen[i][0]
                      ? snelstart_namen[i] : "leeg");
            print("\n");
        }
        print("Zetten: snelstart 1 ochtend\n");
        print("Draaien: snelstart 1, of toets 1 in\n");
        print("'grafisch'. Weghalen: snelstart wis 1\n");
        return;
    }
    if (str_equal_ci(woord, "wis")) {
        if (tweede[0] >= '1' && tweede[0] <= '4' &&
            !tweede[1]) {
            snelstart_namen[tweede[0] - '1'][0] = '\0';
            print("Snelstart ");
            print(tweede);
            print(" is leeg.\n");
            bewaar_tip();
        } else {
            print("Weghalen doe je zo: snelstart wis 1\n");
        }
        return;
    }
    if (!(woord[0] >= '1' && woord[0] <= '4' && !woord[1])) {
        print("Snelstart gaat van 1 tot 4, ");
        print(gebruikersnaam);
        print(".\nBijvoorbeeld: snelstart 1 ochtend\n");
        return;
    }
    int nummer = woord[0] - '1';
    if (!*tweede) {
        if (!snelstart_namen[nummer][0]) {
            print("Snelstart ");
            print(woord);
            print(" is leeg, ");
            print(gebruikersnaam);
            print(".\nZetten: snelstart ");
            print(woord);
            print(" ochtend\n");
            return;
        }
        char naam[24];
        kopieer_tekst(naam, snelstart_namen[nummer],
                      sizeof(naam));
        const char *app = gfx_programma_zoek(naam);
        if (app) {
            gfx_start_app = app;
            grafisch();
            gfx_start_app = 0;
        } else {
            eigen_programma_draai(naam);
        }
        return;
    }
    if (!gfx_programma_zoek(tweede) &&
        eigen_plek(tweede) < 0) {
        print("Programma '");
        print(tweede);
        print("' vind ik niet, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    const char *app = gfx_programma_zoek(tweede);
    kopieer_tekst(snelstart_namen[nummer],
                  app ? app : tweede,
                  sizeof(snelstart_namen[0]));
    print("Toets ");
    print(woord);
    print(" start nu '");
    print(snelstart_namen[nummer]);
    print("'.\nIn 'grafisch' druk je gewoon op ");
    print(woord);
    print(".\n");
    bewaar_tip();
}
static void later_commando(const char *arg)
{
    char woord[24], tweede[24];
    const char *rest = eerste_woord(arg ? arg : "", woord,
                                    sizeof(woord));
    eerste_woord(rest, tweede, sizeof(tweede));
    if (!*woord || str_equal_ci(woord, "lijst")) {
        if (later_naam[0]) {
            print("'");
            print(later_naam);
            print("' draait over ");
            print_number(later_seconden);
            print(" seconden,\nzodra je in 'grafisch' "
                  "blijft.\n");
        } else {
            print("Er staat niks klaar om later te\n");
            print("draaien, ");
            print(gebruikersnaam);
            print(".\nZetten: later 10 ochtend\n");
        }
        print("Weghalen: later wis\n");
        return;
    }
    if (str_equal_ci(woord, "wis")) {
        later_naam[0] = '\0';
        later_due = -1;
        print("Later draaien is weggehaald, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    int seconden = 0, cijfers = 0;
    for (int i = 0; woord[i]; i++) {
        if (woord[i] < '0' || woord[i] > '9') {
            seconden = -1;
            break;
        }
        seconden = seconden * 10 + (woord[i] - '0');
        cijfers++;
    }
    if (!cijfers || seconden < 1 || seconden > 3600 ||
        !*tweede) {
        print("Later draaien doe je zo, ");
        print(gebruikersnaam);
        print(":\nlater 10 ochtend (1 tot 3600 seconden)\n");
        return;
    }
    if (eigen_plek(tweede) < 0) {
        print("Eigen programma '");
        print(tweede);
        print("' vind ik niet, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    struct rtc t;
    rtc_lees(&t);
    int nu = t.hour * 3600 + t.min * 60 + t.sec;
    kopieer_tekst(later_naam, tweede, sizeof(later_naam));
    later_seconden = seconden;
    later_due = (nu + seconden) % 86400;
    print("'");
    print(tweede);
    print("' draait over ");
    print_number(seconden);
    print(" seconden.\nBlijf in 'grafisch': zodra de tijd\n");
    print("om is, draait het vanzelf. Ga je later\n");
    print("pas naar 'grafisch', dan draait het\n");
    print("meteen bij binnenkomst.\n");
}
static void logboek_commando(const char *arg)
{
    char woord[24];
    eerste_woord(arg ? arg : "", woord, sizeof(woord));
    if (str_equal_ci(woord, "wis")) {
        aantal_log = 0;
        print("Logboek is leeg, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    print("Logboek van je programma's:\n");
    if (!aantal_log)
        print("  nog leeg, draai eerst een programma\n");
    for (int i = 0; i < aantal_log; i++) {
        print("  ");
        print(log_regels[i]);
        print("\n");
    }
    print("Leegmaken: logboek wis\n");
    print("Ook in de Werkplek, tab LOGBOEK.\n");
}
static void rechten_commando(const char *arg)
{
    char naam[24];
    eerste_woord(arg ? arg : "", naam, sizeof(naam));
    int plek = *naam ? eigen_plek(naam) : -1;
    if (plek < 0) {
        print("Rechten bekijken doe je zo, ");
        print(gebruikersnaam);
        print(":\nrechten ochtend\n");
        return;
    }
    static const char *const schrijft[] = {
        "taak", "koop", "agenda", "notitie", "gewicht",
        "calorie", "drink", "water", "slaap", "bloeddruk",
        "routine", "plant", "sport", "aquarium",
        "herinnering", "stappen", "aandeel", "kost",
        "achtergrond", "thema", "accent", "widget",
        "favoriet", "groep", "zet", "vraag", 0
    };
    static const char *const leest[] = {
        "vandaag", "week", "taken", "boodschappen",
        "gewichten", "calorieen", "planten", "aandelen",
        "kosten", "herinneringen", "vind", "info",
        "logboek", "programmastats", "statistieken",
        "favorieten", "groepen", "vindprogramma",
        "testprogramma", "rechten", "tijd", "datum", 0
    };
    char kopie[64];
    kopieer_tekst(kopie, bestanden_lijst[plek].inhoud,
                  sizeof(kopie));
    int doet_schrijven = 0, doet_lezen = 0;
    int doet_draaien = 0, verboden = 0, begin = 0;
    for (int i = 0; ; i++) {
        if (kopie[i] == ';' || kopie[i] == '\0') {
            char einde = kopie[i];
            kopie[i] = '\0';
            const char *regel = kopie + begin;
            while (*regel == ' ')
                regel++;
            if (*regel) {
                char woord[24];
                eerste_woord(regel, woord, sizeof(woord));
                if (!eigen_commando_ok(regel))
                    verboden = 1;
                if (str_equal_ci(woord, "draai"))
                    doet_draaien = 1;
                for (int j = 0; schrijft[j]; j++)
                    if (str_equal_ci(woord, schrijft[j]))
                        doet_schrijven = 1;
                for (int j = 0; leest[j]; j++)
                    if (str_equal_ci(woord, leest[j]))
                        doet_lezen = 1;
            }
            if (!einde)
                break;
            begin = i + 1;
        }
    }
    print("Wat mag programma '");
    print(naam);
    print("'?\n");
    print("  dingen noteren of aanpassen: ");
    print(doet_schrijven ? "ja" : "nee");
    print("\n  je gegevens lezen en tonen: ");
    print(doet_lezen ? "ja" : "nee");
    print("\n  een ander programma draaien: ");
    print(doet_draaien ? "ja" : "nee");
    print("\n  verboden regels erin: ");
    print(verboden ? "ja, die slaat Alissa over" : "nee");
    print("\n  internet of netwerk: nee\n");
    print("Alissa voert alleen veilige commando's\n");
    print("uit; slot, herstart en netwerk mogen\n");
    print("nooit in een eigen programma.\n");
}
/* Bytecode (les 19): een klein machineprogramma dat
 * Coldcore zelf uitvoert, met registers A en B, een
 * programmapositie en sprongen naar labels. Dat is
 * een echte stap richting programma's draaien, maar
 * eerlijk: nog geen Windows- of Mac-machinecode. */
static int code_getal(const char *tekst, int *uit)
{
    int i = 0, teken = 1, waarde = 0, cijfers = 0;
    while (tekst[i] == ' ')
        i++;
    if (tekst[i] == '-') {
        teken = -1;
        i++;
    }
    while (tekst[i] >= '0' && tekst[i] <= '9') {
        waarde = waarde * 10 + (tekst[i] - '0');
        i++;
        cijfers++;
    }
    if (!cijfers)
        return 0;
    *uit = teken * waarde;
    return 1;
}
static int code_instructie_ok(const char *regel)
{
    static const char *const ops[] = {
        "laad", "laadb", "tel", "min", "maal", "deel",
        "zeg", "spring", "als", "stop", "laadc",
        "laadd", "bewaarreg", "haalreg", "duw", "pak",
        "roep", "terug", "vraaggetal", "dobbel",
        "wacht", "verhoog", "verlaag", "wissel",
        "rest", "macht", "kleinste", "grootste",
        "positief", "omkeer", "toon", "vraagtekst",
        "lengte", "schrijf", "verdubbel", "halveer",
        "kwadraat", "wortel", "gemiddelde", "verschil",
        "telb", "minb", "maalb", "deelb", "naarb",
        "naarc", "naard", "vanb", "vanc", "vand",
        "alsnul", "alspositief", "alsnegatief",
        "klokuur", "klokminuut", "klokseconde", 0
    };
    /* Label mag direct aan de instructie staan:
     * g:zeg groot of g: zeg groot */
    for (int i = 1; regel[i] && regel[i] != ' '; i++)
        if (regel[i] == ':') {
            const char *rest = regel + i + 1;
            while (*rest == ' ')
                rest++;
            return !*rest || code_instructie_ok(rest);
        }
    char woord[24];
    eerste_woord(regel, woord, sizeof(woord));
    for (int i = 0; ops[i]; i++)
        if (str_equal_ci(woord, ops[i]))
            return 1;
    return 0;
}
static int code_regels_ok(const char *regels)
{
    if (!regels || !*regels || str_len(regels) > 63)
        return 0;
    for (int i = 0; regels[i]; i++)
        if (regels[i] == '|')
            return 0;
    char kopie[64];
    kopieer_tekst(kopie, regels, sizeof(kopie));
    int begin = 0;
    for (int i = 0; ; i++) {
        if (kopie[i] == ';' || kopie[i] == '\0') {
            char einde = kopie[i];
            kopie[i] = '\0';
            const char *regel = kopie + begin;
            while (*regel == ' ')
                regel++;
            if (*regel && !code_instructie_ok(regel))
                return 0;
            if (!einde)
                break;
            begin = i + 1;
        }
    }
    return 1;
}
static void code_lijst(void)
{
    int gevonden = 0;
    print("Machineprogramma's (bytecode):\n");
    for (int i = 0; i < MAX_BESTANDEN; i++) {
        const char *naam = bestanden_lijst[i].naam;
        int l = str_len(naam);
        if (!bestanden_lijst[i].actief ||
            bestanden_lijst[i].map != huidige_map ||
            l <= 5 || !str_equal_ci(naam + l - 5, ".code"))
            continue;
        print("  ");
        for (int j = 0; j < l - 5; j++)
            put_char(naam[j]);
        print(" (");
        print_number(regels_tellen(
            bestanden_lijst[i].inhoud));
        print(" instructies)\n");
        gevonden++;
    }
    if (!gevonden)
        print("  nog geen, maak er een met:\n"
              "  maakcode tel\n");
    print("Draaien: draaicode tel\n");
}
static void maakcode_commando(const char *arg)
{
    char naam[24];
    const char *rest = eerste_woord(arg ? arg : "", naam,
                                    sizeof(naam));
    while (*rest == ' ')
        rest++;
    if (!eigen_naam_ok(naam)) {
        print("Machineprogramma maken doe je zo, ");
        print(gebruikersnaam);
        print(":\nmaakcode tel\n");
        print("Of met eigen instructies:\n");
        print("maakcode tel laad 5; tel 3; zeg $A; stop\n");
        return;
    }
    const char *regels = *rest ? rest :
        "laad 5;tel 3;als $A > 5 spring g;zeg klein;"
        "stop;g:zeg groot $A";
    if (!code_regels_ok(regels)) {
        print("Die instructies kloppen niet, ");
        print(gebruikersnaam);
        print(".\nGebruik laad/laadb/laadc/laadd, tel,\n");
        print("min, maal, deel, zeg, spring, als,\n");
        print("bewaarreg, haalreg, duw, pak, roep,\n");
        print("terug, vraaggetal, dobbel, wacht, stop,\n");
        print("verhoog, verlaag, wissel, rest, macht,\n");
        print("kleinste, grootste, positief, omkeer,\n");
        print("toon, vraagtekst, lengte, schrijf,\n");
        print("verdubbel, halveer, kwadraat, wortel,\n");
        print("gemiddelde, verschil, telb, naarb,\n");
        print("alsnul, klokuur, klokminuut,\n");
        print("gescheiden door ; en maximaal\n");
        print("63 tekens samen.\n");
        return;
    }
    char codenaam[24];
    naam_met_staart(naam, ".code", codenaam, sizeof(codenaam));
    if (!bestand_zet(codenaam, regels)) {
        print("Geen plek meer voor bestanden, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    print("Machineprogramma '");
    print(naam);
    print("' staat klaar (");
    print(codenaam);
    print(").\nColdcore voert het zelf uit met\n");
    print("registers A, B, C en D, geheugen,\n");
    print("stapel, deelprogramma's en sprongen.\n");
    print("Draaien kan met: draaicode ");
    print(naam);
    print("\n");
    bewaar_tip();
}
static void draaicode_met(const char *arg, int debug)
{
    char naam[24];
    eerste_woord(arg ? arg : "", naam, sizeof(naam));
    if (!*naam) {
        code_lijst();
        return;
    }
    char codenaam[24];
    naam_met_staart(naam, ".code", codenaam, sizeof(codenaam));
    int plek = zoek_bestand(codenaam);
    if (plek < 0) {
        print("Machineprogramma '");
        print(naam);
        print("' vind ik niet, ");
        print(gebruikersnaam);
        print(".\nMaak het met: maakcode ");
        print(naam);
        print("\n");
        return;
    }
    char kopie[64];
    kopieer_tekst(kopie, bestanden_lijst[plek].inhoud,
                  sizeof(kopie));
    char instructies[16][64];
    int aantal = 0, begin = 0;
    for (int i = 0; ; i++) {
        if (kopie[i] == ';' || kopie[i] == '\0') {
            char einde = kopie[i];
            kopie[i] = '\0';
            const char *regel = kopie + begin;
            while (*regel == ' ')
                regel++;
            if (*regel && aantal < 16)
                kopieer_tekst(instructies[aantal++], regel,
                              sizeof(instructies[0]));
            if (!einde)
                break;
            begin = i + 1;
        }
    }
    print("Coldcore draait machineprogramma '");
    print(naam);
    print("':\n");
    int reg_a = 0, reg_b = 0, reg_c = 0, reg_d = 0;
    char code_tekst[48] = "";
    int geheugen[8] = {0,0,0,0,0,0,0,0};
    int stapel[8], sp = 0, roepstapel[8], rp = 0;
    int pc = 0, stappen = 0;
    int klaar = 0, fout = 0;
    while (!klaar && !fout && pc >= 0 && pc < aantal) {
        if (++stappen > 200) {
            print("Stop: meer dan 200 stappen, ");
            print(gebruikersnaam);
            print(".\nZo blijft niks eindeloos draaien.\n");
            fout = 1;
            break;
        }
        char regel[64];
        kopieer_tekst(regel, instructies[pc], sizeof(regel));
        char woord[24];
        const char *rest = eerste_woord(regel, woord,
                                        sizeof(woord));
        /* Label overslaan: g:zeg of g: zeg */
        for (int i = 1; regel[i] && regel[i] != ' '; i++) {
            if (regel[i] == ':') {
                char zonder[64];
                kopieer_tekst(zonder, regel + i + 1,
                              sizeof(zonder));
                kopieer_tekst(regel, zonder, sizeof(regel));
                while (regel[0] == ' ') {
                    int j = 0;
                    while (regel[j]) {
                        regel[j] = regel[j + 1];
                        j++;
                    }
                }
                if (!regel[0]) {
                    pc++;
                    woord[0] = '\0';
                    break;
                }
                rest = eerste_woord(regel, woord,
                                    sizeof(woord));
                break;
            }
        }
        if (!woord[0])
            continue;
        int getal;
        if (debug) {
            print("  stap ");
            print_number(stappen);
            print(" pc=");
            print_number(pc);
            print(" ");
            print(regel);
            print("  A=");
            print_number(reg_a);
            print(" B=");
            print_number(reg_b);
            print(" C=");
            print_number(reg_c);
            print(" D=");
            print_number(reg_d);
            print("\n");
        }
        if (str_equal_ci(woord, "laadc") ||
            str_equal_ci(woord, "laadd")) {
            if (code_getal(rest, &getal)) {
                if (woord[4] == 'c') reg_c = getal;
                else reg_d = getal;
            } else fout = 1;
            pc++;
        } else if (str_equal_ci(woord, "bewaarreg") ||
                   str_equal_ci(woord, "haalreg")) {
            if (!code_getal(rest, &getal) || getal < 0 ||
                getal > 7)
                fout = 1;
            else if (woord[0] == 'b')
                geheugen[getal] = reg_a;
            else
                reg_a = geheugen[getal];
            pc++;
        } else if (str_equal_ci(woord, "duw")) {
            if (sp >= 8) fout = 1;
            else stapel[sp++] = reg_a;
            pc++;
        } else if (str_equal_ci(woord, "pak")) {
            if (sp <= 0) fout = 1;
            else reg_a = stapel[--sp];
            pc++;
        } else if (str_equal_ci(woord, "terug")) {
            if (rp <= 0) klaar = 1;
            else pc = roepstapel[--rp];
        } else if (str_equal_ci(woord, "vraaggetal")) {
            char antwoord[32];
            print("Geef een getal: ");
            lees_regel(antwoord, sizeof(antwoord));
            if (code_getal(antwoord, &getal))
                reg_a = getal;
            else fout = 1;
            pc++;
        } else if (str_equal_ci(woord, "dobbel")) {
            int max = 6;
            if (*rest && code_getal(rest, &getal) &&
                getal >= 2 && getal <= 100)
                max = getal;
            reg_a = toeval(max) + 1;
            pc++;
        } else if (str_equal_ci(woord, "wacht")) {
            if (code_getal(rest, &getal) && getal >= 0 &&
                getal <= 5)
                wacht_ms(getal * 1000);
            else fout = 1;
            pc++;
        } else if (str_equal_ci(woord, "verhoog")) {
            reg_a++;            /* les 16 van 30 */
            pc++;
        } else if (str_equal_ci(woord, "verlaag")) {
            reg_a--;
            pc++;
        } else if (str_equal_ci(woord, "wissel")) {
            int tijdelijk = reg_a;   /* les 17: A <-> B */
            reg_a = reg_b;
            reg_b = tijdelijk;
            pc++;
        } else if (str_equal_ci(woord, "rest")) {
            if (!code_getal(rest, &getal) || getal == 0) {
                print("Fout: rest delen door nul kan niet.\n");
                fout = 1;
            } else
                reg_a %= getal;      /* les 18 */
            pc++;
        } else if (str_equal_ci(woord, "macht")) {
            if (!code_getal(rest, &getal) || getal < 0 ||
                getal > 10)
                fout = 1;
            else {                   /* les 19 */
                int uitkomst = 1;
                for (int i = 0; i < getal && !fout; i++) {
                    uitkomst *= reg_a;
                    if (uitkomst > 1000000 ||
                        uitkomst < -1000000)
                        fout = 1;
                }
                if (!fout)
                    reg_a = uitkomst;
            }
            pc++;
        } else if (str_equal_ci(woord, "kleinste") ||
                   str_equal_ci(woord, "grootste")) {
            if (!code_getal(rest, &getal))
                fout = 1;
            else if (woord[0] == 'k')   /* les 20 */
                reg_a = reg_a < getal ? reg_a : getal;
            else
                reg_a = reg_a > getal ? reg_a : getal;
            pc++;
        } else if (str_equal_ci(woord, "positief")) {
            if (reg_a < 0) reg_a = -reg_a;   /* les 21 */
            pc++;
        } else if (str_equal_ci(woord, "omkeer")) {
            reg_a = -reg_a;
            pc++;
        } else if (str_equal_ci(woord, "toon")) {
            if (!code_getal(rest, &getal) || getal < 100 ||
                getal > 2000)
                fout = 1;
            else {                   /* les 22: piep */
                print("Toon ");
                print_number(getal);
                print(" Hz\n");
                speaker_noot(getal, 200);
            }
            pc++;
        } else if (str_equal_ci(woord, "vraagtekst")) {
            print("Geef een tekst: ");   /* les 23 */
            lees_regel(code_tekst, sizeof(code_tekst));
            pc++;
        } else if (str_equal_ci(woord, "lengte")) {
            reg_a = str_len(code_tekst);  /* les 24 */
            pc++;
        } else if (str_equal_ci(woord, "schrijf")) {
            /* les 25: schrijf brief Hallo Geert
             * zet brief.txt klaar als bestand. */
            char bestandsnaam[24], txtnaam[24];
            const char *inhoud = eerste_woord(
                rest, bestandsnaam, sizeof(bestandsnaam));
            if (!eigen_naam_ok(bestandsnaam) || !*inhoud) {
                fout = 1;
            } else {
                naam_met_staart(bestandsnaam, ".txt",
                                txtnaam, sizeof(txtnaam));
                if (!bestand_zet(txtnaam, inhoud))
                    fout = 1;
                else {
                    print("Geschreven naar ");
                    print(txtnaam);
                    print("\n");
                }
            }
            pc++;
        } else if (str_equal_ci(woord, "verdubbel")) {
            reg_a *= 2;                 /* les 21 van 40 */
            pc++;
        } else if (str_equal_ci(woord, "halveer")) {
            reg_a /= 2;                 /* les 22 */
            pc++;
        } else if (str_equal_ci(woord, "kwadraat")) {
            if (reg_a > 1000 || reg_a < -1000)
                fout = 1;
            else
                reg_a *= reg_a;         /* les 23 */
            pc++;
        } else if (str_equal_ci(woord, "wortel")) {
            if (reg_a < 0) {            /* les 24 */
                print("Fout: wortel van negatief "
                      "kan niet.\n");
                fout = 1;
            } else {
                int w = 0;
                while ((w + 1) * (w + 1) <= reg_a)
                    w++;
                reg_a = w;
            }
            pc++;
        } else if (str_equal_ci(woord, "gemiddelde")) {
            if (!code_getal(rest, &getal))
                fout = 1;
            else
                reg_a = (reg_a + getal) / 2;  /* les 25 */
            pc++;
        } else if (str_equal_ci(woord, "verschil")) {
            if (!code_getal(rest, &getal))
                fout = 1;
            else {                      /* les 26 */
                reg_a -= getal;
                if (reg_a < 0)
                    reg_a = -reg_a;
            }
            pc++;
        } else if (str_equal_ci(woord, "telb") ||
                   str_equal_ci(woord, "minb") ||
                   str_equal_ci(woord, "maalb") ||
                   str_equal_ci(woord, "deelb")) {
            /* les 27: rekenen met register B */
            if (woord[0] == 't')
                reg_a += reg_b;
            else if (woord[0] == 'm' && woord[1] == 'i')
                reg_a -= reg_b;
            else if (woord[0] == 'm')
                reg_a *= reg_b;
            else if (!reg_b) {
                print("Fout: delen door nul kan niet.\n");
                fout = 1;
            } else
                reg_a /= reg_b;
            pc++;
        } else if (str_equal_ci(woord, "naarb") ||
                   str_equal_ci(woord, "naarc") ||
                   str_equal_ci(woord, "naard") ||
                   str_equal_ci(woord, "vanb") ||
                   str_equal_ci(woord, "vanc") ||
                   str_equal_ci(woord, "vand")) {
            /* les 28: registers kopieren */
            if (woord[0] == 'n') {
                if (woord[4] == 'b') reg_b = reg_a;
                else if (woord[4] == 'c') reg_c = reg_a;
                else reg_d = reg_a;
            } else {
                if (woord[3] == 'b') reg_a = reg_b;
                else if (woord[3] == 'c') reg_a = reg_c;
                else reg_a = reg_d;
            }
            pc++;
        } else if (str_equal_ci(woord, "alsnul") ||
                   str_equal_ci(woord, "alspositief") ||
                   str_equal_ci(woord, "alsnegatief")) {
            /* les 29: springen op teken van A;
             * alsnul label, alspositief label,
             * alsnegatief label */
            int springen = str_equal_ci(woord, "alsnul")
                ? reg_a == 0
                : str_equal_ci(woord, "alspositief")
                ? reg_a > 0 : reg_a < 0;
            if (!springen) {
                pc++;
            } else {
                char label[24];
                eerste_woord(rest, label, sizeof(label));
                int doel = -1;
                for (int i = 0; i < aantal; i++) {
                    char lw[24];
                    int j = 0;
                    while (instructies[i][j] &&
                           instructies[i][j] != ':' &&
                           instructies[i][j] != ' ' &&
                           j < 23) {
                        lw[j] = instructies[i][j];
                        j++;
                    }
                    lw[j] = '\0';
                    if (instructies[i][j] == ':' && j > 0 &&
                        str_equal_ci(lw, label))
                        doel = i;
                }
                if (doel < 0) {
                    print("Fout: label '");
                    print(label);
                    print("' bestaat niet.\n");
                    fout = 1;
                } else
                    pc = doel;
            }
        } else if (str_equal_ci(woord, "klokuur") ||
                   str_equal_ci(woord, "klokminuut") ||
                   str_equal_ci(woord, "klokseconde")) {
            /* les 30: klok in register A */
            struct rtc kt;
            rtc_lees(&kt);
            reg_a = str_equal_ci(woord, "klokuur")
                ? kt.hour
                : str_equal_ci(woord, "klokminuut")
                ? kt.min : kt.sec;
            pc++;
        } else if (str_equal_ci(woord, "stop")) {
            klaar = 1;
        } else if (str_equal_ci(woord, "laad")) {
            if (code_getal(rest, &getal)) reg_a = getal;
            else fout = 1;
            pc++;
        } else if (str_equal_ci(woord, "laadb")) {
            if (code_getal(rest, &getal)) reg_b = getal;
            else fout = 1;
            pc++;
        } else if (str_equal_ci(woord, "tel")) {
            if (code_getal(rest, &getal)) reg_a += getal;
            else fout = 1;
            pc++;
        } else if (str_equal_ci(woord, "min")) {
            if (code_getal(rest, &getal)) reg_a -= getal;
            else fout = 1;
            pc++;
        } else if (str_equal_ci(woord, "maal")) {
            if (code_getal(rest, &getal)) reg_a *= getal;
            else fout = 1;
            pc++;
        } else if (str_equal_ci(woord, "deel")) {
            if (!code_getal(rest, &getal) || getal == 0) {
                print("Fout: delen door nul kan niet.\n");
                fout = 1;
            } else {
                reg_a /= getal;
            }
            pc++;
        } else if (str_equal_ci(woord, "zeg")) {
            for (int i = 0; rest[i]; i++) {
                if (rest[i] == '$' &&
                    rest[i + 1] == 't' && rest[i + 2] == 'e' &&
                    rest[i + 3] == 'k' && rest[i + 4] == 's' &&
                    rest[i + 5] == 't') {
                    print(code_tekst);
                    i += 5;
                } else if (rest[i] == '$' &&
                    (rest[i + 1] == 'A' ||
                     rest[i + 1] == 'a')) {
                    print_number(reg_a);
                    i++;
                } else if (rest[i] == '$' &&
                           (rest[i + 1] == 'B' ||
                            rest[i + 1] == 'b')) {
                    print_number(reg_b);
                    i++;
                } else if (rest[i] == '$' &&
                           (rest[i + 1] == 'C' ||
                            rest[i + 1] == 'c')) {
                    print_number(reg_c);
                    i++;
                } else if (rest[i] == '$' &&
                           (rest[i + 1] == 'D' ||
                            rest[i + 1] == 'd')) {
                    print_number(reg_d);
                    i++;
                } else {
                    put_char(rest[i]);
                }
            }
            print("\n");
            pc++;
        } else if (str_equal_ci(woord, "spring") ||
                   str_equal_ci(woord, "roep") ||
                   str_equal_ci(woord, "als")) {
            char label[24];
            int springen = 1;
            if (str_equal_ci(woord, "als")) {
                /* als $A > 5 spring groot */
                char w1[24], w2[24], w3[24];
                const char *r1 = eerste_woord(rest, w1,
                                              sizeof(w1));
                const char *r2 = eerste_woord(r1, w2,
                                              sizeof(w2));
                const char *r3 = eerste_woord(r2, w3,
                                              sizeof(w3));
                eerste_woord(r3, label, sizeof(label));
                int links = reg_a;
                if (w1[0] == '$' && (w1[1] == 'B' ||
                    w1[1] == 'b')) links = reg_b;
                else if (w1[0] == '$' && (w1[1] == 'C' ||
                    w1[1] == 'c')) links = reg_c;
                else if (w1[0] == '$' && (w1[1] == 'D' ||
                    w1[1] == 'd')) links = reg_d;
                if (!code_getal(w3, &getal) &&
                    !code_getal(r2, &getal)) {
                    fout = 1;
                    break;
                }
                /* w3 is het getal, label staat in r3;
                 * spring-woord mag er tussen staan */
                {
                    char mogelijk[24];
                    const char *na = eerste_woord(
                        r3, mogelijk, sizeof(mogelijk));
                    if (str_equal_ci(mogelijk, "spring"))
                        eerste_woord(na, label,
                                     sizeof(label));
                    else
                        kopieer_tekst(label, mogelijk,
                                      sizeof(label));
                }
                if (str_equal_ci(w2, ">"))
                    springen = links > getal;
                else if (str_equal_ci(w2, "<"))
                    springen = links < getal;
                else if (str_equal_ci(w2, "="))
                    springen = links == getal;
                else if (str_equal_ci(w2, ">="))
                    springen = links >= getal;
                else if (str_equal_ci(w2, "<="))
                    springen = links <= getal;
                else
                    fout = 1;
            } else {
                eerste_woord(rest, label, sizeof(label));
            }
            if (fout)
                break;
            if (!springen) {
                pc++;
                continue;
            }
            int doel = -1;
            for (int i = 0; i < aantal; i++) {
                char lw[24];
                int j = 0;
                while (instructies[i][j] &&
                       instructies[i][j] != ':' &&
                       instructies[i][j] != ' ' && j < 23) {
                    lw[j] = instructies[i][j];
                    j++;
                }
                lw[j] = '\0';
                if (instructies[i][j] == ':' && j > 0 &&
                    str_equal_ci(lw, label))
                    doel = i;
            }
            if (doel < 0) {
                print("Fout: label '");
                print(label);
                print("' bestaat niet.\n");
                fout = 1;
                break;
            }
            if (str_equal_ci(woord, "roep")) {
                if (rp >= 8) { fout = 1; break; }
                roepstapel[rp++] = pc + 1;
            }
            pc = doel;
        } else {
            print("Fout: instructie '");
            print(woord);
            print("' ken ik niet.\n");
            fout = 1;
        }
    }
    if (!fout) {
        print("Machineprogramma '");
        print(naam);
        print("' klaar (A=");
        print_number(reg_a);
        print(", B=");
        print_number(reg_b);
        print(", C=");
        print_number(reg_c);
        print(", D=");
        print_number(reg_d);
        print(", ");
        print_number(stappen);
        print(" stappen).\n");
        char melding[64];
        int mn = voeg_toe(melding, 0, "Machineprogramma ");
        mn = voeg_toe(melding, mn, naam);
        mn = voeg_toe(melding, mn, " is klaar");
        melding_voeg_toe(melding);
        recent_voeg_toe(naam);
        char logregel[64];
        struct rtc lt;
        rtc_lees(&lt);
        int ln = voeg_twee_toe(logregel, 0, lt.hour);
        ln = voeg_toe(logregel, ln, ":");
        ln = voeg_twee_toe(logregel, ln, lt.min);
        ln = voeg_toe(logregel, ln, " ");
        ln = voeg_toe(logregel, ln, naam);
        ln = voeg_toe(logregel, ln, " (bytecode) klaar");
        log_voeg_toe(logregel);
    }
}
static void exporteer_commando(const char *arg)
{
    char naam[24];
    eerste_woord(arg ? arg : "", naam, sizeof(naam));
    int plek = *naam ? eigen_plek(naam) : -1;
    if (plek < 0) {
        print("Exporteren doe je zo, ");
        print(gebruikersnaam);
        print(":\nexporteer ochtend\n");
        return;
    }
    char txtnaam[24], inhoud[64];
    naam_met_staart(naam, ".txt", txtnaam, sizeof(txtnaam));
    kopieer_tekst(inhoud, bestanden_lijst[plek].inhoud,
                  sizeof(inhoud));
    if (!bestand_zet(txtnaam, inhoud)) {
        print("Geen plek meer voor bestanden, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    print("Programma '");
    print(naam);
    print("' staat nu ook als tekstbestand\n");
    print(txtnaam);
    print(" klaar.\nLezen kan met: lees ");
    print(txtnaam);
    print("\n");
    bewaar_tip();
}
static void importeer_commando(const char *arg)
{
    char naam[24];
    eerste_woord(arg ? arg : "", naam, sizeof(naam));
    char txtnaam[24];
    naam_met_staart(naam, ".txt", txtnaam, sizeof(txtnaam));
    int plek = *naam ? zoek_bestand(txtnaam) : -1;
    if (plek < 0 || !eigen_naam_ok(naam)) {
        print("Importeren doe je zo, ");
        print(gebruikersnaam);
        print(":\nimporteer ochtend\n");
        print("Daarvoor moet ochtend.txt bestaan,\n");
        print("bijvoorbeeld na 'exporteer ochtend'.\n");
        return;
    }
    char inhoud[64];
    kopieer_tekst(inhoud, bestanden_lijst[plek].inhoud,
                  sizeof(inhoud));
    if (!eigen_regels_ok(inhoud)) {
        print("In ");
        print(txtnaam);
        print(" staan regels die niet\n");
        print("mogen in een eigen programma.\n");
        print("Ik importeer het niet, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    char bestandsnaam[24];
    eigen_bestandsnaam(naam, bestandsnaam,
                       sizeof(bestandsnaam));
    if (!bestand_zet(bestandsnaam, inhoud)) {
        print("Geen plek meer voor bestanden, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    print("Programma '");
    print(naam);
    print("' is geimporteerd uit ");
    print(txtnaam);
    print(".\nDraaien kan met: draai ");
    print(naam);
    print("\n");
    bewaar_tip();
}


/* Uiterlijk-lessen 1-10 + codebeheer/startvolgorde
 * (lessen 19-20 van 20). */
static void uiterlijk_commando(int idx, const char *arg)
{
    char woord[24];
    eerste_woord(arg ? arg : "", woord, sizeof(woord));
    if (idx == 5 && *woord &&
        !str_equal_ci(woord, "standaard")) {
        /* begroeting <tekst>: eigen woord op bureaublad */
        kopieer_tekst(begroeting_tekst, arg,
                      sizeof(begroeting_tekst));
        uiterlijk[5] = 1;
    } else if (*woord) {
        int gevonden = -1;
        for (int i = 0; i < uiterlijk_aantal_opties(idx); i++)
            if (str_equal_ci(woord, uiterlijk_opties[idx][i]))
                gevonden = i;
        if (str_equal_ci(woord, "volgende"))
            gevonden = (uiterlijk[idx] + 1) %
                       uiterlijk_aantal_opties(idx);
        if (gevonden < 0) {
            print("Kies bij ");
            print(uiterlijk_namen[idx]);
            print(":");
            for (int i = 0;
                 i < uiterlijk_aantal_opties(idx); i++) {
                print(" ");
                print(uiterlijk_opties[idx][i]);
            }
            print("\nBijvoorbeeld: ");
            print(uiterlijk_namen[idx]);
            print(" ");
            print(uiterlijk_opties[idx][
                uiterlijk_aantal_opties(idx) - 1]);
            print("\n");
            return;
        }
        uiterlijk[idx] = gevonden;
        if (idx == 5)
            kopieer_tekst(begroeting_tekst, "HALLO",
                          sizeof(begroeting_tekst));
    }
    print(uiterlijk_namen[idx]);
    print(" staat nu op ");
    if (idx == 5)
        print(begroeting_tekst);
    else
        print(uiterlijk_opties[idx][uiterlijk[idx]]);
    print(".\nZie het in 'grafisch'. ");
    bewaar_tip();
}
static void draaicode_commando(const char *arg)
{
    draaicode_met(arg, 0);
}
static void codebeheer_commando(const char *arg, int soort)
{
    /* soort: 0 info, 1 kopieer, 2 wis */
    char naam[24];
    const char *rest = eerste_woord(arg ? arg : "", naam,
                                    sizeof(naam));
    char codenaam[24];
    naam_met_staart(naam, ".code", codenaam, sizeof(codenaam));
    int plek = *naam ? zoek_bestand(codenaam) : -1;
    if (plek < 0) {
        print(soort == 0 ? "Code-info doe je zo:\n"
                         "codeinfo tel\n"
              : soort == 1 ? "Kopieren doe je zo:\n"
                             "kopieercode tel tel2\n"
                           : "Wissen doe je zo:\n"
                             "wiscode tel\n");
        return;
    }
    if (soort == 0) {
        print("Machineprogramma '");
        print(naam);
        print("': ");
        print_number(regels_tellen(
            bestanden_lijst[plek].inhoud));
        print(" instructies, ");
        print_number(str_len(bestanden_lijst[plek].inhoud));
        print(" tekens.\n");
        print(bestanden_lijst[plek].inhoud);
        print("\nDraaien: draaicode ");
        print(naam);
        print(" - stap voor stap: debugcode ");
        print(naam);
        print("\n");
    } else if (soort == 2) {
        bestanden_lijst[plek].actief = 0;
        print("Machineprogramma '");
        print(naam);
        print("' is gewist. ");
        bewaar_tip();
    } else {
        char nieuw[24];
        eerste_woord(rest, nieuw, sizeof(nieuw));
        if (!eigen_naam_ok(nieuw)) {
            print("Kopieren doe je zo:\n"
                  "kopieercode tel tel2\n");
            return;
        }
        char inhoud[64], nieuwcode[24];
        kopieer_tekst(inhoud, bestanden_lijst[plek].inhoud,
                      sizeof(inhoud));
        naam_met_staart(nieuw, ".code", nieuwcode,
                        sizeof(nieuwcode));
        if (!bestand_zet(nieuwcode, inhoud)) {
            print("Geen plek meer voor bestanden.\n");
            return;
        }
        print("Machineprogramma '");
        print(naam);
        print("' gekopieerd naar '");
        print(nieuw);
        print("'. ");
        bewaar_tip();
    }
}
static void startvolgorde_commando(const char *arg)
{
    char woord[24];
    const char *rest = arg ? arg : "";
    eerste_woord(rest, woord, sizeof(woord));
    if (!*woord || str_equal_ci(woord, "lijst")) {
        print("Startvolgorde na opstarten:");
        if (!aantal_startvolgorde)
            print(" nog leeg");
        for (int i = 0; i < aantal_startvolgorde; i++) {
            print("\n  ");
            print_number(i + 1);
            print(". ");
            print(startvolgorde[i]);
        }
        print("\nZetten: startvolgorde ochtend feest\n");
        print("Uitzetten: startvolgorde wis\n");
        bewaar_tip();
        return;
    }
    if (str_equal_ci(woord, "wis")) {
        aantal_startvolgorde = 0;
        print("Startvolgorde uit. ");
        bewaar_tip();
        return;
    }
    char nieuw[3][24];
    int aantal = 0;
    while (*rest && aantal < 3) {
        rest = eerste_woord(rest, nieuw[aantal],
                            sizeof(nieuw[0]));
        if (!vast_eigen_bestaat(nieuw[aantal])) {
            print("Eigen programma '");
            print(nieuw[aantal]);
            print("' ken ik nog niet, ");
            print(gebruikersnaam);
            print(".\nStartvolgorde niet veranderd.\n");
            return;
        }
        aantal++;
    }
    aantal_startvolgorde = aantal;
    for (int i = 0; i < aantal; i++)
        kopieer_tekst(startvolgorde[i], nieuw[i],
                      sizeof(startvolgorde[i]));
    print("Startvolgorde staat klaar (");
    print_number(aantal);
    print(" programma's na opstarten). ");
    bewaar_tip();
}

/* Programmabeheer (lessen 26-30 van 30): versie,
 * beschrijving, vergelijken, samenvoegen en een
 * willekeurig eigen programma draaien. */
static void versieprogramma_commando(const char *arg)
{
    char naam[24];
    const char *rest = eerste_woord(arg ? arg : "", naam,
                                    sizeof(naam));
    if (!*naam || eigen_plek(naam) < 0) {
        print("Versie doe je zo, ");
        print(gebruikersnaam);
        print(":\nversieprogramma ochtend 2\n");
        print("Zonder getal toon ik de versie.\n");
        return;
    }
    char woord[24];
    eerste_woord(rest, woord, sizeof(woord));
    if (!*woord) {
        print("Programma '");
        print(naam);
        print("' is versie ");
        if (versie_van(naam))
            print_number(versie_van(naam));
        else
            print("nog geen");
        print(".\n");
        return;
    }
    int getal;
    if (!code_getal(woord, &getal) || getal < 1 ||
        getal > 999) {
        print("Versie moet 1 tot 999 zijn.\n");
        return;
    }
    int plek = -1;
    for (int i = 0; i < aantal_versie; i++)
        if (str_equal_ci(naam, versie_namen[i]))
            plek = i;
    if (plek < 0) {
        if (aantal_versie >= MAX_META) {
            print("Geen plek meer voor versies.\n");
            return;
        }
        plek = aantal_versie++;
        kopieer_tekst(versie_namen[plek], naam,
                      sizeof(versie_namen[plek]));
    }
    versie_waarden[plek] = getal;
    print("Programma '");
    print(naam);
    print("' is nu versie ");
    print_number(getal);
    print(". ");
    bewaar_tip();
}
static void beschrijfprogramma_commando(const char *arg)
{
    char naam[24];
    const char *rest = eerste_woord(arg ? arg : "", naam,
                                    sizeof(naam));
    if (!*naam || eigen_plek(naam) < 0) {
        print("Beschrijven doe je zo, ");
        print(gebruikersnaam);
        print(":\nbeschrijfprogramma ochtend "
              "Mijn ochtendroutine\n");
        return;
    }
    if (!*rest) {
        print("Beschrijving van '");
        print(naam);
        print("': ");
        print(beschrijf_van(naam) ? beschrijf_van(naam)
                                  : "nog geen");
        print("\n");
        return;
    }
    int plek = -1;
    for (int i = 0; i < aantal_beschrijf; i++)
        if (str_equal_ci(naam, beschrijf_namen[i]))
            plek = i;
    if (plek < 0) {
        if (aantal_beschrijf >= MAX_META) {
            print("Geen plek meer voor beschrijvingen.\n");
            return;
        }
        plek = aantal_beschrijf++;
        kopieer_tekst(beschrijf_namen[plek], naam,
                      sizeof(beschrijf_namen[plek]));
    }
    kopieer_tekst(beschrijf_teksten[plek], rest,
                  sizeof(beschrijf_teksten[plek]));
    print("Beschrijving van '");
    print(naam);
    print("' staat klaar. ");
    bewaar_tip();
}
static void vergelijkprogramma_commando(const char *arg)
{
    char een[24], twee[24];
    const char *rest = eerste_woord(arg ? arg : "", een,
                                    sizeof(een));
    eerste_woord(rest, twee, sizeof(twee));
    int plek1 = *een ? eigen_plek(een) : -1;
    int plek2 = *twee ? eigen_plek(twee) : -1;
    if (plek1 < 0 || plek2 < 0) {
        print("Vergelijken doe je zo, ");
        print(gebruikersnaam);
        print(":\nvergelijkprogramma ochtend feest\n");
        return;
    }
    const char *inhoud1 = bestanden_lijst[plek1].inhoud;
    const char *inhoud2 = bestanden_lijst[plek2].inhoud;
    print(een);
    print(": ");
    print_number(regels_tellen(inhoud1));
    print(" regels, ");
    print_number(str_len(inhoud1));
    print(" tekens, versie ");
    print_number(versie_van(een));
    print("\n");
    print(twee);
    print(": ");
    print_number(regels_tellen(inhoud2));
    print(" regels, ");
    print_number(str_len(inhoud2));
    print(" tekens, versie ");
    print_number(versie_van(twee));
    print("\n");
    print(str_equal_ci(inhoud1, inhoud2)
        ? "Ze zijn precies hetzelfde.\n"
        : "Ze zijn verschillend.\n");
}
static void samenvoegprogramma_commando(const char *arg)
{
    char een[24], twee[24], nieuw[24];
    const char *rest = eerste_woord(arg ? arg : "", een,
                                    sizeof(een));
    rest = eerste_woord(rest, twee, sizeof(twee));
    eerste_woord(rest, nieuw, sizeof(nieuw));
    int plek1 = *een ? eigen_plek(een) : -1;
    int plek2 = *twee ? eigen_plek(twee) : -1;
    if (plek1 < 0 || plek2 < 0 || !eigen_naam_ok(nieuw) ||
        eigen_plek(nieuw) >= 0) {
        print("Samenvoegen doe je zo, ");
        print(gebruikersnaam);
        print(":\nsamenvoegprogramma ochtend feest "
              "samen\n");
        print("De nieuwe naam moet nog vrij zijn.\n");
        return;
    }
    char inhoud[64];
    if (str_len(bestanden_lijst[plek1].inhoud) +
        str_len(bestanden_lijst[plek2].inhoud) + 1 > 63) {
        print("Samen zijn ze te lang (max 63 tekens), ");
        print(gebruikersnaam);
        print(".\nIk voeg ze niet samen.\n");
        return;
    }
    int n = voeg_toe(inhoud, 0, bestanden_lijst[plek1].inhoud);
    n = voeg_toe(inhoud, n, ";");
    n = voeg_toe(inhoud, n, bestanden_lijst[plek2].inhoud);
    if (!eigen_regels_ok(inhoud)) {
        print("Samen zijn ze te lang (max 63 tekens), ");
        print(gebruikersnaam);
        print(".\nIk voeg ze niet samen.\n");
        return;
    }
    char bestandsnaam[24];
    eigen_bestandsnaam(nieuw, bestandsnaam,
                       sizeof(bestandsnaam));
    if (!bestand_zet(bestandsnaam, inhoud)) {
        print("Geen plek meer voor bestanden.\n");
        return;
    }
    print("Programma '");
    print(nieuw);
    print("' is gemaakt uit '");
    print(een);
    print("' en '");
    print(twee);
    print("'.\nDraaien kan met: draai ");
    print(nieuw);
    print("\n");
    bewaar_tip();
}
static void willekeurigprogramma_commando(void)
{
    int aantal = gfx_eigen_aantal();
    if (!aantal) {
        print("Je hebt nog geen eigen programma, ");
        print(gebruikersnaam);
        print(".\nMaak er een met: maak programma "
              "ochtend zeg Hallo\n");
        return;
    }
    const char *vol = gfx_eigen_naam(toeval(aantal));
    char naam[24];
    int lengte = str_len(vol);
    if (lengte > 10)
        lengte -= 10;           /* .programma eraf */
    int j = 0;
    while (j < lengte && j < 23) {
        naam[j] = vol[j];
        j++;
    }
    naam[j] = '\0';
    print("Alissa kiest willekeurig: ");
    print(naam);
    print("\n");
    eigen_programma_draai(naam);
}

/* Programmabeheer (lessen 31-40 van 40): tellen,
 * langste/kortste, alfabetisch, zoeken in code,
 * code tellen, alles draaien, alles wissen met
 * bevestiging en een rapport. */
static int code_plek_tel(int *instructies)
{
    int aantal = 0;
    *instructies = 0;
    for (int i = 0; i < MAX_BESTANDEN; i++) {
        const char *naam = bestanden_lijst[i].naam;
        int l = str_len(naam);
        if (!bestanden_lijst[i].actief ||
            bestanden_lijst[i].map != huidige_map ||
            l <= 5 || !str_equal_ci(naam + l - 5, ".code"))
            continue;
        aantal++;
        *instructies += regels_tellen(
            bestanden_lijst[i].inhoud);
    }
    return aantal;
}
static void telprogramma_commando(const char *arg)
{
    char naam[24];
    eerste_woord(arg ? arg : "", naam, sizeof(naam));
    int plek = *naam ? eigen_plek(naam) : -1;
    if (plek < 0) {
        print("Tellen doe je zo, ");
        print(gebruikersnaam);
        print(":\ntelprogramma ochtend\n");
        return;
    }
    const char *inhoud = bestanden_lijst[plek].inhoud;
    print("Programma '");
    print(naam);
    print("': ");
    print_number(regels_tellen(inhoud));
    print(" regels, ");
    print_number(str_len(inhoud));
    print(" tekens, versie ");
    print_number(versie_van(naam));
    print(".\n");
}
static void uitersteprogramma_commando(int langste)
{
    int beste = -1, beste_lengte = langste ? -1 : 100000;
    for (int i = 0; i < MAX_BESTANDEN; i++) {
        const char *naam = bestanden_lijst[i].naam;
        int l = str_len(naam);
        if (!bestanden_lijst[i].actief ||
            bestanden_lijst[i].map != huidige_map ||
            l <= 10 ||
            !str_equal_ci(naam + l - 10, ".programma"))
            continue;
        int lengte = str_len(bestanden_lijst[i].inhoud);
        if (langste ? lengte > beste_lengte
                    : lengte < beste_lengte) {
            beste = i;
            beste_lengte = lengte;
        }
    }
    if (beste < 0) {
        print("Je hebt nog geen eigen programma, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    print(langste ? "Langste eigen programma: "
                  : "Kortste eigen programma: ");
    const char *naam = bestanden_lijst[beste].naam;
    for (int j = 0; j < str_len(naam) - 10; j++)
        put_char(naam[j]);
    print(" (");
    print_number(beste_lengte);
    print(" tekens, ");
    print_number(regels_tellen(
        bestanden_lijst[beste].inhoud));
    print(" regels).\n");
}
static void alfabetischprogramma_commando(void)
{
    char namen[16][24];
    int aantal = 0;
    for (int i = 0; i < gfx_eigen_aantal() && aantal < 16;
         i++) {
        const char *vol = gfx_eigen_naam(i);
        int lengte = str_len(vol);
        if (lengte > 10)
            lengte -= 10;
        int j = 0;
        while (j < lengte && j < 23) {
            namen[aantal][j] = vol[j];
            j++;
        }
        namen[aantal][j] = '\0';
        aantal++;
    }
    if (!aantal) {
        print("Je hebt nog geen eigen programma, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    for (int i = 0; i < aantal; i++)
        for (int j = i + 1; j < aantal; j++) {
            int a = 0;
            while (namen[i][a] && namen[j][a] &&
                   (namen[i][a] | 32) == (namen[j][a] | 32))
                a++;
            if ((namen[i][a] | 32) > (namen[j][a] | 32)) {
                char tijdelijk[24];
                kopieer_tekst(tijdelijk, namen[i],
                              sizeof(tijdelijk));
                kopieer_tekst(namen[i], namen[j],
                              sizeof(namen[i]));
                kopieer_tekst(namen[j], tijdelijk,
                              sizeof(namen[j]));
            }
        }
    print("Eigen programma's alfabetisch:\n");
    for (int i = 0; i < aantal; i++) {
        print("  ");
        print(namen[i]);
        print("\n");
    }
}
static void vindcode_commando(const char *arg)
{
    char term[24];
    eerste_woord(arg ? arg : "", term, sizeof(term));
    if (!*term) {
        print("Zoeken in machineprogramma's doe je zo:\n"
              "vindcode verdubbel\n");
        return;
    }
    int gevonden = 0;
    for (int i = 0; i < MAX_BESTANDEN; i++) {
        const char *naam = bestanden_lijst[i].naam;
        int l = str_len(naam);
        if (!bestanden_lijst[i].actief ||
            bestanden_lijst[i].map != huidige_map ||
            l <= 5 || !str_equal_ci(naam + l - 5, ".code") ||
            !gfx_bevat_ci(bestanden_lijst[i].inhoud, term))
            continue;
        print("  ");
        for (int j = 0; j < l - 5; j++)
            put_char(naam[j]);
        print(": ");
        print(bestanden_lijst[i].inhoud);
        print("\n");
        gevonden++;
    }
    if (!gevonden) {
        print("Niks gevonden voor '");
        print(term);
        print("' in je machineprogramma's.\n");
    }
}
static void telcode_commando(void)
{
    int instructies;
    int aantal = code_plek_tel(&instructies);
    print("Machineprogramma's: ");
    print_number(aantal);
    print(", samen ");
    print_number(instructies);
    print(" instructies.\n");
    print("Lijst: code - draaien: draaicode tel\n");
}
static void langstecode_commando(void)
{
    int beste = -1, beste_lengte = -1;
    for (int i = 0; i < MAX_BESTANDEN; i++) {
        const char *naam = bestanden_lijst[i].naam;
        int l = str_len(naam);
        if (!bestanden_lijst[i].actief ||
            bestanden_lijst[i].map != huidige_map ||
            l <= 5 || !str_equal_ci(naam + l - 5, ".code"))
            continue;
        int lengte = str_len(bestanden_lijst[i].inhoud);
        if (lengte > beste_lengte) {
            beste = i;
            beste_lengte = lengte;
        }
    }
    if (beste < 0) {
        print("Je hebt nog geen machineprogramma, ");
        print(gebruikersnaam);
        print(".\nMaak er een met: maakcode tel\n");
        return;
    }
    print("Langste machineprogramma: ");
    const char *naam = bestanden_lijst[beste].naam;
    for (int j = 0; j < str_len(naam) - 5; j++)
        put_char(naam[j]);
    print(" (");
    print_number(beste_lengte);
    print(" tekens, ");
    print_number(regels_tellen(
        bestanden_lijst[beste].inhoud));
    print(" instructies).\n");
}
static void draaialleprogrammas_commando(void)
{
    char namen[16][24];
    int aantal = 0;
    for (int i = 0; i < gfx_eigen_aantal() && aantal < 16;
         i++) {
        const char *vol = gfx_eigen_naam(i);
        int lengte = str_len(vol);
        if (lengte > 10)
            lengte -= 10;
        int j = 0;
        while (j < lengte && j < 23) {
            namen[aantal][j] = vol[j];
            j++;
        }
        namen[aantal][j] = '\0';
        aantal++;
    }
    if (!aantal) {
        print("Je hebt nog geen eigen programma, ");
        print(gebruikersnaam);
        print(".\n");
        return;
    }
    print("Alissa draait al je eigen programma's (");
    print_number(aantal);
    print("):\n");
    for (int i = 0; i < aantal; i++) {
        print("- ");
        print(namen[i]);
        print(":\n");
        eigen_programma_draai(namen[i]);
    }
    print("Alle eigen programma's zijn gedraaid.\n");
}
static void wisalleprogrammas_commando(const char *arg)
{
    char woord[24];
    eerste_woord(arg ? arg : "", woord, sizeof(woord));
    if (!str_equal_ci(woord, "ja")) {
        print("Alle eigen programma's wissen? "
              "Dat kan niet ongedaan.\n");
        print("Bevestig met: wisalleprogrammas ja\n");
        return;
    }
    int gewist = 0;
    for (int i = 0; i < MAX_BESTANDEN; i++) {
        const char *naam = bestanden_lijst[i].naam;
        int l = str_len(naam);
        if (bestanden_lijst[i].actief &&
            bestanden_lijst[i].map == huidige_map &&
            l > 10 &&
            str_equal_ci(naam + l - 10, ".programma")) {
            bestanden_lijst[i].actief = 0;
            gewist++;
        }
    }
    print_number(gewist);
    print(" eigen programma's gewist. ");
    bewaar_tip();
}
static void programmarapport_commando(void)
{
    int instructies;
    int code_aantal = code_plek_tel(&instructies);
    print("Programmarapport van Geert:\n");
    print("  eigen programma's: ");
    print_number(gfx_eigen_aantal());
    print("\n  machineprogramma's: ");
    print_number(code_aantal);
    print(" (");
    print_number(instructies);
    print(" instructies)\n  favorieten: ");
    print_number(aantal_favoriet);
    print("\n  groepen: ");
    print_number(aantal_groep);
    print("\n  snelkoppelingen: ");
    print_number(aantal_vast);
    print("\n  uiterlijk-keuzes: ");
    print_number(UITERLIJK_AANTAL);
    print("\n  thema: ");
    print(thema_namen[thema_mode]);
    print(", accent: ");
    print(accent_namen[accent_idx]);
    print("\nEerlijk: bytecode draait Coldcore zelf, "
          "eigen programma's voert Alissa uit; nog "
          "geen Windows- of Mac-machinecode.\n");
}

/* --- Zoeken in alles (nieuwe reeks, les 10 van 20) ---
 * 'vind melk' (of 'zoeken melk') zoekt zonder hoofdletter-
 * gevoeligheid in alles wat Geert genoteerd heeft: notitie,
 * taken, agenda, boodschappen, herinneringen, mappen,
 * bestanden (naam en inhoud, in alle mappen), calorieen
 * en sport. Een stuk van een woord mag ook, bijvoorbeeld
 * 'vind mel'. In tekst toont Alissa de eerste 12
 * resultaten; in de grafische chat zegt ze hoeveel er
 * zijn en wat het eerste resultaat is. Let op: 'zoek'
 * blijft het DNS-commando (zoek coldmania.be). */
#define VIND_MAX_TONEN 12

static int vind_treffer(const char *regel, int toon,
                        char *eerste, int max, int aantal)
{
    if (eerste && max > 0 && !eerste[0])
        kopieer_tekst(eerste, regel, max);
    if (toon && aantal < VIND_MAX_TONEN) {
        print("  ");
        print(regel);
        put_char('\n');
    }
    return aantal + 1;
}

static int vind_loop(const char *term, int toon,
                     char *eerste, int max)
{
    int aantal = 0;
    char regel[176];
    int n;
    if (eerste && max > 0)
        eerste[0] = '\0';
    if (!term || !*term)
        return 0;

    if (heeft_notitie && gfx_bevat_ci(notitie_tekst, term)) {
        n = voeg_toe(regel, 0, "Notitie: ");
        n = voeg_toe(regel, n, notitie_tekst);
        aantal = vind_treffer(regel, toon, eerste, max, aantal);
    }
    for (int i = 0; i < aantal_taken; i++) {
        if (!gfx_bevat_ci(taken_lijst[i], term))
            continue;
        n = voeg_toe(regel, 0, "Taak ");
        n = voeg_getal_toe(regel, n, i + 1);
        n = voeg_toe(regel, n, taken_klaar[i] ? " [x]: " : " [ ]: ");
        n = voeg_toe(regel, n, taken_lijst[i]);
        aantal = vind_treffer(regel, toon, eerste, max, aantal);
    }
    for (int i = 0; i < aantal_agenda; i++) {
        if (!gfx_bevat_ci(agenda_lijst[i], term))
            continue;
        n = voeg_toe(regel, 0, "Agenda ");
        n = voeg_getal_toe(regel, n, i + 1);
        n = voeg_toe(regel, n, ": ");
        n = voeg_toe(regel, n, agenda_lijst[i]);
        aantal = vind_treffer(regel, toon, eerste, max, aantal);
    }
    for (int i = 0; i < aantal_boodschappen; i++) {
        if (!gfx_bevat_ci(boodschappen_lijst[i], term))
            continue;
        n = voeg_toe(regel, 0, "Boodschap ");
        n = voeg_getal_toe(regel, n, i + 1);
        n = voeg_toe(regel, n,
                     boodschappen_gekocht[i] ? " [x]: " : " [ ]: ");
        n = voeg_toe(regel, n, boodschappen_lijst[i]);
        aantal = vind_treffer(regel, toon, eerste, max, aantal);
    }
    for (int i = 0; i < aantal_herinneringen; i++) {
        if (!gfx_bevat_ci(herinnering_teksten[i], term) &&
            !gfx_bevat_ci(herinnering_datums[i], term))
            continue;
        n = voeg_toe(regel, 0, "Herinnering ");
        n = voeg_toe(regel, n, herinnering_datums[i]);
        n = voeg_toe(regel, n, ": ");
        n = voeg_toe(regel, n, herinnering_teksten[i]);
        aantal = vind_treffer(regel, toon, eerste, max, aantal);
    }
    for (int i = 0; i < aantal_mappen; i++) {
        if (!gfx_bevat_ci(map_namen[i], term))
            continue;
        n = voeg_toe(regel, 0, "Map: start");
        if (i != 0) {
            n = voeg_toe(regel, n, "/");
            n = voeg_toe(regel, n, map_namen[i]);
        }
        aantal = vind_treffer(regel, toon, eerste, max, aantal);
    }
    for (int i = 0; i < MAX_BESTANDEN; i++) {
        if (!bestanden_lijst[i].actief)
            continue;
        if (!gfx_bevat_ci(bestanden_lijst[i].naam, term) &&
            !gfx_bevat_ci(bestanden_lijst[i].inhoud, term) &&
            !gfx_bevat_ci(map_namen[bestanden_lijst[i].map], term))
            continue;
        n = voeg_toe(regel, 0, "Bestand start");
        if (bestanden_lijst[i].map != 0) {
            n = voeg_toe(regel, n, "/");
            n = voeg_toe(regel, n,
                         map_namen[bestanden_lijst[i].map]);
        }
        n = voeg_toe(regel, n, "/");
        n = voeg_toe(regel, n, bestanden_lijst[i].naam);
        n = voeg_toe(regel, n, ": ");
        n = voeg_toe(regel, n, bestanden_lijst[i].inhoud);
        aantal = vind_treffer(regel, toon, eerste, max, aantal);
    }
    for (int i = 0; i < aantal_calorieen; i++) {
        if (!gfx_bevat_ci(calorie_namen[i], term) &&
            !gfx_bevat_ci(calorie_datums[i], term))
            continue;
        n = voeg_toe(regel, 0, "Calorie ");
        n = voeg_toe(regel, n, calorie_datums[i]);
        n = voeg_toe(regel, n, ": ");
        n = voeg_getal_toe(regel, n, calorie_kcal[i]);
        n = voeg_toe(regel, n, " kcal ");
        n = voeg_toe(regel, n, calorie_namen[i]);
        aantal = vind_treffer(regel, toon, eerste, max, aantal);
    }
    for (int i = 0; i < aantal_sport; i++) {
        if (!gfx_bevat_ci(sport_soorten[i], term) &&
            !gfx_bevat_ci(sport_datums[i], term))
            continue;
        n = voeg_toe(regel, 0, "Sport ");
        n = voeg_toe(regel, n, sport_datums[i]);
        n = voeg_toe(regel, n, ": ");
        n = voeg_getal_toe(regel, n, sport_minuten[i]);
        n = voeg_toe(regel, n, " min ");
        n = voeg_toe(regel, n, sport_soorten[i]);
        aantal = vind_treffer(regel, toon, eerste, max, aantal);
    }
    for (int i = 0; i < aantal_aandelen; i++) {
        if (!gfx_bevat_ci(aandeel_namen[i], term) &&
            !gfx_bevat_ci("aandeel dividend", term))
            continue;
        char aantal_tekst[20], netto_tekst[24];
        aandelen_getal_tekst(aantal_tekst, 0,
                             aandeel_aantallen[i]);
        aandelen_euro_tekst(netto_tekst,
            aandelen_netto(aandeel_aantallen[i] *
                           aandeel_dividend_cent[i]));
        n = voeg_toe(regel, 0, "Aandeel ");
        n = voeg_toe(regel, n, aandeel_namen[i]);
        n = voeg_toe(regel, n, ": ");
        n = voeg_toe(regel, n, aantal_tekst);
        n = voeg_toe(regel, n, " x, netto ");
        n = voeg_toe(regel, n, netto_tekst);
        n = voeg_toe(regel, n, " euro dividend/jaar");
        aantal = vind_treffer(regel, toon, eerste, max, aantal);
    }
    for (int i = 0; i < aantal_kosten; i++) {
        if (!gfx_bevat_ci(kost_namen[i], term) &&
            !gfx_bevat_ci("kost kosten abonnement", term))
            continue;
        char maand_tekst[24];
        aandelen_euro_tekst(maand_tekst,
                            kost_per_maand_cent(i));
        n = voeg_toe(regel, 0, "Kost ");
        n = voeg_toe(regel, n, kost_namen[i]);
        n = voeg_toe(regel, n, ": ");
        n = voeg_toe(regel, n, maand_tekst);
        n = voeg_toe(regel, n, " euro/maand");
        aantal = vind_treffer(regel, toon, eerste, max, aantal);
    }
    return aantal;
}

static int vind_resultaten(const char *term, char *eerste,
                           int max)
{
    return vind_loop(term, 0, eerste, max);
}

static void vind(const char *arg)
{
    char buf[48];
    if (!arg || !*arg) {
        print("Waar moet ik naar zoeken? ");
        lees_regel(buf, sizeof(buf));
        arg = buf;
    }
    if (!*arg) {
        print("Niets ingevuld. Bijvoorbeeld: vind melk\n");
        print("Ik zoek in je notitie, taken, agenda,\n");
        print("boodschappen, herinneringen, mappen,\n");
        print("bestanden, calorieen, sport, aandelen en kosten.\n");
        return;
    }
    print("Ik zoek naar '");
    print(arg);
    print("' in alles wat ge genoteerd hebt, ");
    print(gebruikersnaam);
    print(":\n");
    int aantal = vind_loop(arg, 1, 0, 0);
    if (!aantal) {
        print("Niets gevonden. Probeer een korter woord,\n");
        print("bijvoorbeeld: vind mel\n");
        return;
    }
    print("Gevonden: ");
    print_number(aantal);
    print(aantal == 1 ? " resultaat" : " resultaten");
    if (aantal > VIND_MAX_TONEN) {
        print(" (ik toon de eerste ");
        print_number(VIND_MAX_TONEN);
        print(")");
    }
    print(".\n");
}


/* --- Les 10 van 10: bewaren op schijf (ATA PIO) ---
 * Coldcore schrijft instellingen, notitie, taken, agenda,
 * boodschappen, mappen, bestanden en (les 13 van 20) de
 * tekening uit de Teken-app naar een vaste plek in
 * de schijfimage (LBA 1024, 16 sectoren = 8 KiB, ruim voorbij
 * bootloader en kernel). Bij het opstarten leest hij ze terug,
 * zodat alles blijft staan na herstart.
 * Eerlijk: dit werkt met de QEMU-schijfimage (IDE/ATA).
 * Op een echte usb-stick kan Geert nog niet schrijven; daarvoor
 * is later een usb-driver nodig. De slotcode bewaren we bewust
 * NIET op schijf, anders stond die leesbaar in de image.
 * Veiligheid: er wordt alleen geschreven als sector 0 echt de
 * Geert-bootloader is (handtekening + tekst "Coldcore"), zodat
 * we nooit zomaar op een andere schijf schrijven. */
#define OPSLAG_LBA      1024
#define OPSLAG_SECTOREN 16
static u8 opslag_buf[OPSLAG_SECTOREN * 512];

static int ata_wacht(int drq_nodig)
{
    for (int i = 0; i < 1000000; i++) {
        u8 status = inb(0x1f7);
        if (status == 0xff)
            return 0;               /* geen schijf aan de bus */
        if (status & 0x01)
            return 0;               /* fout */
        if (!(status & 0x80) && (!drq_nodig || (status & 0x08)))
            return 1;
    }
    return 0;                       /* time-out */
}

static int ata_sector(int schrijven, u32 lba, u8 *buf)
{
    outb(0x3f6, 0x02);              /* geen interrupts, wij pollen */
    if (!ata_wacht(0))
        return 0;
    outb(0x1f6, (u8)(0xe0 | ((lba >> 24) & 0x0f)));  /* master, LBA */
    for (int i = 0; i < 4; i++)
        (void)inb(0x3f6);           /* 400 ns wachten */
    if (!ata_wacht(0))
        return 0;
    outb(0x1f2, 1);                 /* een sector */
    outb(0x1f3, (u8)lba);
    outb(0x1f4, (u8)(lba >> 8));
    outb(0x1f5, (u8)(lba >> 16));
    outb(0x1f7, schrijven ? 0x30 : 0x20);
    if (!ata_wacht(1))
        return 0;
    if (schrijven) {
        for (int i = 0; i < 256; i++)
            outw(0x1f0, (u16)(buf[i * 2] | (buf[i * 2 + 1] << 8)));
        outb(0x1f7, 0xe7);          /* flush: echt naar schijf */
        return ata_wacht(0);
    }
    for (int i = 0; i < 256; i++) {
        u16 w = inw(0x1f0);
        buf[i * 2] = (u8)w;
        buf[i * 2 + 1] = (u8)(w >> 8);
    }
    return 1;
}

/* Is dit echt de Geert-schijfimage? */
static int opslag_schijf_ok(void)
{
    static u8 sector0[512];
    if (!ata_sector(0, 0, sector0))
        return 0;
    if (sector0[510] != 0x55 || sector0[511] != 0xaa)
        return 0;
    const char *zoek = "Coldcore";
    for (int i = 0; i < 512 - 8; i++) {
        int j = 0;
        while (j < 8 && sector0[i + j] == (u8)zoek[j])
            j++;
        if (j == 8)
            return 1;
    }
    return 0;
}

static int opslag_pos;
static void opslag_tekst(const char *tekst)
{
    while (*tekst && opslag_pos < (int)sizeof(opslag_buf) - 1)
        opslag_buf[opslag_pos++] = (u8)*tekst++;
}
static void opslag_regel(const char *sleutel, const char *waarde)
{
    opslag_tekst(sleutel);
    opslag_tekst("=");
    opslag_tekst(waarde);
    opslag_tekst("\n");
}
static void opslag_vlag_regel(const char *sleutel, int vlag,
                              const char *waarde)
{
    opslag_tekst(sleutel);
    opslag_tekst(vlag ? "=1|" : "=0|");
    opslag_tekst(waarde);
    opslag_tekst("\n");
}

static int opslag_bewaar(void)
{
    if (!opslag_schijf_ok())
        return 0;
    for (unsigned i = 0; i < sizeof(opslag_buf); i++)
        opslag_buf[i] = 0;
    opslag_pos = 0;
    opslag_tekst("GEERT-OPSLAG-1\n");
    opslag_regel("naam", gebruikersnaam);
    opslag_regel("kleur", kleur_naam);
    opslag_regel("achtergrond",
                 achtergrond_namen[achtergrond_thema]);
    /* Les 1 van 10: snelkoppelingen mee op schijf */
    for (int i = 0; i < aantal_vast; i++)
        opslag_regel("vast", vast_namen[i]);
    for (int i = 0; i < aantal_icoon; i++) {
        char waarde[40];
        int n = voeg_toe(waarde, 0, icoon_namen[i]);
        n = voeg_toe(waarde, n, "|");
        n = voeg_toe(waarde, n,
                     icoon_kleurnamen[icoon_kleur_idx[i] & 7]);
        opslag_regel("icoon", waarde);
    }
    if (opstart_naam[0])
        opslag_regel("opstart", opstart_naam);
    /* Lessen 1-20: thema, accent, widget, favorieten,
     * groepen en snelstart mee op schijf */
    opslag_regel("thema", thema_namen[thema_mode]);
    opslag_regel("accent", accent_namen[accent_idx]);
    opslag_regel("widget", widget_namen[widget_mode]);
    for (int i = 0; i < UITERLIJK_AANTAL; i++)
        if (i != 5)
            opslag_regel(uiterlijk_namen[i],
                         uiterlijk_opties[i][uiterlijk[i]]);
    for (int i = 0; i < aantal_versie; i++) {
        char waarde[40];
        int n = voeg_toe(waarde, 0, versie_namen[i]);
        n = voeg_toe(waarde, n, "|");
        voeg_getal_toe(waarde, n, versie_waarden[i]);
        opslag_regel("versie", waarde);
    }
    for (int i = 0; i < aantal_beschrijf; i++) {
        char waarde[80];
        int n = voeg_toe(waarde, 0, beschrijf_namen[i]);
        n = voeg_toe(waarde, n, "|");
        voeg_toe(waarde, n, beschrijf_teksten[i]);
        opslag_regel("beschrijf", waarde);
    }
    opslag_regel("begroeting", begroeting_tekst);
    for (int i = 0; i < aantal_startvolgorde; i++)
        opslag_regel("startvolgorde", startvolgorde[i]);
    for (int i = 0; i < aantal_favoriet; i++)
        opslag_regel("favoriet", favoriet_namen[i]);
    for (int i = 0; i < aantal_groep; i++) {
        char waarde[40];
        int n = voeg_toe(waarde, 0, groep_programmas[i]);
        n = voeg_toe(waarde, n, "|");
        n = voeg_toe(waarde, n, groep_namen[i]);
        opslag_regel("groep", waarde);
    }
    for (int i = 0; i < 4; i++) {
        if (!snelstart_namen[i][0])
            continue;
        char waarde[40];
        waarde[0] = (char)('1' + i);
        waarde[1] = '|';
        waarde[2] = '\0';
        voeg_toe(waarde, 2, snelstart_namen[i]);
        opslag_regel("snelstart", waarde);
    }
    opslag_vlag_regel("muziek", wil_muziek, "");
    opslag_vlag_regel("grapjes", wil_grapjes, "");
    opslag_vlag_regel("stem", vrouwenstem, "");
    if (heeft_notitie)
        opslag_regel("notitie", notitie_tekst);
    for (int i = 0; i < aantal_taken; i++)
        opslag_vlag_regel("taak", taken_klaar[i], taken_lijst[i]);
    for (int i = 0; i < aantal_agenda; i++)
        opslag_regel("agenda", agenda_lijst[i]);
    for (int i = 0; i < aantal_boodschappen; i++)
        opslag_vlag_regel("koop", boodschappen_gekocht[i],
                          boodschappen_lijst[i]);
    for (int i = 1; i < aantal_mappen; i++)
        opslag_regel("map", map_namen[i]);
    for (int i = 0; i < MAX_BESTANDEN; i++) {
        if (!bestanden_lijst[i].actief)
            continue;
        char kop[8];
        kop[0] = (char)('0' + bestanden_lijst[i].map);
        kop[1] = '|';
        kop[2] = '\0';
        opslag_tekst("bestand=");
        opslag_tekst(kop);
        opslag_tekst(bestanden_lijst[i].naam);
        opslag_tekst("|");
        opslag_tekst(bestanden_lijst[i].inhoud);
        opslag_tekst("\n");
    }
    /* Les 16 van 20: ook de gewichten mee op schijf,
     * als tienden plus datum, bijvoorbeeld 911|14-12-2026. */
    for (int i = 0; i < aantal_gewichten; i++) {
        char waarde[24];
        int n = 0;
        int v = gewichten[i];
        char omgekeerd[8];
        int m = 0;
        while (v > 0) {
            omgekeerd[m++] = (char)('0' + v % 10);
            v /= 10;
        }
        while (m > 0)
            waarde[n++] = omgekeerd[--m];
        waarde[n++] = '|';
        for (int j = 0; gewicht_datums[i][j] && n < 22; j++)
            waarde[n++] = gewicht_datums[i][j];
        waarde[n] = '\0';
        opslag_regel("gewicht", waarde);
    }
    /* Les 18 van 20: ook de calorieen mee op schijf,
     * als kcal|datum|naam, bijvoorbeeld
     * 350|14-12-2026|ontbijt. */
    for (int i = 0; i < aantal_calorieen; i++) {
        char waarde[64];
        int n = 0;
        int v = calorie_kcal[i];
        char omgekeerd[8];
        int m = 0;
        while (v > 0) {
            omgekeerd[m++] = (char)('0' + v % 10);
            v /= 10;
        }
        while (m > 0)
            waarde[n++] = omgekeerd[--m];
        waarde[n++] = '|';
        for (int j = 0; calorie_datums[i][j] && n < 60; j++)
            waarde[n++] = calorie_datums[i][j];
        waarde[n++] = '|';
        for (int j = 0; calorie_namen[i][j] && n < 62; j++)
            waarde[n++] = calorie_namen[i][j];
        waarde[n] = '\0';
        opslag_regel("calorie", waarde);
    }
    /* Nieuwe reeks les 1: ook het water mee op schijf,
     * als glazen|datum, bijvoorbeeld 3|14-12-2026. */
    for (int i = 0; i < aantal_waterdagen; i++) {
        char waarde[24];
        int n = 0;
        int v = water_glazen[i];
        char omgekeerd[8];
        int m = 0;
        if (!v)
            waarde[n++] = '0';
        while (v > 0) {
            omgekeerd[m++] = (char)('0' + v % 10);
            v /= 10;
        }
        while (m > 0)
            waarde[n++] = omgekeerd[--m];
        waarde[n++] = '|';
        for (int j = 0; water_datums[i][j] && n < 22; j++)
            waarde[n++] = water_datums[i][j];
        waarde[n] = '\0';
        opslag_regel("water", waarde);
    }
    /* Nieuwe reeks les 2: ook de slaap mee op schijf,
     * als minuten|datum, bijvoorbeeld 450|14-12-2026. */
    for (int i = 0; i < aantal_slaapdagen; i++) {
        char waarde[24];
        int n = 0;
        int v = slaap_minuten[i];
        char omgekeerd[8];
        int m = 0;
        while (v > 0) {
            omgekeerd[m++] = (char)('0' + v % 10);
            v /= 10;
        }
        while (m > 0)
            waarde[n++] = omgekeerd[--m];
        waarde[n++] = '|';
        for (int j = 0; slaap_datums[i][j] && n < 22; j++)
            waarde[n++] = slaap_datums[i][j];
        waarde[n] = '\0';
        opslag_regel("slaap", waarde);
    }
    /* Nieuwe reeks les 3: ook de bloeddruk mee op
     * schijf, als boven|onder|pols|datum, bijvoorbeeld
     * 131|79|76|14-12-2026. */
    for (int i = 0; i < aantal_bloeddruk; i++) {
        char waarde[32];
        int n = 0;
        int getallen[3];
        getallen[0] = bd_boven[i];
        getallen[1] = bd_onder[i];
        getallen[2] = bd_pols[i];
        for (int g = 0; g < 3; g++) {
            int v = getallen[g];
            char omgekeerd[8];
            int m = 0;
            if (!v)
                waarde[n++] = '0';
            while (v > 0) {
                omgekeerd[m++] = (char)('0' + v % 10);
                v /= 10;
            }
            while (m > 0)
                waarde[n++] = omgekeerd[--m];
            waarde[n++] = '|';
        }
        for (int j = 0; bd_datums[i][j] && n < 30; j++)
            waarde[n++] = bd_datums[i][j];
        waarde[n] = '\0';
        opslag_regel("bloeddruk", waarde);
    }
    /* Nieuwe reeks les 4: ook de routine mee op
     * schijf, als afgevinkte bits|datum, bijvoorbeeld
     * 13|14-12-2026. Alleen als er iets afgevinkt is. */
    if (routine_gedaan && routine_datum[0]) {
        char waarde[24];
        int n = 0;
        int v = routine_gedaan;
        char omgekeerd[8];
        int m = 0;
        while (v > 0) {
            omgekeerd[m++] = (char)('0' + v % 10);
            v /= 10;
        }
        while (m > 0)
            waarde[n++] = omgekeerd[--m];
        waarde[n++] = '|';
        for (int j = 0; routine_datum[j] && n < 22; j++)
            waarde[n++] = routine_datum[j];
        waarde[n] = '\0';
        opslag_regel("routine", waarde);
    }
    /* Nieuwe reeks les 5: ook de plantendagen mee op
     * schijf, als datum per regel, bijvoorbeeld
     * planten=14-12-2026. */
    for (int i = 0; i < aantal_plantendagen; i++)
        opslag_regel("planten", planten_datums[i]);
    /* Nieuwe reeks les 6: ook de sport mee op schijf,
     * als minuten|datum|soort, bijvoorbeeld
     * sport=20|14-12-2026|roeien. */
    for (int i = 0; i < aantal_sport; i++) {
        char waarde[40];
        int n = 0;
        int v = sport_minuten[i];
        char omgekeerd[8];
        int m = 0;
        while (v > 0) {
            omgekeerd[m++] = (char)('0' + v % 10);
            v /= 10;
        }
        while (m > 0)
            waarde[n++] = omgekeerd[--m];
        waarde[n++] = '|';
        for (int j = 0; sport_datums[i][j] && n < 36; j++)
            waarde[n++] = sport_datums[i][j];
        waarde[n++] = '|';
        for (int j = 0; sport_soorten[i][j] && n < 38; j++)
            waarde[n++] = sport_soorten[i][j];
        waarde[n] = '\0';
        opslag_regel("sport", waarde);
    }
    /* Nieuwe reeks les 7: ook het aquarium mee op
     * schijf, als tienden|datum, bijvoorbeeld
     * aquarium=231|14-12-2026. */
    for (int i = 0; i < aantal_aquarium; i++) {
        char waarde[24];
        int n = 0;
        int v = aquarium_tienden[i];
        char omgekeerd[8];
        int m = 0;
        while (v > 0) {
            omgekeerd[m++] = (char)('0' + v % 10);
            v /= 10;
        }
        while (m > 0)
            waarde[n++] = omgekeerd[--m];
        waarde[n++] = '|';
        for (int j = 0; aquarium_datums[i][j] && n < 22; j++)
            waarde[n++] = aquarium_datums[i][j];
        waarde[n] = '\0';
        opslag_regel("aquarium", waarde);
    }
    /* Nieuwe reeks les 8: ook de herinneringen mee op
     * schijf, als datum|tekst, bijvoorbeeld
     * herinnering=15-12-2026|planten water. */
    for (int i = 0; i < aantal_herinneringen; i++) {
        char waarde[56];
        int n = 0;
        for (int j = 0; herinnering_datums[i][j] && n < 54; j++)
            waarde[n++] = herinnering_datums[i][j];
        waarde[n++] = '|';
        for (int j = 0; herinnering_teksten[i][j] && n < 54; j++)
            waarde[n++] = herinnering_teksten[i][j];
        waarde[n] = '\0';
        opslag_regel("herinnering", waarde);
    }
    /* Nieuwe reeks les 9: ook de stappen mee op
     * schijf, als aantal|datum, bijvoorbeeld
     * stappen=6500|14-12-2026. */
    for (int i = 0; i < aantal_stappendagen; i++) {
        char waarde[24];
        int n = 0;
        int v = stappen_aantallen[i];
        char omgekeerd[8];
        int m = 0;
        while (v > 0) {
            omgekeerd[m++] = (char)('0' + v % 10);
            v /= 10;
        }
        while (m > 0)
            waarde[n++] = omgekeerd[--m];
        waarde[n++] = '|';
        for (int j = 0; stappen_datums[i][j] && n < 22; j++)
            waarde[n++] = stappen_datums[i][j];
        waarde[n] = '\0';
        opslag_regel("stappen", waarde);
    }
    /* Nieuwe reeks les 13: ook de snelcommando's mee
     * op schijf, als naam|commando, bijvoorbeeld
     * snel=ochtend|vandaag. */
    for (int i = 0; i < aantal_snel; i++) {
        char waarde[SNEL_NAAM_LENGTE + SNEL_DOEL_LENGTE];
        int n = 0;
        for (int j = 0; snel_namen[i][j] &&
             n < (int)sizeof(waarde) - 1; j++)
            waarde[n++] = snel_namen[i][j];
        waarde[n++] = '|';
        for (int j = 0; snel_doelen[i][j] &&
             n < (int)sizeof(waarde) - 1; j++)
            waarde[n++] = snel_doelen[i][j];
        waarde[n] = '\0';
        opslag_regel("snel", waarde);
    }
    /* Nieuwe reeks les 14: ook de aandelen mee op
     * schijf, als naam|aantal|dividendcent|koerscent,
     * bijvoorbeeld aandeel=proximus|5862|30|644. */
    for (int i = 0; i < aantal_aandelen; i++) {
        char waarde[64];
        int n = 0;
        for (int j = 0; aandeel_namen[i][j] && n < 60; j++)
            waarde[n++] = aandeel_namen[i][j];
        int getallen[3];
        getallen[0] = aandeel_aantallen[i];
        getallen[1] = aandeel_dividend_cent[i];
        getallen[2] = aandeel_koers_cent[i];
        for (int g = 0; g < 3; g++) {
            waarde[n++] = '|';
            int v = getallen[g];
            char omgekeerd[12];
            int m = 0;
            if (!v)
                omgekeerd[m++] = '0';
            while (v > 0) {
                omgekeerd[m++] = (char)('0' + v % 10);
                v /= 10;
            }
            while (m > 0 && n < 62)
                waarde[n++] = omgekeerd[--m];
        }
        waarde[n] = '\0';
        opslag_regel("aandeel", waarde);
    }
    /* Nieuwe reeks les 15: ook de maandkosten mee op
     * schijf, als naam|centen|perjaar, bijvoorbeeld
     * kost=internet|4999|0. */
    for (int i = 0; i < aantal_kosten; i++) {
        char waarde[64];
        int n = 0;
        for (int j = 0; kost_namen[i][j] && n < 60; j++)
            waarde[n++] = kost_namen[i][j];
        int getallen[2];
        getallen[0] = kost_cent[i];
        getallen[1] = kost_per_jaar[i];
        for (int g = 0; g < 2; g++) {
            waarde[n++] = '|';
            int v = getallen[g];
            char omgekeerd[12];
            int m = 0;
            if (!v)
                omgekeerd[m++] = '0';
            while (v > 0) {
                omgekeerd[m++] = (char)('0' + v % 10);
                v /= 10;
            }
            while (m > 0 && n < 62)
                waarde[n++] = omgekeerd[--m];
        }
        waarde[n] = '\0';
        opslag_regel("kost", waarde);
    }
    /* Les 13 van 20: ook de tekening mee op schijf, rij
     * per rij als cijfers 0-7 (kleurindex per cel), plus
     * de gekozen kleur. Leeg tekenvel = niets bewaren. */
    if (gfx_teken_heeft()) {
        char kleur_tekst[2];
        kleur_tekst[0] = (char)('0' + gfx_teken_kleur);
        kleur_tekst[1] = '\0';
        opslag_regel("tekenkleur", kleur_tekst);
        for (int y = 0; y < TEKEN_HOOG; y++) {
            char rij[TEKEN_BREED + 1];
            for (int x = 0; x < TEKEN_BREED; x++)
                rij[x] = (char)('0' +
                    gfx_teken_vel[y * TEKEN_BREED + x]);
            rij[TEKEN_BREED] = '\0';
            opslag_regel("teken", rij);
        }
    }
    u32 som = 0;
    for (int i = 0; i < opslag_pos; i++)
        som += opslag_buf[i];
    char som_tekst[16];
    int n = 0;
    u32 rest = som;
    if (!rest)
        som_tekst[n++] = '0';
    char omgekeerd[16];
    int m = 0;
    while (rest) {
        omgekeerd[m++] = (char)('0' + rest % 10);
        rest /= 10;
    }
    while (m > 0)
        som_tekst[n++] = omgekeerd[--m];
    som_tekst[n] = '\0';
    opslag_regel("som", som_tekst);
    opslag_tekst("einde\n");
    for (int i = 0; i < OPSLAG_SECTOREN; i++)
        if (!ata_sector(1, OPSLAG_LBA + i, opslag_buf + i * 512))
            return 0;
    return 1;
}

static int opslag_begint(const char *regel, const char *sleutel)
{
    int i = 0;
    while (sleutel[i]) {
        if (regel[i] != sleutel[i])
            return 0;
        i++;
    }
    return regel[i] == '=';
}

static int opslag_laden(void)
{
    if (!opslag_schijf_ok())
        return 0;
    for (int i = 0; i < OPSLAG_SECTOREN; i++)
        if (!ata_sector(0, OPSLAG_LBA + i, opslag_buf + i * 512))
            return 0;
    const char *kop = "GEERT-OPSLAG-1\n";
    for (int i = 0; kop[i]; i++)
        if (opslag_buf[i] != (u8)kop[i])
            return 0;
    /* Controlegetal nakijken voor we iets overnemen */
    int som_plek = -1;
    for (int i = 0; i < (int)sizeof(opslag_buf) - 5; i++) {
        if (opslag_buf[i] == '\n' && opslag_buf[i + 1] == 's' &&
            opslag_buf[i + 2] == 'o' && opslag_buf[i + 3] == 'm' &&
            opslag_buf[i + 4] == '=') {
            som_plek = i + 1;
            break;
        }
    }
    if (som_plek < 0)
        return 0;
    u32 som = 0;
    for (int i = 0; i < som_plek; i++)
        som += opslag_buf[i];
    u32 bewaard = 0;
    for (int i = som_plek + 4; opslag_buf[i] >= '0' &&
         opslag_buf[i] <= '9'; i++)
        bewaard = bewaard * 10 + (u32)(opslag_buf[i] - '0');
    if (som != bewaard)
        return 0;

    /* Alles leegmaken en opnieuw vullen uit de regels */
    aantal_taken = 0;
    aantal_agenda = 0;
    aantal_boodschappen = 0;
    aantal_mappen = 1;
    huidige_map = 0;
    heeft_notitie = 0;
    notitie_tekst[0] = '\0';
    aantal_gewichten = 0;           /* les 16 van 20 */
    aantal_calorieen = 0;           /* les 18 van 20 */
    aantal_waterdagen = 0;          /* nieuwe reeks les 1 */
    aantal_slaapdagen = 0;          /* nieuwe reeks les 2 */
    aantal_bloeddruk = 0;           /* nieuwe reeks les 3 */
    routine_gedaan = 0;             /* nieuwe reeks les 4 */
    routine_datum[0] = '\0';
    aantal_plantendagen = 0;        /* nieuwe reeks les 5 */
    aantal_sport = 0;               /* nieuwe reeks les 6 */
    aantal_aquarium = 0;            /* nieuwe reeks les 7 */
    aantal_herinneringen = 0;       /* nieuwe reeks les 8 */
    aantal_stappendagen = 0;        /* nieuwe reeks les 9 */
    aantal_snel = 0;                /* nieuwe reeks les 13 */
    aantal_aandelen = 0;            /* nieuwe reeks les 14 */
    aantal_kosten = 0;              /* nieuwe reeks les 15 */
    aantal_startvolgorde = 0;       /* les 20 van 20 */
    {
        static const int standaard[UITERLIJK_AANTAL] = {
            0,1,1,1,0,0,0,0,0,1,
            1,0,0,0,0,0,0,0,0,0,0,0,1,1,0,
            1,0,0,1,1,1,1,1,1,0,0,0,1,1,0,0,0,0,0,1
        };
        for (int i = 0; i < UITERLIJK_AANTAL; i++)
            uiterlijk[i] = standaard[i];
    }
    aantal_versie = 0;
    aantal_beschrijf = 0;
    kopieer_tekst(begroeting_tekst, "HALLO",
                  sizeof(begroeting_tekst));
    aantal_favoriet = 0;            /* lessen 1-20 */
    aantal_groep = 0;
    for (int i = 0; i < 4; i++)
        snelstart_namen[i][0] = '\0';
    thema_zet(0);
    accent_zet(0);
    widget_mode = 1;
    for (int i = 0; i < MAX_BESTANDEN; i++)
        bestanden_lijst[i].actief = 0;
    for (int i = 0; i < TEKEN_BREED * TEKEN_HOOG; i++)
        gfx_teken_vel[i] = 0;
    int teken_rij = 0;              /* les 13 van 20 */

    int pos = 15;                   /* na "GEERT-OPSLAG-1\n" */
    while (pos < som_plek) {
        char regel[160];
        int lengte = 0;
        while (pos < som_plek && opslag_buf[pos] != '\n' &&
               lengte < (int)sizeof(regel) - 1)
            regel[lengte++] = (char)opslag_buf[pos++];
        regel[lengte] = '\0';
        pos++;                      /* de newline overslaan */
        const char *waarde = regel;
        while (*waarde && *waarde != '=')
            waarde++;
        if (*waarde == '=')
            waarde++;
        if (opslag_begint(regel, "naam") && *waarde)
            kopieer_tekst(gebruikersnaam, waarde,
                          sizeof(gebruikersnaam));
        else if (opslag_begint(regel, "kleur") && *waarde)
            kopieer_tekst(kleur_naam, waarde, sizeof(kleur_naam));
        else if (opslag_begint(regel, "achtergrond")) {
            int thema = achtergrond_zoek(waarde);
            if (thema >= 0)
                achtergrond_thema = thema;
        }
        else if (opslag_begint(regel, "muziek"))
            wil_muziek = waarde[0] == '1';
        else if (opslag_begint(regel, "grapjes"))
            wil_grapjes = waarde[0] == '1';
        else if (opslag_begint(regel, "stem"))
            vrouwenstem = waarde[0] == '1';
        else if (opslag_begint(regel, "notitie")) {
            kopieer_tekst(notitie_tekst, waarde,
                          sizeof(notitie_tekst));
            heeft_notitie = 1;
        } else if (opslag_begint(regel, "taak") &&
                   aantal_taken < MAX_TAKEN && waarde[1] == '|') {
            taken_klaar[aantal_taken] = waarde[0] == '1';
            kopieer_tekst(taken_lijst[aantal_taken], waarde + 2,
                          sizeof(taken_lijst[0]));
            aantal_taken++;
        } else if (opslag_begint(regel, "agenda") &&
                   aantal_agenda < MAX_AGENDA) {
            kopieer_tekst(agenda_lijst[aantal_agenda], waarde,
                          sizeof(agenda_lijst[0]));
            aantal_agenda++;
        } else if (opslag_begint(regel, "koop") &&
                   aantal_boodschappen < MAX_BOODSCHAPPEN &&
                   waarde[1] == '|') {
            boodschappen_gekocht[aantal_boodschappen] =
                waarde[0] == '1';
            kopieer_tekst(boodschappen_lijst[aantal_boodschappen],
                          waarde + 2, sizeof(boodschappen_lijst[0]));
            aantal_boodschappen++;
        } else if (opslag_begint(regel, "map") &&
                   aantal_mappen < MAX_MAPPEN && *waarde) {
            kopieer_tekst(map_namen[aantal_mappen], waarde,
                          sizeof(map_namen[0]));
            aantal_mappen++;
        } else if (opslag_begint(regel, "gewicht") &&
                   aantal_gewichten < MAX_GEWICHTEN) {
            int v = 0;
            const char *p = waarde;
            while (*p >= '0' && *p <= '9') {
                v = v * 10 + (*p - '0');
                p++;
            }
            if (v >= 300 && v <= 3000 && *p == '|') {
                gewichten[aantal_gewichten] = v;
                kopieer_tekst(gewicht_datums[aantal_gewichten],
                              p + 1,
                              sizeof(gewicht_datums[0]));
                aantal_gewichten++;
            }
        } else if (opslag_begint(regel, "calorie") &&
                   aantal_calorieen < MAX_CALORIEEN) {
            int v = 0;
            const char *p = waarde;
            while (*p >= '0' && *p <= '9') {
                v = v * 10 + (*p - '0');
                p++;
            }
            if (v >= 1 && v <= 5000 && *p == '|') {
                const char *datum = p + 1;
                const char *naam = datum;
                while (*naam && *naam != '|')
                    naam++;
                if (*naam == '|') {
                    calorie_kcal[aantal_calorieen] = v;
                    int j = 0;
                    while (datum[j] && datum[j] != '|' &&
                           j < (int)sizeof(calorie_datums[0]) - 1) {
                        calorie_datums[aantal_calorieen][j] = datum[j];
                        j++;
                    }
                    calorie_datums[aantal_calorieen][j] = '\0';
                    kopieer_tekst(calorie_namen[aantal_calorieen],
                                  naam + 1,
                                  sizeof(calorie_namen[0]));
                    aantal_calorieen++;
                }
            }
        } else if (opslag_begint(regel, "water") &&
                   aantal_waterdagen < MAX_WATERDAGEN) {
            int v = 0;
            const char *p = waarde;
            while (*p >= '0' && *p <= '9') {
                v = v * 10 + (*p - '0');
                p++;
            }
            if (v >= 0 && v <= 100 && *p == '|') {
                water_glazen[aantal_waterdagen] = v;
                kopieer_tekst(water_datums[aantal_waterdagen],
                              p + 1,
                              sizeof(water_datums[0]));
                aantal_waterdagen++;
            }
        } else if (opslag_begint(regel, "slaap") &&
                   aantal_slaapdagen < MAX_SLAAPDAGEN) {
            int v = 0;
            const char *p = waarde;
            while (*p >= '0' && *p <= '9') {
                v = v * 10 + (*p - '0');
                p++;
            }
            if (v >= 1 && v <= 16 * 60 && *p == '|' &&
                datum_sleutel(p + 1)) {
                slaap_minuten[aantal_slaapdagen] = v;
                kopieer_tekst(slaap_datums[aantal_slaapdagen],
                              p + 1,
                              sizeof(slaap_datums[0]));
                aantal_slaapdagen++;
            }
        } else if (opslag_begint(regel, "bloeddruk") &&
                   aantal_bloeddruk < MAX_BLOEDDRUK) {
            int getallen[3] = { 0, 0, 0 };
            const char *p = waarde;
            int ok = 1;
            for (int g = 0; ok && g < 3; g++) {
                int v = 0, cijfers = 0;
                while (*p >= '0' && *p <= '9') {
                    v = v * 10 + (*p - '0');
                    p++;
                    cijfers++;
                }
                ok = cijfers && *p == '|';
                if (ok)
                    p++;
                getallen[g] = v;
            }
            if (ok && getallen[0] >= 60 &&
                getallen[0] <= 260 && getallen[1] >= 30 &&
                getallen[1] <= 180 &&
                getallen[0] > getallen[1] &&
                (!getallen[2] || (getallen[2] >= 30 &&
                                  getallen[2] <= 220)) &&
                datum_sleutel(p)) {
                bd_boven[aantal_bloeddruk] = getallen[0];
                bd_onder[aantal_bloeddruk] = getallen[1];
                bd_pols[aantal_bloeddruk] = getallen[2];
                kopieer_tekst(bd_datums[aantal_bloeddruk], p,
                              sizeof(bd_datums[0]));
                aantal_bloeddruk++;
            }
        } else if (opslag_begint(regel, "routine")) {
            int v = 0;
            const char *p = waarde;
            while (*p >= '0' && *p <= '9') {
                v = v * 10 + (*p - '0');
                p++;
            }
            if (v >= 0 && v < (1 << ROUTINE_AANTAL) &&
                *p == '|' && datum_sleutel(p + 1)) {
                routine_gedaan = v;
                kopieer_tekst(routine_datum, p + 1,
                              sizeof(routine_datum));
            }
        } else if (opslag_begint(regel, "planten") &&
                   aantal_plantendagen < MAX_PLANTENDAGEN &&
                   datum_sleutel(waarde)) {
            kopieer_tekst(planten_datums[aantal_plantendagen],
                          waarde,
                          sizeof(planten_datums[0]));
            aantal_plantendagen++;
        } else if (opslag_begint(regel, "sport") &&
                   aantal_sport < MAX_SPORT) {
            /* minuten|datum|soort */
            int v = 0, cijfers = 0;
            const char *p = waarde;
            while (*p >= '0' && *p <= '9') {
                v = v * 10 + (*p - '0');
                p++;
                cijfers++;
            }
            if (cijfers && v >= 1 && v <= 600 && *p == '|') {
                p++;
                char datum[12];
                int j = 0;
                while (p[j] && p[j] != '|' && j < 11) {
                    datum[j] = p[j];
                    j++;
                }
                datum[j] = '\0';
                if (p[j] == '|' && datum_sleutel(datum) &&
                    p[j + 1]) {
                    sport_minuten[aantal_sport] = v;
                    kopieer_tekst(sport_datums[aantal_sport],
                                  datum,
                                  sizeof(sport_datums[0]));
                    kopieer_tekst(sport_soorten[aantal_sport],
                                  p + j + 1,
                                  sizeof(sport_soorten[0]));
                    aantal_sport++;
                }
            }
        } else if (opslag_begint(regel, "aquarium") &&
                   aantal_aquarium < MAX_AQUARIUM) {
            /* tienden|datum */
            int v = 0, cijfers = 0;
            const char *p = waarde;
            while (*p >= '0' && *p <= '9') {
                v = v * 10 + (*p - '0');
                p++;
                cijfers++;
            }
            if (cijfers && v >= 100 && v <= 350 &&
                *p == '|' && datum_sleutel(p + 1)) {
                aquarium_tienden[aantal_aquarium] = v;
                kopieer_tekst(aquarium_datums[aantal_aquarium],
                              p + 1,
                              sizeof(aquarium_datums[0]));
                aantal_aquarium++;
            }
        } else if (opslag_begint(regel, "herinnering") &&
                   aantal_herinneringen < MAX_HERINNERINGEN) {
            /* datum|tekst, datum altijd dd-mm-jjjj */
            char datum[12];
            int j = 0;
            while (waarde[j] && waarde[j] != '|' && j < 11) {
                datum[j] = waarde[j];
                j++;
            }
            datum[j] = '\0';
            char gecontroleerd[12];
            if (waarde[j] == '|' && waarde[j + 1] &&
                herinnering_parse_datumwoord(datum,
                                             gecontroleerd)) {
                kopieer_tekst(
                    herinnering_datums[aantal_herinneringen],
                    gecontroleerd,
                    sizeof(herinnering_datums[0]));
                kopieer_tekst(
                    herinnering_teksten[aantal_herinneringen],
                    waarde + j + 1,
                    sizeof(herinnering_teksten[0]));
                aantal_herinneringen++;
            }
        } else if (opslag_begint(regel, "stappen") &&
                   aantal_stappendagen < MAX_STAPPEN) {
            /* aantal|datum */
            int v = 0, cijfers = 0;
            const char *p = waarde;
            while (*p >= '0' && *p <= '9') {
                v = v * 10 + (*p - '0');
                p++;
                cijfers++;
            }
            if (cijfers && v >= 1 && v <= 60000 &&
                *p == '|' && datum_sleutel(p + 1)) {
                stappen_aantallen[aantal_stappendagen] = v;
                kopieer_tekst(
                    stappen_datums[aantal_stappendagen],
                    p + 1, sizeof(stappen_datums[0]));
                aantal_stappendagen++;
            }
        } else if (opslag_begint(regel, "aandeel")) {
            /* naam|aantal|dividendcent|koerscent */
            char naam[AANDEEL_NAAM_LENGTE];
            int j = 0;
            while (waarde[j] && waarde[j] != '|' &&
                   j < AANDEEL_NAAM_LENGTE - 1) {
                naam[j] = waarde[j];
                j++;
            }
            naam[j] = '\0';
            const char *p = waarde + j;
            int getallen[3] = { 0, 0, 0 };
            int ok = *p == '|' && aandelen_naam_ok(naam);
            for (int g = 0; ok && g < 3; g++) {
                p++;            /* de | overslaan */
                int v = 0, cijfers = 0;
                while (*p >= '0' && *p <= '9') {
                    v = v * 10 + (*p - '0');
                    if (v > 1000000)
                        ok = 0;
                    p++;
                    cijfers++;
                }
                ok = ok && cijfers &&
                     (g == 2 ? *p == '\0' : *p == '|');
                getallen[g] = v;
            }
            if (ok && getallen[0] >= 1 &&
                getallen[0] <= 100000 &&
                getallen[1] <= 10000 &&
                getallen[2] <= 100000)
                aandelen_zet(naam, getallen[0],
                             getallen[1], getallen[2], 0);
        } else if (opslag_begint(regel, "kost")) {
            /* naam|centen|perjaar */
            char naam[AANDEEL_NAAM_LENGTE];
            int j = 0;
            while (waarde[j] && waarde[j] != '|' &&
                   j < AANDEEL_NAAM_LENGTE - 1) {
                naam[j] = waarde[j];
                j++;
            }
            naam[j] = '\0';
            const char *p = waarde + j;
            int getallen[2] = { 0, 0 };
            int ok = *p == '|' && aandelen_naam_ok(naam);
            for (int g = 0; ok && g < 2; g++) {
                p++;            /* de | overslaan */
                int v = 0, cijfers = 0;
                while (*p >= '0' && *p <= '9') {
                    v = v * 10 + (*p - '0');
                    if (v > 10000000)
                        ok = 0;
                    p++;
                    cijfers++;
                }
                ok = ok && cijfers &&
                     (g == 1 ? *p == '\0' : *p == '|');
                getallen[g] = v;
            }
            if (ok && getallen[0] >= 1 && getallen[1] <= 1)
                kosten_zet(naam, getallen[0],
                           getallen[1], 0);
        } else if (opslag_begint(regel, "snel")) {
            /* naam|commando */
            char naam[SNEL_NAAM_LENGTE];
            int j = 0;
            while (waarde[j] && waarde[j] != '|' &&
                   j < SNEL_NAAM_LENGTE - 1) {
                naam[j] = waarde[j];
                j++;
            }
            naam[j] = '\0';
            if (waarde[j] == '|' && snel_naam_ok(naam) &&
                !snel_is_ingebouwd(naam) &&
                snel_doel_ok(waarde + j + 1))
                snel_zet(naam, waarde + j + 1);
        } else if (opslag_begint(regel, "icoon") &&
                   aantal_icoon < MAX_ICOON) {
            char naam[24];
            int j = 0;
            while (waarde[j] && waarde[j] != '|' && j < 23) {
                naam[j] = waarde[j];
                j++;
            }
            naam[j] = '\0';
            if (waarde[j] == '|' && *naam &&
                icoon_index(naam) < 0) {
                for (int k = 0; k < 8; k++)
                    if (str_equal_ci(waarde + j + 1,
                                     icoon_kleurnamen[k])) {
                        kopieer_tekst(
                            icoon_namen[aantal_icoon], naam,
                            sizeof(icoon_namen[0]));
                        icoon_kleur_idx[aantal_icoon] = k;
                        aantal_icoon++;
                    }
            }
        } else if (opslag_begint(regel, "opstart") &&
                   *waarde) {
            kopieer_tekst(opstart_naam, waarde,
                          sizeof(opstart_naam));
        } else if (opslag_begint(regel, "vast") && *waarde &&
                   aantal_vast < MAX_VAST &&
                   vast_index(waarde) < 0) {
            /* Snelkoppeling teruglezen; het programma
             * zelf komt als bestand= verderop, dus hier
             * nog niet controleren of het bestaat. */
            kopieer_tekst(vast_namen[aantal_vast++], waarde,
                          sizeof(vast_namen[0]));
        } else if (opslag_begint(regel, "begroeting") &&
                   *waarde) {
            kopieer_tekst(begroeting_tekst, waarde,
                          sizeof(begroeting_tekst));
            uiterlijk[5] =
                str_equal_ci(waarde, "HALLO") ? 0 : 1;
        } else if (opslag_begint(regel, "startvolgorde") &&
                   *waarde && aantal_startvolgorde < 3) {
            kopieer_tekst(
                startvolgorde[aantal_startvolgorde++], waarde,
                sizeof(startvolgorde[0]));
        } else if (opslag_begint(regel, "versie") &&
                   *waarde && aantal_versie < MAX_META) {
            int j = 0;
            while (waarde[j] && waarde[j] != '|' && j < 23) {
                versie_namen[aantal_versie][j] = waarde[j];
                j++;
            }
            versie_namen[aantal_versie][j] = '\0';
            int getal;
            if (waarde[j] == '|' &&
                code_getal(waarde + j + 1, &getal) &&
                getal >= 1 && getal <= 999) {
                versie_waarden[aantal_versie] = getal;
                aantal_versie++;
            }
        } else if (opslag_begint(regel, "beschrijf") &&
                   *waarde && aantal_beschrijf < MAX_META) {
            int j = 0;
            while (waarde[j] && waarde[j] != '|' && j < 23) {
                beschrijf_namen[aantal_beschrijf][j] =
                    waarde[j];
                j++;
            }
            beschrijf_namen[aantal_beschrijf][j] = '\0';
            if (waarde[j] == '|' && waarde[j + 1]) {
                kopieer_tekst(
                    beschrijf_teksten[aantal_beschrijf],
                    waarde + j + 1,
                    sizeof(beschrijf_teksten[0]));
                aantal_beschrijf++;
            }
        } else if (opslag_begint(regel, "hoeken") ||
                   opslag_begint(regel, "schaduw") ||
                   opslag_begint(regel, "docklabels") ||
                   opslag_begint(regel, "dockstipjes") ||
                   opslag_begint(regel, "menubalk") ||
                   opslag_begint(regel, "klokseconden") ||
                   opslag_begint(regel, "letterstijl") ||
                   opslag_begint(regel, "cursor") ||
                   opslag_begint(regel, "vergroting") ||
                   opslag_begint(regel, "vensterrand") ||
                   opslag_begint(regel, "titellocatie") ||
                   opslag_begint(regel, "stoplicht") ||
                   opslag_begint(regel, "icoonvorm") ||
                   opslag_begint(regel, "patroon") ||
                   opslag_begint(regel, "begroetingkleur") ||
                   opslag_begint(regel, "klokformaat") ||
                   opslag_begint(regel, "datumstijl") ||
                   opslag_begint(regel, "dockgrootte") ||
                   opslag_begint(regel, "kaartenstijl") ||
                   opslag_begint(regel, "meldingenstijl") ||
                   opslag_begint(regel, "widgetstijl") ||
                   opslag_begint(regel, "vastlabels") ||
                   opslag_begint(regel, "menulabels") ||
                   opslag_begint(regel, "werkplekstart") ||
                   opslag_begint(regel, "kaarttitel") ||
                   opslag_begint(regel, "titelbalkstijl") ||
                   opslag_begint(regel, "stoplichtgrootte") ||
                   opslag_begint(regel, "dockrand") ||
                   opslag_begint(regel, "dockglans") ||
                   opslag_begint(regel, "menulogo") ||
                   opslag_begint(regel, "klokpil") ||
                   opslag_begint(regel,
                                 "begroetingschaduw") ||
                   opslag_begint(regel, "alissapil") ||
                   opslag_begint(regel, "kaarttitelkleur") ||
                   opslag_begint(regel, "docklabelkleur") ||
                   opslag_begint(regel,
                                 "snelkoppelinggrootte") ||
                   opslag_begint(regel, "prikkertje") ||
                   opslag_begint(regel, "favorietster") ||
                   opslag_begint(regel, "meldingenkleur") ||
                   opslag_begint(regel, "widgetkleur") ||
                   opslag_begint(regel, "patroonkleur") ||
                   opslag_begint(regel, "patroongrootte") ||
                   opslag_begint(regel, "cursorgrootte") ||
                   opslag_begint(regel, "dockhoverlabel")) {
            for (int i = 0; i < UITERLIJK_AANTAL; i++) {
                if (i == 5 || !opslag_begint(regel,
                        uiterlijk_namen[i]))
                    continue;
                for (int j = 0;
                     j < uiterlijk_aantal_opties(i); j++)
                    if (str_equal_ci(waarde,
                            uiterlijk_opties[i][j]))
                        uiterlijk[i] = j;
            }
        } else if (opslag_begint(regel, "thema")) {
            for (int i = 0; i < 3; i++)
                if (str_equal_ci(waarde, thema_namen[i]))
                    thema_zet(i);
        } else if (opslag_begint(regel, "accent")) {
            for (int i = 0; i < 6; i++)
                if (str_equal_ci(waarde, accent_namen[i]))
                    accent_zet(i);
        } else if (opslag_begint(regel, "widget")) {
            for (int i = 0; i < 5; i++)
                if (str_equal_ci(waarde, widget_namen[i]))
                    widget_mode = i;
        } else if (opslag_begint(regel, "favoriet") &&
                   *waarde && aantal_favoriet < MAX_FAVORIET &&
                   favoriet_index(waarde) < 0) {
            kopieer_tekst(favoriet_namen[aantal_favoriet++],
                          waarde, sizeof(favoriet_namen[0]));
        } else if (opslag_begint(regel, "groep") && *waarde &&
                   aantal_groep < MAX_GROEP) {
            int j = 0;
            while (waarde[j] && waarde[j] != '|' && j < 23) {
                groep_programmas[aantal_groep][j] = waarde[j];
                j++;
            }
            groep_programmas[aantal_groep][j] = '\0';
            if (waarde[j] == '|') {
                kopieer_tekst(groep_namen[aantal_groep],
                              waarde + j + 1,
                              sizeof(groep_namen[0]));
                aantal_groep++;
            }
        } else if (opslag_begint(regel, "snelstart") &&
                   waarde[0] >= '1' && waarde[0] <= '4' &&
                   waarde[1] == '|' && waarde[2]) {
            kopieer_tekst(snelstart_namen[waarde[0] - '1'],
                          waarde + 2,
                          sizeof(snelstart_namen[0]));
        } else if (opslag_begint(regel, "tekenkleur") &&
                   waarde[0] >= '0' && waarde[0] <= '7') {
            gfx_teken_kleur = waarde[0] - '0';
        } else if (opslag_begint(regel, "teken") &&
                   teken_rij < TEKEN_HOOG) {
            /* Eén rij van de tekening: cijfers 0-7 */
            for (int x = 0; x < TEKEN_BREED && waarde[x]; x++)
                if (waarde[x] >= '0' && waarde[x] <= '7')
                    gfx_teken_vel[teken_rij * TEKEN_BREED + x] =
                        (u8)(waarde[x] - '0');
            teken_rij++;
        } else if (opslag_begint(regel, "bestand") &&
                   waarde[0] >= '0' && waarde[0] <= '7' &&
                   waarde[1] == '|') {
            int map = waarde[0] - '0';
            const char *naam = waarde + 2;
            const char *inhoud = naam;
            while (*inhoud && *inhoud != '|')
                inhoud++;
            if (*inhoud == '|' && map < aantal_mappen) {
                for (int i = 0; i < MAX_BESTANDEN; i++) {
                    if (bestanden_lijst[i].actief)
                        continue;
                    bestanden_lijst[i].actief = 1;
                    bestanden_lijst[i].map = map;
                    int j = 0;
                    while (naam[j] && naam[j] != '|' &&
                           j < (int)sizeof(bestanden_lijst[i].naam) - 1) {
                        bestanden_lijst[i].naam[j] = naam[j];
                        j++;
                    }
                    bestanden_lijst[i].naam[j] = '\0';
                    kopieer_tekst(bestanden_lijst[i].inhoud,
                                  inhoud + 1,
                                  sizeof(bestanden_lijst[i].inhoud));
                    break;
                }
            }
        }
    }
    /* Kleur meteen toepassen */
    static const char *kleuren[] = {
        "zwart", "blauw", "groen", "cyaan", "rood", "paars", "bruin"
    };
    for (int i = 0; i < 7; i++)
        if (str_equal_ci(kleur_naam, kleuren[i]))
            zet_kleur(i);
    opslag_geladen = 1;
    return 1;
}

static void bewaar(void)
{
    if (!opslag_bewaar()) {
        print("Bewaren lukt niet, ");
        print(gebruikersnaam);
        print(".\nIk vind geen Geert-schijf om op te schrijven.\n");
        print("Dit werkt met de QEMU-schijfimage;\n");
        print("op een echte usb-stick kan ik nog niet schrijven.\n");
        return;
    }
    int bestanden_aantal = 0;
    for (int i = 0; i < MAX_BESTANDEN; i++)
        if (bestanden_lijst[i].actief)
            bestanden_aantal++;
    print("Bewaard op schijf, ");
    print(gebruikersnaam);
    print("! Instellingen, ");
    print(heeft_notitie ? "je notitie, " : "");
    print_number(aantal_taken);
    print(aantal_taken == 1 ? " taak, " : " taken, ");
    print_number(aantal_agenda);
    print(" afspraken, ");
    print_number(aantal_boodschappen);
    print(" boodschappen, ");
    print_number(aantal_mappen - 1);
    print(" mappen en ");
    print_number(bestanden_aantal);
    print(" bestanden");
    if (aantal_gewichten > 0) {
        print(", ");
        print_number(aantal_gewichten);
        print(aantal_gewichten == 1 ? " gewicht" : " gewichten");
    }
    if (aantal_calorieen > 0) {
        print(", ");
        print_number(aantal_calorieen);
        print(aantal_calorieen == 1 ? " calorie-notitie"
                                   : " calorie-notities");
    }
    if (aantal_waterdagen > 0) {
        print(", ");
        print_number(aantal_waterdagen);
        print(aantal_waterdagen == 1 ? " waterdag"
                                     : " waterdagen");
    }
    if (aantal_slaapdagen > 0) {
        print(", ");
        print_number(aantal_slaapdagen);
        print(aantal_slaapdagen == 1 ? " slaapdag"
                                     : " slaapdagen");
    }
    if (aantal_bloeddruk > 0) {
        print(", ");
        print_number(aantal_bloeddruk);
        print(aantal_bloeddruk == 1 ?
              " bloeddrukmeting" : " bloeddrukmetingen");
    }
    if (aantal_plantendagen > 0) {
        print(", ");
        print_number(aantal_plantendagen);
        print(aantal_plantendagen == 1 ? " plantendag"
                                       : " plantendagen");
    }
    if (aantal_sport > 0) {
        print(", ");
        print_number(aantal_sport);
        print(aantal_sport == 1 ? " sportkeer"
                                : " sportkeren");
    }
    if (aantal_aquarium > 0) {
        print(", ");
        print_number(aantal_aquarium);
        print(aantal_aquarium == 1 ? " aquariummeting"
                                   : " aquariummetingen");
    }
    if (aantal_herinneringen > 0) {
        print(", ");
        print_number(aantal_herinneringen);
        print(aantal_herinneringen == 1 ? " herinnering"
                                        : " herinneringen");
    }
    if (aantal_stappendagen > 0) {
        print(", ");
        print_number(aantal_stappendagen);
        print(aantal_stappendagen == 1 ? " stappendag"
                                       : " stappendagen");
    }
    if (aantal_snel > 0) {
        print(", ");
        print_number(aantal_snel);
        print(aantal_snel == 1 ? " snelcommando"
                               : " snelcommando's");
    }
    if (aantal_aandelen > 0) {
        print(", ");
        print_number(aantal_aandelen);
        print(aantal_aandelen == 1 ? " aandeel"
                                   : " aandelen");
    }
    if (aantal_kosten > 0) {
        print(", ");
        print_number(aantal_kosten);
        print(aantal_kosten == 1 ? " maandkost"
                                 : " maandkosten");
    }
    if (aantal_vast > 0) {
        print(", ");
        print_number(aantal_vast);
        print(aantal_vast == 1 ? " snelkoppeling"
                               : " snelkoppelingen");
    }
    if (routine_gedaan) {
        print(", je routine (");
        print_number(routine_klaar_aantal());
        print(" van ");
        print_number(ROUTINE_AANTAL);
        print(" klaar)");
    }
    if (aantal_icoon > 0) {
        print(", ");
        print_number(aantal_icoon);
        print(aantal_icoon == 1 ? " icoonkleur"
                                : " icoonkleuren");
    }
    if (opstart_naam[0]) {
        print(", opstartprogramma ");
        print(opstart_naam);
    }
    print(gfx_teken_heeft() ? " en je tekening" : "");
    print(".\n");
    print("Na herstart lees ik alles vanzelf terug.\n");
    print("Je slotcode bewaar ik bewust niet op schijf.\n");
}

static void voer_commando_uit(const char *cmd)
{
    /* Splits commando en argument (alles na de eerste spatie) */
    char woord[24];
    int i = 0;
    while (cmd[i] && cmd[i] != ' ' && i < 23) {
        woord[i] = cmd[i];
        i++;
    }
    woord[i] = '\0';
    const char *arg = cmd + i;
    while (*arg == ' ')
        arg++;

    if (woord[0] == '\0') {
        return;
    } else if (str_equal_ci(woord, "help")) {
        print("Commando's die ik ken:\n");
        print("  grafisch/muis - klik apps, GEERT=instellingen\n");
        print("  programma's - alle programma's, start reken\n");
        print("  missie - draaiende programma's, draait, stop reken\n");
        print("  spotlight - zoek programma, ZOEK in menubalk\n");
        print("  monitor - draaiende programma's beheren\n");
        print("  winkel - programma's installeren en draaien\n");
        print("  bibliotheek/mijnapps - je programma's als kaarten\n");
        print("  studio - programma regel voor regel, STUDIO-knop\n");
        print("  vast ochtend - snelkoppeling op bureaublad\n");
        print("  icoon ochtend rood - kleur van eigen icoon\n");
        print("  opstart ochtend - draait na opstarten\n");
        print("  meldingen - meldingencentrum, recent - laatst\n");
        print("  Launchpad: ALLES/MIJN/DRAAIT/RECENT/FAVORIET\n");
        print("  groot reken - programma groot starten\n");
        print("  centrum - Bedieningspaneel, of klik klok\n");
        print("  achtergrond regenboog - ook nacht erbij\n");
        print("  thema donker/metal, accent rood - uiterlijk\n");
        print("  widget taken - pil rechtsboven, klik=Werkplek\n");
        print("  werkplek - overzicht, programma's, logboek\n");
        print("  info ochtend, hernoem, kopieerprogramma\n");
        print("  backupprogramma, herstelprogramma, testprogramma\n");
        print("  favoriet ochtend, groep ochtend routine\n");
        print("  vindprogramma melk, programmastats - tellen\n");
        print("  snelstart 1 ochtend - toets 1 in grafisch\n");
        print("  later 10 ochtend - draait later in grafisch\n");
        print("  logboek - wat draaide, rechten ochtend\n");
        print("  maakcode tel, draaicode tel - bytecode\n");
        print("  exporteer ochtend, importeer ochtend - .txt\n");
        print("  hoeken scherp, schaduw sterk - vensters\n");
        print("  docklabels uit, dockstipjes uit - dock\n");
        print("  menubalk accent, begroeting Hoi - boven\n");
        print("  klokseconden aan, letterstijl vet\n");
        print("  cursor hand/kruis, vergroting uit - muis\n");
        print("  bytecode: laadc, bewaarreg, duw/pak\n");
        print("  roep/terug, vraaggetal, dobbel, wacht\n");
        print("  debugcode tel - stap voor stap kijken\n");
        print("  codeinfo/kopieercode/wiscode tel\n");
        print("  startvolgorde ochtend feest - na start\n");
        print("  vensterrand dik, titellocatie links\n");
        print("  stoplicht rechts, icoonvorm vierkant\n");
        print("  patroon stippen, begroetingkleur geel\n");
        print("  klokformaat 12, datumstijl lang\n");
        print("  dockgrootte groot, kaartenstijl glas\n");
        print("  meldingenstijl balk, widgetstijl kaart\n");
        print("  vastlabels uit, menulabels uit\n");
        print("  werkplekstart uiterlijk - eerste tab\n");
        print("  bytecode: verhoog, wissel, rest, macht\n");
        print("  kleinste, positief, toon, vraagtekst\n");
        print("  lengte, schrijf brief Hallo - bestand\n");
        print("  versieprogramma ochtend 2 - versie\n");
        print("  beschrijfprogramma ochtend Mijn routine\n");
        print("  vergelijkprogramma ochtend feest\n");
        print("  samenvoegprogramma ochtend feest samen\n");
        print("  willekeurigprogramma - Alissa kiest\n");
        print("  kaarttitel uit, titelbalkstijl accent\n");
        print("  stoplichtgrootte groot, dockrand accent\n");
        print("  dockglans uit, menulogo uit, klokpil uit\n");
        print("  begroetingschaduw uit, alissapil uit\n");
        print("  kaarttitelkleur accent, docklabelkleur wit\n");
        print("  snelkoppelinggrootte groot, prikkertje uit\n");
        print("  favorietster uit, meldingenkleur groen\n");
        print("  widgetkleur paars, patroonkleur geel\n");
        print("  patroongrootte groot, cursorgrootte groot\n");
        print("  dockhoverlabel uit - geen hover-naam\n");
        print("  bytecode: verdubbel, halveer, kwadraat\n");
        print("  wortel, gemiddelde, verschil, telb/minb\n");
        print("  naarb/vanb, alsnul, klokuur/klokminuut\n");
        print("  telprogramma ochtend - regels en tekens\n");
        print("  langsteprogramma, kortsteprogramma\n");
        print("  alfabetischprogramma - gesorteerde lijst\n");
        print("  vindcode verdubbel, telcode, langstecode\n");
        print("  draaialleprogrammas - draait ze allemaal\n");
        print("  wisalleprogrammas ja - wist ze allemaal\n");
        print("  programmarapport - alles in een overzicht\n");
        print("  groene knop in venster - groot of klein\n");
        print("  zet naam = Geert, zeg Hallo $naam, variabelen\n");
        print("  herhaal 3 zeg Hoera - 1 tot 10 keer herhalen\n");
        print("  als $1 = ja zeg Goed; anders zeg Jammer\n");
        print("  zet score = 5 + 3, als $score > 5 zeg Goed\n");
        print("  vraag naam Hoe heet je? - antwoord in $naam\n");
        print("  zolang $score < 3 zet score = $score + 1\n");
        print("  installeer ochtend, verwijder ochtend\n");
        print("  maak programma ochtend zeg Hallo; vandaag\n");
        print("  draai ochtend - eigen programma, eigenprogrammas\n");
        print("  draai groet Alissa - woord meegeven als $1\n");
        print("  in een programma: draai groet - elkaar draaien\n");
        print("  kalender in grafisch: < > maand, klik een dag\n");
        print("  teken - Teken-app in grafisch bureaublad\n");
        print("  alissa - chat met Alissa in grafisch\n");
        print("  gewicht 91,1 - noteer, gewichten - lijst+doel\n");
        print("  gewicht 94,3 03-09-2026 - oude meting erbij\n");
        print("  grafiek - Gewicht-app, calorie 350 ontbijt\n");
        print("  calorieen - totaal, drink/water - doel 8, slaap\n");
        print("  slaap 23u30 7u00, bloeddruk 131 79 76 - meten\n");
        print("  routine - checklist, routine klaar 1 - vink af\n");
        print("  plant water - planten gegeven, planten - lijst\n");
        print("  sport 20 roeien - noteer, sport - lijst+weekdoel\n");
        print("  aquarium 23,1 - noteer, aquarium - lijst\n");
        print("  herinnering morgen <tekst> - zet klaar\n");
        print("  herinneringen - lijst, herinnering klaar 1\n");
        print("  stappen 6500 - noteer, stappen - lijst+doel\n");
        print("  vind melk - zoek in alles wat je noteerde\n");
        print("  pijltje omhoog/omlaag - vorig commando\n");
        print("  Tab - commando aanvullen (ges + Tab)\n");
        print("  geschiedenis - lijst, opnieuw/!! - herhaal\n");
        print("  snel ochtend = vandaag - eigen commando\n");
        print("  aandeel proximus 5862 0,30 - dividend\n");
        print("  aandelen - lijst bruto/netto (30% belasting)\n");
        print("  kost internet 49,99 - maandkost, kost ... jaar\n");
        print("  kosten - totaal per maand en per jaar\n");
        print("  vandaag - dagoverzicht, week - laatste 7 dagen\n");
        print("  coldmania - Coldmania-app (voorbeeld), site - adres\n");
        print("  internet - netwerkkaart + DHCP, dns <naam> - IP\n");
        print("  browser <adres> - http, veilig <adres> - TLS+cert.\n");
        print("  versleutel, ontsleutel, hash, https, certificaat\n");
        print("  ecdsa, keten, toevalsgetal, sleutel, geheim, ongeheim\n");
        print("  bewaak, controleer, knoei, handshake, handtekening\n");
        print("  agenda <tekst>, koop <ding>, boodschappen, gekocht 1\n");
        print("  slot <code>, map <naam>, mappen, ga <map>, waar\n");
        print("  bestand <naam> <tekst>, bestanden, lees, wis bestand\n");
        print("  tijd, datum, klok, kalender, stopwatch, timer 10\n");
        print("  notitie <tekst>, taak <tekst>, taken, klaar 1\n");
        print("  reken 5+3, kleur groen, naam, weer, muziek\n");
        print("  spel, steen-papier-schaar, dobbelsteen, munt, grap\n");
        print("  tekening hart, compliment, hallo, over, kernel\n");
        print("  instellingen - setup opnieuw, over mij - jouw keuzes\n");
        print("  bewaar - alles op schijf, wis, herstart\n");
    } else if (str_equal_ci(woord, "instellingen")) {
        setup_assistent(0);
    } else if (str_equal_ci(woord, "over") && str_equal_ci(arg, "mij")) {
        over_mij();
    } else if (str_equal_ci(woord, "kernel") ||
               str_equal_ci(woord, "coldcore")) {
        print("Coldcore is de kernel van Geert: het hart van\n");
        print("het besturingssysteem. Coldcore praat met de\n");
        print("computer zelf: scherm, toetsenbord, klok,\n");
        print("netwerkkaart, muis, geheugen en schijf.\n");
        print("Het bureaublad en\n");
        print("ik, Alissa, draaien bovenop Coldcore.\n");
    } else if (str_equal_ci(woord, "over")) {
        print("Ik ben Alissa, de assistent van Geert,\n");
        print("Vanaf nul gebouwd:\n");
        print("bootloader, Coldcore-kernel in C en\n");
        print("AZERTY-toetsenbord. Het bureaublad lijkt op\n");
        print("een iMac; typ 'grafisch' voor echt grafisch.\n");
    } else if (str_equal_ci(woord, "tijd")) {
        print_time();
    } else if (str_equal_ci(woord, "datum")) {
        print_datum();
    } else if (str_equal_ci(woord, "reken")) {
        reken(arg);
    } else if (str_equal_ci(woord, "kleur")) {
        kleur(arg);
    } else if (str_equal_ci(woord, "naam")) {
        zet_naam(arg);
    } else if (str_equal_ci(woord, "spel")) {
        spel();
    } else if (str_equal_ci(woord, "notitie")) {
        notitie(arg);
    } else if (str_equal_ci(woord, "taak")) {
        taak(arg);
    } else if (str_equal_ci(woord, "taken")) {
        taken();
    } else if (str_equal_ci(woord, "klaar")) {
        klaar(arg);
    } else if (str_equal_ci(woord, "gewicht")) {
        gewicht(arg);
    } else if (str_equal_ci(woord, "gewichten")) {
        gewicht_lijst();
    } else if (str_equal_ci(woord, "calorie") ||
               str_equal_ci(woord, "kcal")) {
        calorie(arg);
    } else if (str_equal_ci(woord, "calorieen")) {
        calorie_lijst();
    } else if (str_equal_ci(woord, "water")) {
        water(arg);
    } else if (str_equal_ci(woord, "drink")) {
        water(*arg ? arg : "glas");
    } else if (str_equal_ci(woord, "slaap")) {
        slaap(arg);
    } else if (str_equal_ci(woord, "bloeddruk") ||
               str_equal_ci(woord, "druk")) {
        bloeddruk(arg);
    } else if (str_equal_ci(woord, "routine")) {
        routine(arg);
    } else if (str_equal_ci(woord, "plant") ||
               str_equal_ci(woord, "planten")) {
        planten(arg);
    } else if (str_equal_ci(woord, "sport")) {
        sport(arg);
    } else if (str_equal_ci(woord, "roei") ||
               str_equal_ci(woord, "roeien")) {
        /* 'roei 20' is sporten met soort roeien erbij */
        char samen[48];
        int n = 0;
        while (arg[n] && n < 30) {
            samen[n] = arg[n];
            n++;
        }
        const char *staart = " roeien";
        for (int j = 0; staart[j] && n < 47; j++)
            samen[n++] = staart[j];
        samen[n] = '\0';
        sport(*arg ? samen : arg);
    } else if (str_equal_ci(woord, "aquarium") ||
               str_equal_ci(woord, "aqua")) {
        aquarium(arg);
    } else if (str_equal_ci(woord, "herinnering") ||
               str_equal_ci(woord, "herinneringen")) {
        herinnering(arg);
    } else if (str_equal_ci(woord, "stappen") ||
               str_equal_ci(woord, "stap")) {
        stappen(arg);
    } else if (str_equal_ci(woord, "vind") ||
               str_equal_ci(woord, "zoeken")) {
        vind(arg);
    } else if (str_equal_ci(woord, "geschiedenis") ||
               str_equal_ci(woord, "historiek")) {
        geschiedenis_toon(arg);
    } else if (str_equal_ci(woord, "snel") ||
               str_equal_ci(woord, "alias")) {
        snel_commando(arg);
    } else if (str_equal_ci(woord, "aandeel") ||
               str_equal_ci(woord, "aandelen") ||
               str_equal_ci(woord, "dividend") ||
               str_equal_ci(woord, "dividenden")) {
        aandelen(arg);
    } else if (str_equal_ci(woord, "kost") ||
               str_equal_ci(woord, "kosten") ||
               str_equal_ci(woord, "abonnement") ||
               str_equal_ci(woord, "abonnementen")) {
        kosten(arg);
    } else if (str_equal_ci(woord, "vandaag") ||
               str_equal_ci(woord, "dagoverzicht")) {
        dagoverzicht();
    } else if (str_equal_ci(woord, "week") ||
               str_equal_ci(woord, "weekoverzicht")) {
        weekoverzicht();
    } else if (str_equal_ci(woord, "weer")) {
        weer();
    } else if (str_equal_ci(woord, "muziek")) {
        muziek();
    } else if (str_equal_ci(woord, "kalender")) {
        kalender();
    } else if (str_equal_ci(woord, "timer")) {
        timer(arg);
    } else if (str_equal_ci(woord, "tekening")) {
        tekening(arg);
    } else if (str_equal_ci(woord, "dobbelsteen")) {
        dobbelsteen();
    } else if (str_equal_ci(woord, "munt")) {
        munt();
    } else if (str_equal_ci(woord, "klok")) {
        klok();
    } else if (str_equal_ci(woord, "stopwatch")) {
        stopwatch();
    } else if (str_equal_ci(woord, "steen-papier-schaar") ||
               str_equal_ci(woord, "sps")) {
        steen_papier_schaar();
    } else if (str_equal_ci(woord, "compliment")) {
        compliment();
    } else if (str_equal_ci(woord, "bureaublad")) {
        bureaublad();
    } else if (str_equal_ci(woord, "alissa") ||
               str_equal_ci(woord, "chat")) {
        gfx_start_app = "ALISSA";
        grafisch();
        gfx_start_app = 0;
    } else if (str_equal_ci(woord, "teken")) {
        gfx_start_app = "TEKEN";
        grafisch();
        gfx_start_app = 0;
    } else if (str_equal_ci(woord, "grafiek")) {
        gfx_start_app = "GEWICHT";
        grafisch();
        gfx_start_app = 0;
    } else if (str_equal_ci(woord, "programma's") ||
               str_equal_ci(woord, "programmas") ||
               str_equal_ci(woord, "launchpad") ||
               str_equal_ci(woord, "apps")) {
        gfx_launchpad = 1;
        gfx_launchpad_zoek[0] = '\0';
        grafisch();
        gfx_launchpad = 0;
    } else if (str_equal_ci(woord, "programma") ||
               str_equal_ci(woord, "start")) {
        programma_start(arg);
    } else if (str_equal_ci(woord, "missie")) {
        gfx_missie = 1;
        grafisch();
        gfx_missie = 0;
    } else if (str_equal_ci(woord, "spotlight") ||
               str_equal_ci(woord, "zoekprogramma")) {
        kopieer_tekst(gfx_spotlight_zoek, arg,
                      sizeof(gfx_spotlight_zoek));
        gfx_spotlight_keuze = 0;
        gfx_spotlight = 1;
        grafisch();
        gfx_spotlight = 0;
    } else if (str_equal_ci(woord, "monitor") ||
               str_equal_ci(woord, "activiteit") ||
               str_equal_ci(woord, "taakbeheer")) {
        gfx_monitor = 1;
        grafisch();
        gfx_monitor = 0;
    } else if (str_equal_ci(woord, "studio")) {
        char tweede[24];
        eerste_woord(arg, tweede, sizeof(tweede));
        if (str_equal_ci(tweede, "voorbeeld")) {
            int uitkomst = gfx_studio_voorbeeld();
            print(uitkomst == 1
                      ? "Voorbeeld gemaakt: groet\n"
                  : uitkomst == 0
                      ? "groet staat er al, "
                      : "Voorbeeld lukte niet, ");
            if (uitkomst == 0) {
                print(gebruikersnaam);
                print(".\n");
            } else if (uitkomst < 0) {
                print(gebruikersnaam);
                print(" (bestanden vol).\n");
            }
            print("Regels: zet naam = Geert;\n");
            print("zeg Hallo $naam; herhaal 3 zeg Hoera\n");
            print("Draaien kan met: draai groet\n");
            print("'bewaar' zet het op schijf.\n");
        } else {
            if (*tweede) {
                for (int i = 0; i < gfx_eigen_aantal(); i++) {
                    char buf[24];
                    const char *vol = gfx_eigen_naam(i);
                    int lengte = str_len(vol);
                    if (lengte > 10)
                        lengte -= 10;
                    int j = 0;
                    while (j < lengte && j < 23) {
                        buf[j] = vol[j];
                        j++;
                    }
                    buf[j] = '\0';
                    if (str_equal_ci(tweede, buf))
                        gfx_studio_keuze = i;
                }
            }
            gfx_studio = 1;
            gfx_studio_melding[0] = '\0';
            grafisch();
            gfx_studio = 0;
        }
    } else if (str_equal_ci(woord, "vast") ||
               str_equal_ci(woord, "snelkoppeling")) {
        vast_commando(arg);
    } else if (str_equal_ci(woord, "icoon")) {
        icoon_commando(arg);
    } else if (str_equal_ci(woord, "opstart")) {
        opstart_commando(arg);
    } else if (str_equal_ci(woord, "meldingen") ||
               str_equal_ci(woord, "melding")) {
        meldingen_commando(arg);
    } else if (str_equal_ci(woord, "recent")) {
        recent_commando(arg);
    } else if (str_equal_ci(woord, "thema")) {
        thema_commando(arg);
    } else if (str_equal_ci(woord, "accent")) {
        accent_commando(arg);
    } else if (str_equal_ci(woord, "widget")) {
        widget_commando(arg);
    } else if (str_equal_ci(woord, "werkplek")) {
        gfx_werkplek_tab = uiterlijk[24];
        gfx_werkplek = 1;
        gfx_werkplek_melding[0] = '\0';
        grafisch();
        gfx_werkplek = 0;
    } else if (str_equal_ci(woord, "info")) {
        info_commando(arg);
    } else if (str_equal_ci(woord, "hernoem")) {
        hernoem_commando(arg);
    } else if (str_equal_ci(woord, "kopieerprogramma")) {
        kopieer_commando(arg);
    } else if (str_equal_ci(woord, "backupprogramma")) {
        backup_commando(arg);
    } else if (str_equal_ci(woord, "herstelprogramma")) {
        herstel_commando(arg);
    } else if (str_equal_ci(woord, "testprogramma")) {
        test_commando(arg);
    } else if (str_equal_ci(woord, "favoriet")) {
        favoriet_commando(arg);
    } else if (str_equal_ci(woord, "favorieten")) {
        favorieten_lijst();
    } else if (str_equal_ci(woord, "groep") ||
               str_equal_ci(woord, "groepen")) {
        groep_commando(arg);
    } else if (str_equal_ci(woord, "vindprogramma")) {
        vindprogramma_commando(arg);
    } else if (str_equal_ci(woord, "programmastats") ||
               str_equal_ci(woord, "statistieken")) {
        programmastats_commando();
    } else if (str_equal_ci(woord, "snelstart")) {
        snelstart_commando(arg);
    } else if (str_equal_ci(woord, "later")) {
        later_commando(arg);
    } else if (str_equal_ci(woord, "logboek")) {
        logboek_commando(arg);
    } else if (str_equal_ci(woord, "rechten")) {
        rechten_commando(arg);
    } else if (str_equal_ci(woord, "maakcode")) {
        maakcode_commando(arg);
    } else if (str_equal_ci(woord, "draaicode")) {
        draaicode_commando(arg);
    } else if (str_equal_ci(woord, "code")) {
        code_lijst();
    } else if (str_equal_ci(woord, "exporteer")) {
        exporteer_commando(arg);
    } else if (str_equal_ci(woord, "importeer")) {
        importeer_commando(arg);
    } else if (str_equal_ci(woord, "debugcode")) {
        draaicode_met(arg, 1);
    } else if (str_equal_ci(woord, "codeinfo")) {
        codebeheer_commando(arg, 0);
    } else if (str_equal_ci(woord, "kopieercode")) {
        codebeheer_commando(arg, 1);
    } else if (str_equal_ci(woord, "wiscode")) {
        codebeheer_commando(arg, 2);
    } else if (str_equal_ci(woord, "startvolgorde")) {
        startvolgorde_commando(arg);
    } else if (str_equal_ci(woord, "versieprogramma")) {
        versieprogramma_commando(arg);
    } else if (str_equal_ci(woord, "beschrijfprogramma")) {
        beschrijfprogramma_commando(arg);
    } else if (str_equal_ci(woord, "vergelijkprogramma")) {
        vergelijkprogramma_commando(arg);
    } else if (str_equal_ci(woord, "samenvoegprogramma")) {
        samenvoegprogramma_commando(arg);
    } else if (str_equal_ci(woord, "willekeurigprogramma")) {
        willekeurigprogramma_commando();
    } else if (str_equal_ci(woord, "telprogramma")) {
        telprogramma_commando(arg);
    } else if (str_equal_ci(woord, "langsteprogramma")) {
        uitersteprogramma_commando(1);
    } else if (str_equal_ci(woord, "kortsteprogramma")) {
        uitersteprogramma_commando(0);
    } else if (str_equal_ci(woord,
                             "alfabetischprogramma")) {
        alfabetischprogramma_commando();
    } else if (str_equal_ci(woord, "vindcode")) {
        vindcode_commando(arg);
    } else if (str_equal_ci(woord, "telcode")) {
        telcode_commando();
    } else if (str_equal_ci(woord, "langstecode")) {
        langstecode_commando();
    } else if (str_equal_ci(woord,
                             "draaialleprogrammas")) {
        draaialleprogrammas_commando();
    } else if (str_equal_ci(woord, "wisalleprogrammas")) {
        wisalleprogrammas_commando(arg);
    } else if (str_equal_ci(woord, "programmarapport")) {
        programmarapport_commando();
    } else if (str_equal_ci(woord, "hoeken") ||
               str_equal_ci(woord, "schaduw") ||
               str_equal_ci(woord, "docklabels") ||
               str_equal_ci(woord, "dockstipjes") ||
               str_equal_ci(woord, "menubalk") ||
               str_equal_ci(woord, "begroeting") ||
               str_equal_ci(woord, "klokseconden") ||
               str_equal_ci(woord, "letterstijl") ||
               str_equal_ci(woord, "cursor") ||
               str_equal_ci(woord, "vergroting") ||
               str_equal_ci(woord, "vensterrand") ||
               str_equal_ci(woord, "titellocatie") ||
               str_equal_ci(woord, "stoplicht") ||
               str_equal_ci(woord, "icoonvorm") ||
               str_equal_ci(woord, "patroon") ||
               str_equal_ci(woord, "begroetingkleur") ||
               str_equal_ci(woord, "klokformaat") ||
               str_equal_ci(woord, "datumstijl") ||
               str_equal_ci(woord, "dockgrootte") ||
               str_equal_ci(woord, "kaartenstijl") ||
               str_equal_ci(woord, "meldingenstijl") ||
               str_equal_ci(woord, "widgetstijl") ||
               str_equal_ci(woord, "vastlabels") ||
               str_equal_ci(woord, "menulabels") ||
               str_equal_ci(woord, "werkplekstart") ||
               str_equal_ci(woord, "kaarttitel") ||
               str_equal_ci(woord, "titelbalkstijl") ||
               str_equal_ci(woord, "stoplichtgrootte") ||
               str_equal_ci(woord, "dockrand") ||
               str_equal_ci(woord, "dockglans") ||
               str_equal_ci(woord, "menulogo") ||
               str_equal_ci(woord, "klokpil") ||
               str_equal_ci(woord, "begroetingschaduw") ||
               str_equal_ci(woord, "alissapil") ||
               str_equal_ci(woord, "kaarttitelkleur") ||
               str_equal_ci(woord, "docklabelkleur") ||
               str_equal_ci(woord, "snelkoppelinggrootte") ||
               str_equal_ci(woord, "prikkertje") ||
               str_equal_ci(woord, "favorietster") ||
               str_equal_ci(woord, "meldingenkleur") ||
               str_equal_ci(woord, "widgetkleur") ||
               str_equal_ci(woord, "patroonkleur") ||
               str_equal_ci(woord, "patroongrootte") ||
               str_equal_ci(woord, "cursorgrootte") ||
               str_equal_ci(woord, "dockhoverlabel")) {
        for (int i = 0; i < UITERLIJK_AANTAL; i++)
            if (str_equal_ci(woord, uiterlijk_namen[i]))
                uiterlijk_commando(i, arg);
    } else if (str_equal_ci(woord, "zet")) {
        zet_commando(arg);
    } else if (str_equal_ci(woord, "variabelen")) {
        variabelen_lijst();
    } else if (str_equal_ci(woord, "herhaal")) {
        herhaal_commando(arg);
    } else if (str_equal_ci(woord, "als")) {
        als_commando(arg);
    } else if (str_equal_ci(woord, "anders")) {
        anders_commando(arg);
    } else if (str_equal_ci(woord, "vraag")) {
        vraag_commando(arg);
    } else if (str_equal_ci(woord, "zolang")) {
        zolang_commando(arg);
    } else if (str_equal_ci(woord, "groot") ||
               str_equal_ci(woord, "venster")) {
        const char *app = *arg ? gfx_programma_zoek(arg) : 0;
        if (!app) {
            print("Zo start je een programma groot:\n");
            print("  groot reken\n");
            print("Of klik in een programma-venster op de\n");
            print("groene knop links boven: groot, en nog\n");
            print("eens klikken maakt het weer klein.\n");
            if (*arg) {
                print("Programma '");
                print(arg);
                print("' ken ik nog niet, ");
                print(gebruikersnaam);
                print(".\n");
            }
        } else {
            print("Alissa start ");
            print(app);
            print(" groot voor je, ");
            print(gebruikersnaam);
            print(". Groene knop maakt het weer klein.\n");
            venster_zet_groot(1);
            gfx_start_app = app;
            grafisch();
            gfx_start_app = 0;
            venster_zet_groot(0);
        }
    } else if (str_equal_ci(woord, "centrum") ||
               str_equal_ci(woord, "bedieningspaneel")) {
        char tweede[24];
        eerste_woord(arg, tweede, sizeof(tweede));
        if (str_equal_ci(tweede, "lijst")) {
            print("Bedieningspaneel van Alissa:\n");
            print("  kleur: ");
            print(kleur_naam);
            print("\n  muziek: ");
            print(wil_muziek ? "aan" : "uit");
            print("\n  grapjes: ");
            print(wil_grapjes ? "aan" : "uit");
            print("\n  stem: ");
            print(vrouwenstem ? "vrouw" : "man");
            print("\n  achtergrond: ");
            print(achtergrond_namen[achtergrond_thema]);
            print("\n  thema: ");
            print(thema_namen[thema_mode]);
            print("\n  accentkleur: ");
            print(accent_namen[accent_idx]);
            print("\n  widget: ");
            print(widget_namen[widget_mode]);
            print("\nKlik op de datum/klok rechts boven\n");
            print("in het grafische bureaublad, of typ\n");
            print("'centrum' voor het paneel zelf.\n");
            print("'bewaar' zet je keuzes op schijf.\n");
        } else {
            gfx_centrum = 1;
            gfx_centrum_melding[0] = '\0';
            grafisch();
            gfx_centrum = 0;
        }
    } else if (str_equal_ci(woord, "achtergrond")) {
        char tweede[24];
        eerste_woord(arg, tweede, sizeof(tweede));
        int thema = achtergrond_zoek(tweede);
        if (str_equal_ci(tweede, "volgende"))
            thema = (achtergrond_thema + 1) %
                    AANTAL_ACHTERGRONDEN;
        if (!*tweede || str_equal_ci(tweede, "lijst")) {
            print("Achtergrond van je bureaublad: ");
            print(achtergrond_namen[achtergrond_thema]);
            print("\nKiezen kan uit: oceaan, zonsondergang,\n");
            print("bos, metal, regenboog en nacht.\n");
            print("Bijvoorbeeld:\n");
            print("  achtergrond zonsondergang\n");
            print("Of klik ACHTERGROND in het\n");
            print("Bedieningspaneel (klik de klok rechts\n");
            print("boven in grafisch). 'bewaar' zet je\n");
            print("keuze op schijf.\n");
        } else if (thema < 0) {
            print("Die achtergrond ken ik niet, ");
            print(gebruikersnaam);
            print(".\nKies uit: oceaan, zonsondergang, bos,\n");
            print("metal, regenboog, nacht.\n");
            print("Of typ: achtergrond volgende\n");
        } else {
            achtergrond_thema = thema;
            print("Achtergrond is nu ");
            print(achtergrond_namen[achtergrond_thema]);
            print(", ");
            print(gebruikersnaam);
            print(".\nTyp 'grafisch' om hem te zien.\n");
            print("'bewaar' zet je keuze op schijf.\n");
        }
    } else if (str_equal_ci(woord, "bibliotheek") ||
               str_equal_ci(woord, "mijnapps")) {
        char tweede[24];
        eerste_woord(arg, tweede, sizeof(tweede));
        if (str_equal_ci(tweede, "lijst")) {
            eigen_programma_lijst();
        } else {
            gfx_bibliotheek = 1;
            gfx_bibliotheek_melding[0] = '\0';
            grafisch();
            gfx_bibliotheek = 0;
        }
    } else if (str_equal_ci(woord, "winkel") ||
               str_equal_ci(woord, "appstore") ||
               str_equal_ci(woord, "programmawinkel")) {
        char tweede[24];
        const char *rest = eerste_woord(arg, tweede,
                                        sizeof(tweede));
        if (str_equal_ci(tweede, "lijst")) {
            winkel_lijst();
        } else if (str_equal_ci(tweede, "installeer")) {
            winkel_installeer(rest);
        } else if (str_equal_ci(tweede, "verwijder")) {
            winkel_verwijder(rest);
        } else {
            gfx_winkel = 1;
            gfx_winkel_melding[0] = '\0';
            grafisch();
            gfx_winkel = 0;
        }
    } else if (str_equal_ci(woord, "installeer")) {
        winkel_installeer(arg);
    } else if (str_equal_ci(woord, "verwijder") ||
               str_equal_ci(woord, "verwijderprogramma")) {
        winkel_verwijder(arg);
    } else if (str_equal_ci(woord, "draait")) {
        programma_draait();
    } else if (str_equal_ci(woord, "stop")) {
        programma_stop(arg);
    } else if (str_equal_ci(woord, "grafisch") ||
               str_equal_ci(woord, "muis")) {
        grafisch();
    } else if (str_equal_ci(woord, "logo")) {
        logo();
    } else if (str_equal_ci(woord, "coldmania")) {
        coldmania_app();
    } else if (str_equal_ci(woord, "site")) {
        site_info();
    } else if (str_equal_ci(woord, "internet") ||
               str_equal_ci(woord, "netwerk")) {
        internet();
    } else if (str_equal_ci(woord, "dns") ||
               str_equal_ci(woord, "zoek")) {
        dns_zoek(arg);
    } else if (str_equal_ci(woord, "browser") ||
               str_equal_ci(woord, "open")) {
        browser(arg);
    } else if (str_equal_ci(woord, "versleutel")) {
        versleutel(arg);
    } else if (str_equal_ci(woord, "ontsleutel")) {
        ontsleutel(arg);
    } else if (str_equal_ci(woord, "hash")) {
        hash(arg);
    } else if (str_equal_ci(woord, "https") ||
               str_equal_ci(woord, "tls") ||
               str_equal_ci(woord, "versleuteling")) {
        https_uitleg();
    } else if (str_equal_ci(woord, "toevalsgetal") ||
               str_equal_ci(woord, "willekeurig") ||
               str_equal_ci(woord, "toeval")) {
        toevalsgetal();
    } else if (str_equal_ci(woord, "sleutel")) {
        sleutel();
    } else if (str_equal_ci(woord, "geheim")) {
        geheim(arg);
    } else if (str_equal_ci(woord, "ongeheim")) {
        ongeheim(arg);
    } else if (str_equal_ci(woord, "bewaak")) {
        bewaak(arg);
    } else if (str_equal_ci(woord, "controleer")) {
        controleer();
    } else if (str_equal_ci(woord, "knoei")) {
        knoei();
    } else if (str_equal_ci(woord, "certificaat") ||
               str_equal_ci(woord, "certificaten")) {
        if (str_equal_ci(arg, "lees") || str_equal_ci(arg, "x509"))
            certificaat_lees();
        else if (str_equal_ci(arg, "ecdsa") ||
                 str_equal_ci(arg, "controleer"))
            ecdsa();
        else if (str_equal_ci(arg, "keten"))
            keten();
        else
            certificaat_uitleg();
    } else if (str_equal_ci(woord, "handshake") ||
               str_equal_ci(woord, "x25519")) {
        handshake();
    } else if (str_equal_ci(woord, "handtekening") ||
               str_equal_ci(woord, "ed25519")) {
        handtekening(arg);
    } else if (str_equal_ci(woord, "ecdsa") ||
               str_equal_ci(woord, "p256")) {
        ecdsa();
    } else if (str_equal_ci(woord, "keten") ||
               str_equal_ci(woord, "vertrouwensketen")) {
        keten();
    } else if (str_equal_ci(woord, "veilig")) {
        veilig(arg);
    } else if (str_equal_ci(woord, "agenda")) {
        agenda(arg);
    } else if (str_equal_ci(woord, "koop")) {
        koop(arg);
    } else if (str_equal_ci(woord, "boodschappen")) {
        boodschappen();
    } else if (str_equal_ci(woord, "gekocht")) {
        gekocht(arg);
    } else if (str_equal_ci(woord, "slot") ||
               str_equal_ci(woord, "wachtwoord")) {
        slot(arg);
    } else if (str_equal_ci(woord, "map")) {
        map_maken(arg);
    } else if (str_equal_ci(woord, "mappen")) {
        mappen();
    } else if (str_equal_ci(woord, "ga")) {
        ga(arg);
    } else if (str_equal_ci(woord, "waar")) {
        waar();
    } else if (str_equal_ci(woord, "maak") ||
               str_equal_ci(woord, "maakprogramma")) {
        if (str_equal_ci(woord, "maakprogramma")) {
            eigen_programma_maak(arg);
        } else {
            char tweede[24];
            const char *rest = eerste_woord(arg, tweede,
                                            sizeof(tweede));
            if (str_equal_ci(tweede, "programma"))
                eigen_programma_maak(rest);
            else {
                print("Bedoel je een eigen programma, ");
                print(gebruikersnaam);
                print("?\nTyp: maak programma ochtend ");
                print("zeg Hallo; vandaag\n");
            }
        }
    } else if (str_equal_ci(woord, "draai")) {
        eigen_programma_draai(arg);
    } else if (str_equal_ci(woord, "eigenprogrammas") ||
               str_equal_ci(woord, "mijnprogrammas")) {
        eigen_programma_lijst();
    } else if (str_equal_ci(woord, "zeg")) {
        if (*arg) {
            char uitgebreid[96];
            variabele_uitbreiden(arg, uitgebreid,
                                 sizeof(uitgebreid));
            print(uitgebreid);
            print("\n");
        } else {
            print("Wat moet ik zeggen, ");
            print(gebruikersnaam);
            print("? Bijvoorbeeld: zeg Hallo!\n");
        }
    } else if (str_equal_ci(woord, "bestand")) {
        bestand(arg);
    } else if (str_equal_ci(woord, "bestanden")) {
        bestanden();
    } else if (str_equal_ci(woord, "lees")) {
        lees(arg);
    } else if (str_equal_ci(woord, "bewaar") ||
               str_equal_ci(woord, "opslag") ||
               str_equal_ci(woord, "schijf")) {
        bewaar();
    } else if (str_equal_ci(woord, "herstart")) {
        herstart();
    } else if (str_equal_ci(woord, "wis")) {
        /* 'wis bestand <naam>' wist een bestand, 'wis' alleen
         * maakt het scherm leeg */
        char tweede[24];
        const char *rest = eerste_woord(arg, tweede, sizeof(tweede));
        if (str_equal_ci(tweede, "bestand"))
            wis_bestand(rest);
        else
            clear_screen();
    } else if (str_equal_ci(woord, "hallo")) {
        print("Dag ");
        print(gebruikersnaam);
        print("! Plezant dat ge er zijt.\n");
    } else if (str_equal_ci(woord, "grap")) {
        print(grappen[grap_index]);
        grap_index = (grap_index + 1) % 4;
    } else {
        char uitgebreid[96];
        if (snel_uitbreiding(woord, arg, uitgebreid,
                             sizeof(uitgebreid))) {
            print("Snelcommando '");
            print(woord);
            print("' = ");
            print(uitgebreid);
            print("\n");
            voer_commando_uit(uitgebreid);
        } else {
            print("Sorry ");
            print(gebruikersnaam);
            print(", '");
            print(cmd);
            print("' ken ik nog niet.\n");
            print("Typ 'help' om te zien wat ik wel kan.\n");
        }
    }
}

void kernel_main(void)
{
    /* Hardware-cursor verbergen (anders knippert er een streepje) */
    outb(0x3d4, 0x0a);
    outb(0x3d5, 0x20);
    clear_screen();

    /* Opstartscherm zoals een iMac: menubalk, groot Hallo,
     * daaronder Geert, en het dock onderaan */
    teken_menubalk();
    teken_logo_tekst(0, 5, attr_text);
    teken_logo_tekst(69, 5, attr_text);
    draw_hallo();
    print_centered(17, "Geert", attr_text);
    print_centered(19, "Welkom bij je eigen besturingssysteem", attr_soft);
    print_centered(20, "met Coldcore als hart", attr_soft);
    teken_dock();
    print_centered(24, "Druk op Enter om met Alissa te praten", attr_soft);

    while (keyboard_read() != '\n') { }

    /* Bewaarde gegevens teruglezen van schijf (les 10).
     * Lukt dat, dan slaan we de setup over: Alissa kent je al.
     * Anders is dit de eerste opstart en vraagt de
     * setup-assistent naam en instellingen. */
    if (opslag_laden()) {
        clear_screen();
        teken_menubalk();
        cursor_x = 0;
        cursor_y = 2;
        print("\x0e Alissa: Dag ");
        print(gebruikersnaam);
        print(", plezant dat ge er weer zijt!\n");
        print("\x0e Alissa: Ik heb je instellingen, notitie,\n");
        print("             taken en bestanden van schijf\n");
        print("             teruggelezen. Alles staat er nog.\n\n");
        if (heeft_notitie) {
            print("Je notitie: ");
            print(notitie_tekst);
            put_char('\n');
        }
        print("Taken: ");
        print_number(aantal_taken);
        print(", afspraken: ");
        print_number(aantal_agenda);
        print(", boodschappen: ");
        print_number(aantal_boodschappen);
        print("\n\nWaarmee kan ik helpen?\n");
        print("Typ 'help' voor de commando's of 'bewaar'\n");
        print("om alles opnieuw op schijf te zetten.\n\n");
    } else {
        setup_assistent(1);
        opslag_bewaar();   /* instellingen meteen bewaren */
    }

    if (opstart_naam[0] &&
        vast_eigen_bestaat(opstart_naam)) {
        print("Opstartprogramma '");
        print(opstart_naam);
        print("' draait nu:\n");
        eigen_programma_draai(opstart_naam);
        print("\n");
    }
    for (int i = 0; i < aantal_startvolgorde; i++) {
        if (!vast_eigen_bestaat(startvolgorde[i]))
            continue;
        print("Startvolgorde ");
        print_number(i + 1);
        print(": '");
        print(startvolgorde[i]);
        print("' draait nu:\n");
        eigen_programma_draai(startvolgorde[i]);
        print("\n");
    }

    char regel[96];
    for (;;) {
        print("> ");
        lees_regel_met_geschiedenis(regel, sizeof(regel));
        char herhaald[GESCHIEDENIS_LENGTE];
        int herhaling = geschiedenis_herhaling(
            regel, herhaald, sizeof(herhaald));
        if (herhaling > 0) {
            print("Ik doe opnieuw: ");
            print(herhaald);
            print("\n");
            voer_commando_uit(herhaald);
        } else if (herhaling < 0) {
            print("Dat commando vind ik niet in je ");
            print("geschiedenis, ");
            print(gebruikersnaam);
            print(". Typ 'geschiedenis' voor de lijst.\n");
        } else {
            geschiedenis_voeg_toe(regel);
            voer_commando_uit(regel);
        }
    }
}
