/* Geert - kernel
 *
 * Opstartscherm zoals een iMac: groot "Hallo" in het midden,
 * daaronder "Geert". Daarna kan je typen (AZERTY België).
 */

typedef unsigned char  u8;
typedef unsigned short u16;

#define VGA_WIDTH  80
#define VGA_HEIGHT 25
static volatile u16 *const vga = (volatile u16 *)0xb8000;

/* Rustig donkerblauw scherm, witte tekst */
#define ATTR_BG    0x10  /* blauwe achtergrond */
#define ATTR_TEXT  0x1f  /* wit op blauw */
#define ATTR_SOFT  0x17  /* lichtgrijs op blauw */

static int cursor_x, cursor_y;

static inline u8 inb(u16 port)
{
    u8 value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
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
        vga[i] = (u16)((ATTR_BG << 8) | ' ');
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
            put_at(cursor_x, cursor_y, ' ', ATTR_TEXT);
        }
    } else {
        put_at(cursor_x, cursor_y, c, ATTR_TEXT);
        cursor_x++;
        if (cursor_x >= VGA_WIDTH) {
            cursor_x = 0;
            cursor_y++;
        }
    }
    if (cursor_y >= VGA_HEIGHT)
        cursor_y = VGA_HEIGHT - 1;
}

static void print(const char *s)
{
    while (*s)
        put_char(*s++);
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
                                   0xdb, ATTR_TEXT); /* vol blokje */
                }
            }
        }
    }
}

/* AZERTY (België) toetsenbord, scancode set 1, zonder shift.
 * 0 = geen teken. */
static const char azerty_be[128] = {
    0,  27, '&','e','"','\'','(','-','e','_','c','a',')','=', '\b','\t',
    'a','z','e','r','t','y','u','i','o','p','^','$','\n', 0,  'q','s',
    'd','f','g','h','j','k','l','m','u','`', 0,  '*','w','x','c','v',
    'b','n',',',';',':','=','!', 0,  '*', 0,  ' ',
};

static char keyboard_read(void)
{
    for (;;) {
        if (inb(0x64) & 1) {
            u8 scancode = inb(0x60);
            if (scancode & 0x80)
                continue;               /* toets losgelaten */
            if (scancode < 58 && azerty_be[scancode])
                return azerty_be[scancode];
        }
    }
}

void kernel_main(void)
{
    clear_screen();

    /* Opstartscherm: groot Hallo, daaronder Geert */
    draw_hallo();
    print_centered(18, "Geert", ATTR_TEXT);
    print_centered(20, "Welkom bij je eigen besturingssysteem", ATTR_SOFT);

    cursor_x = 2;
    cursor_y = 22;
    print("> ");

    for (;;) {
        char c = keyboard_read();
        if (c == '\n') {
            print("\n> ");
        } else {
            put_char(c);
        }
    }
}
