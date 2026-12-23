/*
 * Apswa - Abkhaz keyboard layout for Windows.
 *
 * Letter positions are those of "Apswa 02" (2010). New in this version:
 * the letters that needed a dead key can also be typed with AltGr, and AltGr
 * gives the Russian letters and the backslash that the layout had no key for.
 */
#include "kbdtypes.h"
#include "keys.h"

/* Columns of every table: plain, Shift, Ctrl, AltGr, Shift+AltGr. */
#define COLS 5

typedef struct { BYTE vk; BYTE attr; WCHAR ch[COLS]; } KEY;
typedef struct { BYTE vk; BYTE attr; WCHAR ch[2]; }    KEY2;
typedef struct { BYTE vk; BYTE attr; WCHAR ch[1]; }    KEY1;

#define __   WCH_NONE
#define DK   WCH_DEAD

/* Cyrillic letter. */
#define L(vk, lo, up)          { vk, CAPLOK, { lo, up, __, __, __ } }
/* Cyrillic letter with a second letter on AltGr. */
#define LA(vk, lo, up, l2, u2) { vk, CAPLOK | CAPLOKALTGR, { lo, up, __, l2, u2 } }
/* Digit or punctuation key. */
#define P(vk, a, b)            { vk, 0, { a, b, __, __, __ } }

static KEY main_keys[] = {
    P('1', '1', '!'),    P('2', '2', '"'),    P('3', '3', 0x2116), P('4', '4', ';'),
    P('5', '5', '%'),    P('6', '6', ':'),    P('7', '7', '?'),    P('8', '8', '*'),
    P('9', '9', '('),    P('0', '0', ')'),    P(0xBD, '-', '_'),   P(0xBB, '=', '+'),

    /* Q row */
    LA('Q', 0x049F, 0x049E, 0x0439, 0x0419),  /* ҟ, AltGr й */
    LA('W', 0x0446, 0x0426, 0x04B5, 0x04B4),  /* ц, AltGr ҵ */
    L ('E', 0x0443, 0x0423),                  /* у */
    LA('R', 0x043A, 0x041A, 0x049B, 0x049A),  /* к, AltGr қ */
    L ('T', 0x0435, 0x0415),                  /* е */
    L ('Y', 0x043D, 0x041D),                  /* н */
    LA('U', 0x0433, 0x0413, 0x04F7, 0x04F6),  /* г, AltGr ӷ */
    L ('I', 0x0448, 0x0428),                  /* ш */
    LA('O', 0x04D9, 0x04D8, 0x0449, 0x0429),  /* ә, AltGr щ */
    LA('P', 0x0437, 0x0417, 0x04E1, 0x04E0),  /* з, AltGr ӡ */
    LA(0xDB, 0x0445, 0x0425, 0x04B3, 0x04B2), /* х, AltGr ҳ */
    LA(0xDD, 0x04BF, 0x04BE, 0x044A, 0x042A), /* ҿ, AltGr ъ */

    /* A row */
    L('A', 0x0444, 0x0424), L('S', 0x044B, 0x042B), L('D', 0x0432, 0x0412),
    L('F', 0x0430, 0x0410),
    LA('G', 0x043F, 0x041F, 0x0525, 0x0524),  /* п, AltGr ԥ */
    L('H', 0x0440, 0x0420), L('J', 0x043E, 0x041E), L('K', 0x043B, 0x041B),
    L('L', 0x0434, 0x0414), L(0xBA, 0x0436, 0x0416), LA(0xDE, 0x04BD, 0x04BC, 0x044D, 0x042D), /* ҽ, AltGr э */

    /* Z row */
    LA('Z', 0x045F, 0x040F, 0x044F, 0x042F),  /* џ, AltGr я */
    LA('X', 0x0447, 0x0427, 0x04B7, 0x04B6),  /* ч, AltGr ҷ */
    L ('C', 0x0441, 0x0421), L('V', 0x043C, 0x041C), L('B', 0x0438, 0x0418),
    LA('N', 0x0442, 0x0422, 0x04AD, 0x04AC),  /* т, AltGr ҭ */
    L ('M', 0x044C, 0x042C), L(0xBC, 0x0431, 0x0411), LA(0xBE, 0x04A9, 0x04A8, 0x044E, 0x042E), /* ҩ, AltGr ю */
    P (0xBF, '.', ','),

    /* Dead keys. The row after each one names its dead character. */
    { 0xC0, CAPLOKALTGR, { DK, 0x2014, __, 0x0451, 0x0401 } },  /* AltGr ё */
    { 0xFF, 0, { 0xA0, __,     __,   __, __ } },
    { 0xDC, 0, { DK,   '/',    0x1C, '\\', '|' } },
    { 0xFF, 0, { 0x0301, __,   __,   __, __ } },

    { VK_SPACE,   0, { ' ',  ' ',  ' ',  __, __ } },
    { VK_OEM_102, 0, { '\\', '/',  0x1C, __, __ } },
    { VK_DECIMAL, 0, { ',',  ',',  __,   __, __ } },
    { VK_BACK,    0, { '\b', '\b', 0x7F, __, __ } },
    { VK_ESCAPE,  0, { 0x1B, 0x1B, 0x1B, __, __ } },
    { VK_RETURN,  0, { '\r', '\r', '\n', __, __ } },
    { VK_CANCEL,  0, { 0x03, 0x03, 0x03, __, __ } },
    { 0, 0, { 0 } }
};

