/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop -fno-builtin */
/* asmtree-syms: strcmp=0x0804bcd4 */
#include "mmiLibrary.h"

enum { MAX_TEXT = 224, LEVEL_CITY = 8, ANY_LANGUAGE = -1 };

extern "C" int strcmp(const char *first, const char *second);
int readFullName(unsigned name, char *text) __asm__("FUN_08279de8");
unsigned parentName(unsigned name, int level, int language, int flags) __asm__("FUN_08eda128");
int keepNamesOfCity(unsigned name, unsigned *names, int count) __asm__("FUN_08eda600");
int keepNamesOfCity(unsigned name, unsigned *names, int count)
{
    char cityText[MAX_TEXT];
    char text[MAX_TEXT];
    unsigned city = parentName(name, LEVEL_CITY, ANY_LANGUAGE, 0);
    if (!isNameId(city))
        return count;
    if (readFullName(city, cityText))
        return count;
    int i = 0;
    int kept = 0;
    for (; i < count; i++) {
        unsigned other = parentName(names[i], LEVEL_CITY, ANY_LANGUAGE, 0);
        if (!isNameId(other) || readFullName(other, text) || !strcmp(cityText, text))
            names[kept++] = names[i];
    }
    return (short)kept;
}
