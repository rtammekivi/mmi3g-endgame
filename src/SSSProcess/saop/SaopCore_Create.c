/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopCore_Create(struct SaopCore **out, void *configMgr, void *cdispatcher, void *dbg, void *matrix, int instId)
{
    int ret = 0;
    struct SaopCore *core = 0;

    if (out == 0 || *out != 0 || cdispatcher == 0 || configMgr == 0 || matrix == 0 || instId < 0)
        ret = 1;
    else {
        core = internStarRec_PAL_calloc(1, sizeof(*core));
        if (core == 0)
            ret = 2;
        else if (StarRec_PAL_MutexInit(&core->mutex) != 0 || SaopConfig_Create(&core->config, configMgr,
                                                                               instId) != 0 || SaopCore_GetIdleName(configMgr, &core->idleName) != 0)
            ret = 7;
        else {
            core->cdispatcher = cdispatcher;
            core->dbg = dbg;
            core->instId = instId;
            core->configMgr = configMgr;
            core->matrix = matrix;
            core->prepared = 0;
            core->current = 0;
            core->next = 0;
            *out = core;
            core = 0;
        }
        if (core != 0)
            SaopCore_Destroy(&core);
    }
    return ret;
}
