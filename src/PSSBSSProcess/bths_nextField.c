/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include <string.h>

extern const char bths_fieldSep[] __asm__("s_082efe14");

char *bths_nextField(char *s) __asm__("FUN_08101880");
char *bths_nextField(char *s)
{
    int found = 0;

    while (*s) {
        if (strncmp(s, bths_fieldSep, 3) == 0) {
            found = 1;
            break;
        }
        s++;
    }
    if (!found)
        return 0;
    s += 3;
    if (*s)
        return s;
    return 0;
}
