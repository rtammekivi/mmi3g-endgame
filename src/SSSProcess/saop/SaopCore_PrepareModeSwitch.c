/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

extern char s_08156a44[], s_08156a58[];

int SaopCore_PrepareModeSwitch(struct SaopCore *core, const char *mode, struct SaopAmxChannel *channel)
{
    int ret = 0;
    const char *name = 0;
    dynstring_t *section = 0;
    struct SaopConfigData *data = 0;

    if (core == 0)
        ret = 3;
    else if (mode == 0 || channel == 0)
        ret = 1;
    else if (core->next != 0)
        ret = 7;
    else if (core->mutex == 0)
        ret = 7;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        if (dynstring_init(&section) != 0)
            ret = 7;
        else {
            if (dynstring_append(section, s_08156a58, s_08156a44, core->instId, mode) != 0)
                ret = 7;
            else {
                if (core->current == 0)
                    core->prepared = 0;
                else if (SaopChain_GetName(core->current, &name) != 0)
                    core->prepared = 0;
                else if (StarRec_PAL_strcmp(section->str, name) != 0)
                    core->prepared = 0;
                else
                    core->prepared = 1;
                if (core->prepared == 0) {
                    ret = SaopConfig_Load(core->config, mode, section->str, &data);
                    if (ret != 0) {
                        if (ret == 5) {
                            core->prepared = 0;
                            if (StarRec_PAL_strcmp(core->idleName, mode) == 0)
                                ret = 6;
                        } else {
                            core->prepared = 1;
                            ret = 7;
                        }
                    }
                    if (core->prepared == 0) {
                        if (SaopChain_Create(&core->next, core->cdispatcher, core->dbg, core->matrix, channel,
                                             section->str, data) != 0) {
                            core->prepared = 1;
                            ret = 7;
                        }
                    }
                }
            }
            if (dynstring_deInit(&section) != 0)
                ret = 7;
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
