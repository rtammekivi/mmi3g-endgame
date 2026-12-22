/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08165108[], s_0816510c[];

int SttsConfig_GetDll(struct SttsConfig *config, struct DynString *name)
{
    int ret = 0;
    const char *value = 0;
    unsigned int size = 0;

    if (config == 0 || name == 0) {
        ret = 1;
    } else if (dynstring_reset(name) != 0) {
        ret = 1;
    } else if (ConfigMgr_GetValueStringDef(config->mgr, config->stts->name, s_08165108, s_0816510c, &value,
                                           &size) != 0) {
        ret = 1;
    } else if (dynstring_nappend(name, value, size) != 0) {
        ret = 1;
        dynstring_reset(name);
    }
    return ret;
}

