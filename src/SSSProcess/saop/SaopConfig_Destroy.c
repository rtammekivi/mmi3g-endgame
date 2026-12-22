/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopConfig_Destroy(struct SaopConfig **config)
{
    int ret = 0;

    if (config == 0 || *config == 0)
        ret = 3;
    else {
        if (dynstring_deInit(&(*config)->section) != 0)
            ret = 7;
        if ((*config)->next != 0) {
            internStarRec_PAL_free((*config)->next);
            (*config)->next = 0;
        }
        if ((*config)->data != 0) {
            if (SaopConfig_FreeData(*config) != 0)
                ret = 7;
            internStarRec_PAL_free((*config)->data);
            (*config)->data = 0;
        }
        internStarRec_PAL_free(*config);
        *config = 0;
    }
    return ret;
}
