/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int ExportConfig_Free(struct Chan *chan, struct ConfigSet *config)
{
    int ret = 0;

    if (chan == 0) {
        ret = 1;
    } else if (config == 0) {
        ret = 2;
    } else {
        if (config->name != 0) {
            internStarRec_PAL_free(config->name);
            config->name = 0;
        }
        if (config->section != 0) {
            internStarRec_PAL_free(config->section);
            config->section = 0;
        }
        if (config->key != 0) {
            internStarRec_PAL_free(config->key);
            config->key = 0;
        }
        if (config->value != 0) {
            internStarRec_PAL_free(config->value);
            config->value = 0;
        }
    }
    return ret;
}

