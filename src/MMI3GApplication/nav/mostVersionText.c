/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strlen=0x0804cc08 strnicmp=0x0804c2bc memset=0x0804b7cc .rodata=0x09a21318 */
#include "mmiMostOrder.h"

enum { VERSION_MAP = 1, VERSION_NAVIGATION, SPACE_FLAGS = 324 };

extern const short *characterTypes __asm__("d_09a610f0");
extern const char s_line[] __asm__("s_09a211c8");
extern const char s_description[] __asm__("s_09a2134c");
extern const char s_navigation[] __asm__("s_09a21354");
extern const char s_map[] __asm__("s_09a2135c");
extern const char s_unknownKind[] __asm__("s_09a21364");
extern const char s_basket[] __asm__("s_09a21380");
extern const char s_major[] __asm__("s_09a21388");
extern const char s_full[] __asm__("s_09a21390");
extern const char s_mapList[] __asm__("s_09a21398");
extern const char s_navigationList[] __asm__("s_09a213a0");
extern const char s_unitList[] __asm__("s_09a213a8");
extern const char s_modemList[] __asm__("s_09a213b0");
extern const char s_basketText[] __asm__("s_09a213b8");
extern const char s_unknownType[] __asm__("s_09a213c0");

int strncasecmp(const char *first, const char *second, unsigned size) __asm__("FUN_0804c2bc");
unsigned strlen(const char *text);
void *memset(void *target, int value, unsigned size);
int formatText(char *buffer, unsigned size, const char *format, ...) __asm__("FUN_08e85840");
int copyWord(char *target, int size, const char *source) __asm__("FUN_093989f4");
int findWord(const char *list, const char *word, int value) __asm__("FUN_09398a88");
const char *readVersion(const char *text, const char *map, const char *navigation, const char *unit, const char *modem,
    SMostVersion *version) __asm__("FUN_09398b3c");

const char *readVersion(const char *text, const char *map, const char *navigation, const char *unit, const char *modem,
    SMostVersion *version)
{
    const char *basket = 0;
    const char *major = 0;
    const char *full = 0;
    const char *mapList = 0;
    const char *navigationList = 0;
    const char *unitList = 0;
    const char *modemList = 0;
    char basketText[50] = "";
    memset(version, 0, sizeof(SMostVersion));
    if (!strncasecmp(text, s_description, 7)) {
        text += 7;
    } else {
        navTrace(&mostWarning, s_line, 354, 0);
        return 0;
    }
    if (!strncasecmp(text, s_navigation, 5)) {
        text += 5;
        version->m_type = VERSION_NAVIGATION;
    } else if (!strncasecmp(text, s_map, 5)) {
        text += 5;
        version->m_type = VERSION_MAP;
    } else {
        navTrace(&mostWarning, s_unknownKind, text);
        version->m_type = 0;
    }
    while (*text) {
        while (*text && (characterTypes[*text] & SPACE_FLAGS))
            text++;
        if (!strncasecmp(text, s_basket, 4)) {
            text += 4;
            if (basket) {
                navTrace(&mostNotice, s_line, 384, 1);
                continue;
            }
            basket = text;
            copyWord(basketText, sizeof(basketText), text);
        } else if (!strncasecmp(text, s_major, 4)) {
            text += 4;
            if (major) {
                navTrace(&mostNotice, s_line, 392, 2);
                continue;
            }
            major = text;
            copyWord(version->m_major, sizeof(version->m_major), text);
        } else if (!strncasecmp(text, s_full, 5)) {
            text += 5;
            if (full) {
                navTrace(&mostNotice, s_line, 400, 3);
                continue;
            }
            full = text;
            copyWord(version->m_full, sizeof(version->m_full), text);
        } else if (!strncasecmp(text, s_mapList, 4)) {
            text += 4;
            if (mapList) {
                navTrace(&mostNotice, s_line, 408, 4);
                continue;
            }
            mapList = text;
        } else if (!strncasecmp(text, s_navigationList, 4)) {
            text += 4;
            if (navigationList) {
                navTrace(&mostNotice, s_line, 414, 5);
                continue;
            }
            navigationList = text;
        } else if (!strncasecmp(text, s_unitList, 4)) {
            text += 4;
            if (unitList) {
                navTrace(&mostNotice, s_line, 420, 6);
                continue;
            }
            unitList = text;
        } else if (!strncasecmp(text, s_modemList, 4)) {
            text += 4;
            if (modemList) {
                navTrace(&mostNotice, s_line, 426, 7);
                continue;
            }
            modemList = text;
        }
        while (*text && !(characterTypes[*text] & SPACE_FLAGS))
            text++;
    }
    if (map && navigation && unit && modem)
        version->m_flags |= 1;
    if (basket && basketText[0]) {
        int length = strlen(version->m_full);
        formatText(version->m_full + length, sizeof(version->m_full) - length, s_basketText, '[', basketText, ']');
    }
    switch (version->m_type) {
    case VERSION_MAP:
    case VERSION_NAVIGATION:
        version->m_flags |= findWord(mapList, map, 2);
        version->m_flags |= findWord(navigationList, navigation, 4);
        version->m_flags |= findWord(unitList, unit, 8);
        version->m_flags |= findWord(modemList, modem, 16);
        break;
    default:
        navTrace(&mostWarning, s_unknownType, version->m_type);
    }
    return text;
}
