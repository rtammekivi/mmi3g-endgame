/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

extern char s_08156a64[];

int SaopConfig_GetString(struct SaopConfig *config, const char *section, const char *key, char **value)
{
    int ret = 0;
    const char *str = 0;
    unsigned int len = 0;

    if (config == 0)
        ret = 3;
    else if (section == 0 || key == 0 || value == 0 || *value != 0)
        ret = 1;
    else if (config->mgr == 0)
        ret = 7;
    else {
        if (ConfigMgr_GetValueStringDef(config->mgr, section, key, s_08156a64, &str, &len) != 0)
            ret = 7;
        if (len == 0)
            ret = 5;
        else {
            *value = internStarRec_PAL_calloc(len + 1, 1);
            if (*value == 0)
                ret = 2;
            else
                StarRec_PAL_strncpy(*value, str, len);
        }
    }
    return ret;
}
