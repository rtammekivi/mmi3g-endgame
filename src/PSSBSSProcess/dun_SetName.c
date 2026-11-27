/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-reorder-blocks -fno-strict-aliasing -fno-gcse */
#include "dun.h"

int dun_SetName(struct dun *self, const char *name)
{
    int ret = -1;
    int len;
    char *p;

    len = StarRec_PAL_strlen(name);
    if ((p = internStarRec_PAL_calloc(len + 1, 1)) != 0) {
        self->name = StarRec_PAL_strncpy(p, name, len);
        ret = 0;
    }
    return ret;
}
