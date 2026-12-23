/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strcmp=0x0804bcd4 */
#include "mmiMostLanguage.h"

extern "C" int strcmp(const char *first, const char *second);

extern const char s_file[] __asm__("s_0991aeb8");
extern const SMostLanguage languages[16] __asm__("s_0991af30");
extern const short *lowerCase __asm__("d_09a610ec");

int mostFindLanguage(int high, int low, int country)
{
    unsigned char first = lowerCase[high];
    unsigned char second = lowerCase[low];
    for (unsigned i = 0; i < 16; i++) {
        if ((unsigned char)languages[i].m_country[0] == first && (unsigned char)languages[i].m_country[1] == second) {
            if (!languages[i].m_countryCode)
                return i;
            if (!country)
                return i;
            if (languages[i].m_countryCode == country)
                return i;
        }
    }
    return -1;
}

int mostFindLanguageCode(const char *code)
{
    int i;
    if (!code) {
        navTrace(&mostError, s_file, 135, -2);
        return -2;
    }
    int amount = 16;
    for (i = 0; i < amount; i++) {
        if (!strcmp(code, languages[i].m_code))
            break;
    }
    return i == 16 ? -1 : i;
}
