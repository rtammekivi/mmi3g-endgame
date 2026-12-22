/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08165234[], s_08165238[];

int Tag_ReadAttribute(const char *name, char *value, const char **pos)
{
    int ret = 0;
    const char *p = *pos;

    *value = 0;
    if (Tag_Match(name, &p) != 0) {
        ret = 1;
    } else if (Tag_SkipSpace(&p) != 0) {
        ret = 1;
    } else if (Tag_Match(s_08165234, &p) != 0) {
        ret = 1;
    } else if (Tag_SkipSpace(&p) != 0) {
        ret = 1;
    } else if (Tag_Match(s_08165238, &p) != 0) {
        ret = 1;
    } else if (Tag_CopyUntil(s_08165238, value, &p) != 0) {
        ret = 1;
    } else {
        *pos = p;
    }
    return ret;
}

