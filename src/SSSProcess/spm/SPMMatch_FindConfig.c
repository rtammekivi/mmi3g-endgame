/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"

int SPMMatch_FindConfig(struct SPMMatcher *matcher, const char *name,
                        struct SPMMultiListConfig ***config) __asm__("FUN_080792e0");

int SPMMatch_FindConfig(struct SPMMatcher *matcher, const char *name, struct SPMMultiListConfig ***config)
{
    struct SPMMultiListConfig **p;
    int found = 0;

    if (matcher == 0) {
        found = 0;
    } else if (name != 0) {
        for (p = &matcher->config; *p != 0; p = &(*p)->next) {
            if ((*p)->name != 0 && StarRec_PAL_strcmp((*p)->name, name) == 0) {
                *config = p;
                found = 1;
            }
        }
    }
    return found;
}
