/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

extern char s_08156a68[], s_08156a70[];

int SaopConfig_Create(struct SaopConfig **out, void *mgr, int instId)
{
    int ret = 0;
    struct SaopConfig *config = 0;

    if (out == 0 || *out != 0 || mgr == 0 || instId < 0)
        ret = 1;
    else {
        config = internStarRec_PAL_calloc(1, sizeof(*config));
        if (config == 0 || (config->data = internStarRec_PAL_calloc(1,
                                                                    sizeof(*config->data))) == 0 || (config->next = internStarRec_PAL_calloc(1, sizeof(*config->next))) == 0)
            ret = 2;
        else if (dynstring_init(&config->section) != 0 || dynstring_append(config->section, s_08156a68, s_08156a70,
                                                                           instId) != 0)
            ret = 7;
        else {
            config->instId = instId;
            config->mgr = mgr;
            config->next->valueCnt = 0;
            *out = config;
            config = 0;
        }
        if (config != 0)
            SaopConfig_Destroy(&config);
    }
    return ret;
}
