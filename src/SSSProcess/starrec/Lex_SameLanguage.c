/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

int Lex_SameLanguage(const unsigned char *a, const unsigned char *b)
{
    int same;

    if (a[0] == '*' && a[1] == 0)
        return 1;
    if (b[0] == '*' && b[1] == 0)
        return 1;
    while (*a != 0 || *b != 0) {
        if (*a != *b) {
            same = 0;
            if ((*a == '_' && *b == 0) || (*b == '_' && *a == 0))
                same = 1;
            return same;
        }
        a++;
        b++;
    }
    return 1;
}
