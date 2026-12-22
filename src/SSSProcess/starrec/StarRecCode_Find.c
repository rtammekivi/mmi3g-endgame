/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

extern char s_08179ef4[];

int StarRecCode_Find(const char *names, const char *name)
{
    int i;
    int found = -1;
    const char *item;

    for (i = 0;; i++) {
        item = StarRecCode_GetName(names, i);
        if (StarRec_PAL_strcmp(name, item) == 0) {
            found = i;
            break;
        }
        if (StarRec_PAL_strcmp(s_08179ef4, item) == 0)
            break;
    }
    return found;
}