static KEY2 keypad_ops[] = {
    { VK_TAB, 0, { '\t', '\t' } },
    { VK_ADD, 0, { '+', '+' } },      { VK_DIVIDE, 0, { '/', '/' } },
    { VK_MULTIPLY, 0, { '*', '*' } }, { VK_SUBTRACT, 0, { '-', '-' } },
    { 0, 0, { 0 } }
};

static KEY1 keypad_digits[] = {
    { VK_NUMPAD0, 0, { '0' } }, { VK_NUMPAD1, 0, { '1' } }, { VK_NUMPAD2, 0, { '2' } },
    { VK_NUMPAD3, 0, { '3' } }, { VK_NUMPAD4, 0, { '4' } }, { VK_NUMPAD5, 0, { '5' } },
    { VK_NUMPAD6, 0, { '6' } }, { VK_NUMPAD7, 0, { '7' } }, { VK_NUMPAD8, 0, { '8' } },
    { VK_NUMPAD9, 0, { '9' } }, { 0, 0, { 0 } }
};

/* The keypad digits must stay last. */
static VK_TO_WCHAR_TABLE char_tables[] = {
    { PTR(main_keys),     COLS, sizeof(KEY)  },
    { PTR(keypad_ops),    2,    sizeof(KEY2) },
    { PTR(keypad_digits), 1,    sizeof(KEY1) },
    { PTR_NULL, 0, 0 }
};

static VK_TO_BIT vk_to_bit[] = {
    { VK_SHIFT, 1 }, { VK_CONTROL, 2 }, { VK_MENU, 4 }, { 0, 0 }
};

static MODIFIERS modifiers = {
    PTR(vk_to_bit), 7,
    /* none, Shift, Ctrl, S+C, Alt, S+Alt, AltGr (C+Alt), S+AltGr */
    { 0, 1, 2, SHFT_INVALID, SHFT_INVALID, SHFT_INVALID, 3, 4 }
};

/* Dead key followed by `ch` gives `out`. Both dead keys give the same letters. */
#define D(ch, out) { MAKELONG(ch, 0x00A0), out, 0 }, { MAKELONG(ch, 0x0301), out, 0 }

/*
 * A character with no pair comes out alone. Without an entry Windows would type
 * the dead character first, and the one on ` looks like a stray space.
 */
#define A(ch) D(ch, ch)

