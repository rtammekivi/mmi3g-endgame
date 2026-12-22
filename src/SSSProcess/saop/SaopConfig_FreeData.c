/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopConfig_FreeData(struct SaopConfig *config)
{
    int ret = 0;
    unsigned int i;

    if (config == 0)
        ret = 3;
    else if (config->data == 0)
        ret = 7;
    else {
        if (config->data->f8 != 0) {
            internStarRec_PAL_free(config->data->f8);
            config->data->f8 = 0;
        }
        if (config->data->f20 != 0) {
            internStarRec_PAL_free(config->data->f20);
            config->data->f20 = 0;
        }
        if (config->data->f28 != 0) {
            internStarRec_PAL_free(config->data->f28);
            config->data->f28 = 0;
        }
        if (config->data->names != 0) {
            for (i = 0; i < config->data->nameCnt; i++) {
                if (config->data->names[i] != 0) {
                    internStarRec_PAL_free(config->data->names[i]);
                    config->data->names[i] = 0;
                }
            }
            internStarRec_PAL_free(config->data->names);
            config->data->names = 0;
        }
        if (config->data->values != 0) {
            for (i = 0; i < config->data->valueCnt; i++) {
                if (config->data->values[i] != 0) {
                    internStarRec_PAL_free(config->data->values[i]);
                    config->data->values[i] = 0;
                }
            }
            internStarRec_PAL_free(config->data->values);
            config->data->values = 0;
        }
        config->data->f0 = 0;
        config->data->nameCnt = 0;
        config->data->valueCnt = 0;
    }
    return ret;
}
