/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_081651ac[];

int SttsConfig_GetLang(struct SttsConfig *config, char *lang)
{
    int ret = 0;
    int err;
    const char *value = 0;
    unsigned int size = 0;

    if (config == 0 || lang == 0) {
        ret = 1;
    } else {
        err = ConfigMgr_GetValueString(config->mgr, config->voice->name, s_081651ac, &value, &size);
        if (err != 0) {
            if (err == 9)
                StarRec_PAL_memset(lang, 0, 7);
            else
                ret = 1;
        } else if (size <= 6) {
            StarRec_PAL_memset(lang, 0, 7);
            StarRec_PAL_memcpy(lang, value, size);
        } else {
            ret = 1;
        }
    }
    return ret;
}

