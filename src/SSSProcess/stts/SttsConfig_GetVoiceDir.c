/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08165118[];

int SttsConfig_GetVoiceDir(struct SttsConfig *config, struct DynString *dir)
{
    int ret = 0;
    int err;
    const char *value = 0;
    unsigned int size = 0;

    if (config == 0 || dir == 0 || dynstring_reset(dir) != 0) {
        ret = 1;
    } else {
        err = ConfigMgr_GetValueString(config->mgr, config->voice->name, s_08165118, &value, &size);
        if (err != 0) {
            if (err != 9)
                ret = 1;
        } else {
            ret = 1;
            if (dynstring_nappend(dir, value, size) == 0)
                ret = STTS_AppendSlash(dir);
        }
    }
    return ret;
}

