/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int SttsOption_GetValue(const char *name, char *value, const char **pos) __asm__("FUN_080dda18");

int SttsOption_GetValue(const char *name, char *value, const char **pos)
{
    const char *p;

    *value = 0;
    p = *pos;
    while (*name == *p) {
        name++;
        p++;
    }
    if (*name == 0 && *p++ == '=') {
        while (*p != 0 && *p != ',' && *p != ' ')
            *value++ = *p++;
        *value = 0;
        while (*p == ' ')
            p++;
        if (*p == ',')
            p++;
        while (*p == ' ')
            p++;
        *pos = p;
        return 1;
    }
    return 0;
}
