/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int ExportConfig_GetString(void *mgr, const char *section, const char *key, char **out)
{
    int ret = 0;
    const char *value = 0;
    unsigned int size = 0;

    if (mgr == 0) {
        ret = 1;
    } else if (section == 0 || key == 0) {
        ret = 2;
    } else if (out == 0 || *out != 0) {
        ret = 2;
    } else if (ConfigMgr_GetValueString(mgr, section, key, &value, &size) != 0) {
        ret = 5;
    } else {
        *out = internStarRec_PAL_calloc(size + 1, 1);
        if (*out == 0)
            ret = 3;
        else
            StarRec_PAL_strncpy(*out, value, size);
    }
    return ret;
}

