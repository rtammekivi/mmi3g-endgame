/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

extern char s_081558cc[], s_081558f8[], s_08155930[], s_08155960[], s_08155990[], s_08155998[], s_081559a0[],
    s_081559ac[], s_081559b8[], s_081559e8[], s_08155a1c[], s_08155a4c[], s_08155a80[], s_08155a94[], s_08155afc[],
    s_08155b34[], s_08155b44[], s_08155b8c[], s_08155bc8[], s_08155c1c[], s_08155c50[], s_08155c88[], s_08155cb8[],
    s_08155cc4[], s_08155d74[], s_08155dc0[], s_08155e3c[], s_08155e4c[], s_08155e50[], s_08155e9c[];

static inline int SaopSvcComp_CheckDefValues(struct SaopSvcComp *comp, void *configMgr)
{
    int ret = 0;

    if (comp == 0)
        ret = 1;
    else if (configMgr == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08155a4c);
        ret = 1;
    } else if (ConfigMgr_GetValueIntegerElemDef(configMgr, comp->name->str, s_08155a80, 0, 10, 256, 100,
                                                &comp->queueLength) != 0)
        CDispatcher_SendError2Router(comp->cdispatcher, s_08155a94);
    return ret;
}

static inline int SaopSvcComp_RegisterCallbacks(struct SaopSvcComp *comp)
{
    int ret = 0;

    if (comp != 0) {
        if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->module->name, s_08155cb8, s_08155cc4, s_08155c88,
                                           Saop_DbgInf_Handler, comp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08155d74);
            ret = 1;
        }
        if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->module->name, s_08155e3c, s_08155e4c, s_08155dc0,
                                           Saop_GetVersion_Handler, comp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08155d74);
            ret = 1;
        }
        if (CDispatcher_AddCtrlMsgListener(comp->cdispatcher, comp->module->name, 12, Saop_Reset_Handler, comp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08155e50);
            ret = 1;
        }
    } else
        ret = 1;
    return ret;
}

int Saop_SvcComp_Init(struct SaopSvcComp **out, void *cdispatcher, void *configMgr, struct SaopModule *module)
{
    int ret = 0;
    struct SaopSvcComp *comp = 0;

    if (out == 0 || cdispatcher == 0 || configMgr == 0 || module == 0)
        ret = 1;
    else if ((comp = internStarRec_PAL_calloc(1, sizeof(*comp))) == 0) {
            CDispatcher_SendError2Router(cdispatcher, s_081558cc);
            ret = 1;
    } else {
        {
            comp->cdispatcher = cdispatcher;
            comp->module = module;
            if (CDispatcher_GetInstId(cdispatcher, &comp->instId) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_081558f8);
                ret = 1;
            } else if (comp->module->trace != 0) {
                if (SaopDbgInfo_Create(&comp->dbg, comp->module->trace, comp->instId) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08155930);
                    ret = 1;
                }
            }
            if (ret == 0) {
                if (dynstring_init(&comp->name) != 0 || dynstring_init(&comp->id) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08155960);
                    ret = 1;
                } else if (dynstring_append(comp->name, s_08155998, s_08155990,
                                            comp->instId) != 0 || dynstring_append(comp->id, s_081559a0, s_08155990,
                                                                                   comp->instId, s_081559ac) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_081559b8);
                    ret = 1;
                } else if (StarRec_PAL_SemaInit(&comp->resetSema, 0) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_081559e8);
                    ret = 1;
                } else if (CDispatcher_GetSvcCompHandle(comp->cdispatcher, comp->module->amxName, &comp->matrix) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08155a1c);
                    ret = 1;
                } else if (SaopSvcComp_CheckDefValues(comp, configMgr) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08155afc);
                    ret = 1;
                } else if (StarRec_PAL_ThreadInit(&comp->thread, s_08155b34, 3) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08155b44);
                    ret = 1;
                } else if (AmxSvcComp_AddOutputChannel(comp->matrix, comp->id->str, comp->queueLength,
                                                       &comp->channel) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08155b8c);
                    ret = 1;
                } else if (comp->channel->stateChanged(comp->channel, (int)Saop_PreModeSwitchCallBack, (int)comp, 0,
                                                       0) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08155bc8);
                    ret = 1;
                } else if (SaopCore_Create(&comp->core, configMgr, cdispatcher, comp->dbg, comp->module->modes,
                                           comp->instId) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08155c1c);
                    ret = 1;
                } else if (StarRec_PAL_ThreadCreate(comp->thread, SaopWorkerThread, comp) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08155c50);
                    ret = 1;
                } else if (SaopSvcComp_RegisterCallbacks(comp) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08155e9c);
                    ret = 1;
                } else {
                    *out = comp;
                    comp = 0;
                }
            }
        }
        if (comp != 0)
            SaopSvcComp_Destroy(&comp);
    }
    return ret;
}
