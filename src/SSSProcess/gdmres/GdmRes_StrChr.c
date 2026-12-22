/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

unichar GdmRes_StrChr(unichar c, const unichar *s)
{
    if (s == 0)
        return 0;
    while (*s != 0 && *s != c)
        s++;
    return *s;
}
