/*
 * The keyboard layout structures that win32k reads (see kbd.h in the WDK).
 *
 * Three variants are built from the same source:
 *   amd64  - 64-bit Windows, native
 *   wow64  - 32-bit programs on 64-bit Windows: 32-bit code, 64-bit pointers
 *   i386   - 32-bit Windows
 */
#include <windows.h>
#include <stdint.h>

#ifdef BUILD_WOW6432
/* A pointer that occupies 8 bytes in a 32-bit image. */
#define KPTR(type) union { type p; uint64_t pad; }
#else
#define KPTR(type) struct { type p; }
#endif
#define PTR(x)   { (void *)(x) }
#define PTR_NULL { 0 }

typedef struct { BYTE Vk; BYTE ModBits; } VK_TO_BIT;
typedef struct { KPTR(VK_TO_BIT *) pVkToBit; WORD wMaxModBits; BYTE ModNumber[8]; } MODIFIERS;
typedef struct { KPTR(void *) pVkToWchars; BYTE nModifications; BYTE cbSize; } VK_TO_WCHAR_TABLE;
typedef struct { DWORD dwBoth; WCHAR wchComposed; USHORT uFlags; } DEADKEY;
typedef struct { BYTE vsc; KPTR(WCHAR *) pwsz; } VSC_LPWSTR;
typedef struct { BYTE Vsc; USHORT Vk; } VSC_VK;
typedef KPTR(WCHAR *) DEADKEY_NAME;

typedef struct {
    KPTR(MODIFIERS *)         pCharModifiers;
    KPTR(VK_TO_WCHAR_TABLE *) pVkToWcharTable;
    KPTR(DEADKEY *)           pDeadKey;
    KPTR(VSC_LPWSTR *)        pKeyNames;
    KPTR(VSC_LPWSTR *)        pKeyNamesExt;
    KPTR(DEADKEY_NAME *)      pKeyNamesDead;
    KPTR(USHORT *)            pusVSCtoVK;
    BYTE                      bMaxVSCtoVK;
    KPTR(VSC_VK *)            pVSCtoVK_E0;
    KPTR(VSC_VK *)            pVSCtoVK_E1;
    DWORD                     fLocaleFlags;
    BYTE                      nLgMax;
    BYTE                      cbLgEntry;
    KPTR(void *)              pLigature;
    DWORD                     dwType;
    DWORD                     dwSubType;
} KBDTABLES;

#define WCH_NONE     0xF000
#define WCH_DEAD     0xF001
#define SHFT_INVALID 0x0F

#define CAPLOK       0x01  /* Caps Lock acts as Shift */
#define CAPLOKALTGR  0x04  /* ... also together with AltGr */

#define KLLF_ALTGR   0x0001
#define KBD_VERSION  1
