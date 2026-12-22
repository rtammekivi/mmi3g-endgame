/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_081650ec[];

int SttsConfig_GetBinFile(struct SttsConfig *config, struct DynString *name, int elem)
{
    int ret = 0;
    const char *value = 0;
    unsigned int size = 0;

    if (config == 0 || name == 0) {
        ret = 1;
    } else if (dynstring_reset(name) != 0) {
        ret = 1;
    } else if (ConfigMgr_GetValueStringElem(config->mgr, config->voice->name, s_081650ec, elem, &value, &size) != 0) {
        ret = 1;
    } else if (dynstring_nappend(name, value, size) != 0) {
        ret = 1;
    }
    return ret;
}