static DEADKEY dead_keys[] = {
    D(0x0442, 0x04AD), D(0x0422, 0x04AC),  /* т ҭ */
    D(0x0447, 0x04B7), D(0x0427, 0x04B6),  /* ч ҷ */
    D(0x043F, 0x0525), D(0x041F, 0x0524),  /* п ԥ */
    D(0x0446, 0x04B5), D(0x0426, 0x04B4),  /* ц ҵ */
    D(0x043A, 0x049B), D(0x041A, 0x049A),  /* к қ */
    D(0x0445, 0x04B3), D(0x0425, 0x04B2),  /* х ҳ */
    D(0x0437, 0x04E1), D(0x0417, 0x04E0),  /* з ӡ */
    D(0x0433, 0x04F7), D(0x0413, 0x04F6),  /* г ӷ */
    /* а в д е ж и л м н о р с у ф ш ы ь б */
    A(0x0430), A(0x0432), A(0x0434), A(0x0435), A(0x0436), A(0x0438),
    A(0x043B), A(0x043C), A(0x043D), A(0x043E), A(0x0440), A(0x0441),
    A(0x0443), A(0x0444), A(0x0448), A(0x044B), A(0x044C), A(0x0431),
    /* А В Д Е Ж И Л М Н О Р С У Ф Ш Ы Ь Б */
    A(0x0410), A(0x0412), A(0x0414), A(0x0415), A(0x0416), A(0x0418),
    A(0x041B), A(0x041C), A(0x041D), A(0x041E), A(0x0420), A(0x0421),
    A(0x0423), A(0x0424), A(0x0428), A(0x042B), A(0x042C), A(0x0411),
    /* ҟ ә ҿ ҽ џ ҩ Ҟ Ә Ҿ Ҽ Џ Ҩ */
    A(0x049F), A(0x04D9), A(0x04BF), A(0x04BD), A(0x045F), A(0x04A9),
    A(0x049E), A(0x04D8), A(0x04BE), A(0x04BC), A(0x040F), A(0x04A8),
    /* й щ ъ э я ю ё Й Щ Ъ Э Я Ю Ё */
    A(0x0439), A(0x0449), A(0x044A), A(0x044D), A(0x044F), A(0x044E),
    A(0x0451), A(0x0419), A(0x0429), A(0x042A), A(0x042D), A(0x042F),
    A(0x042E), A(0x0401),
    /* letters typed with AltGr */
    A(0x04B5), A(0x049B), A(0x04F7), A(0x04E1), A(0x04B3), A(0x0525),
    A(0x04B7), A(0x04AD), A(0x04B4), A(0x049A), A(0x04F6), A(0x04E0),
    A(0x04B2), A(0x0524), A(0x04B6), A(0x04AC),
    /* digits and punctuation */
    A(0x0031), A(0x0032), A(0x0033), A(0x0034), A(0x0035), A(0x0036),
    A(0x0037), A(0x0038), A(0x0039), A(0x0030), A(0x0021), A(0x0022),
    A(0x2116), A(0x003B), A(0x0025), A(0x003A), A(0x003F), A(0x002A),
    A(0x0028), A(0x0029), A(0x002D), A(0x005F), A(0x003D), A(0x002B),
    A(0x002E), A(0x002C), A(0x002F), A(0x005C), A(0x007C), A(0x2014),
    /* Two dead keys in a row give the second key's own character: ` ` is ё, \ \ is \. */
    { MAKELONG(0x00A0, 0x00A0), 0x0451, 0 }, { MAKELONG(0x00A0, 0x0301), 0x0451, 0 },
    { MAKELONG(0x0301, 0x00A0), '\\', 0 },   { MAKELONG(0x0301, 0x0301), '\\', 0 },
    { MAKELONG(' ', 0x00A0), ' ', 0 },
    { MAKELONG(' ', 0x0301), 0x0301, 0 },
    { 0, 0, 0 }
};

static WCHAR dead_nbsp[]  = L"\x00a0" L"NO-BREAK SPACE";
static WCHAR dead_acute[] = L"\x0301" L"COMBINING ACUTE ACCENT";
static DEADKEY_NAME dead_key_names[] = { PTR(dead_nbsp), PTR(dead_acute), PTR_NULL };

static KBDTABLES tables = {
    PTR(&modifiers),
    PTR(char_tables),
    PTR(dead_keys),
    PTR(key_names),
    PTR(key_names_ext),
    PTR(dead_key_names),
    PTR(vsc_to_vk),
    sizeof(vsc_to_vk) / sizeof(vsc_to_vk[0]),
    PTR(vsc_to_vk_e0),
    PTR(vsc_to_vk_e1),
    MAKELONG(KLLF_ALTGR, KBD_VERSION),
    0, 0, PTR_NULL,
    0, 0
};

#ifdef BUILD_WOW6432
unsigned long long KbdLayerDescriptor(void) { return (uintptr_t)&tables; }
#else
KBDTABLES *KbdLayerDescriptor(void) { return &tables; }
#endif
