/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "uar_syscalls.h"

extern char s_0815d5ac[], s_0815d87c[], s_0815d884[], s_0815dd10[], s_0815e2f8[], s_0815e32c[], s_0815e364[],
    s_0815e394[], s_0815e3d0[], s_0815e41c[], s_0815e460[], s_0815e4a4[], s_0815e4ec[], s_0815e534[], s_0815e568[],
    s_0815e5a0[], s_0815e5d8[], s_0815e61c[], s_0815e668[], s_0815e6bc[], s_0815e704[], s_0815e738[], s_0815e770[],
    s_0815e7a0[];

int uarSysCallWaitCallback(void *handle, struct GCFStruct *gcfstrct)
{
    struct uar *uar = 0;
    int ret = 0;
    int queued = 0;
    struct uarSysCallMsg *msg;

    if (handle == 0) {
        ret = 1;
        uarError(uar, 1, s_0815e2f8, s_0815d5ac, 1194);
    } else {
        uar = handle;
        if (gcfstrct == 0) {
            ret = 1;
            uarError(uar->cdispatcher, 1, s_0815e32c, s_0815d5ac, 1204);
        } else if (gcfstrct->type != 1) {
            ret = 1;
            uarError(uar->cdispatcher, 1, s_0815e364, s_0815d5ac, 1212);
        } else if (StarRec_PAL_MutexWait(uar->mutexFlags) != 0) {
            ret = 1;
            uarError(uar->cdispatcher, 1, s_0815e4ec, s_0815d5ac, 1221);
        } else {
            if (uar->status == 2 || uar->status == 3) {
                msg = uarMalloc(uar, sizeof(struct uarSysCallMsg));
                if (msg == 0) {
                    ret = 1;
                    uarError(uar->cdispatcher, 1, s_0815e394, s_0815d5ac, 1235);
                } else {
                    msg->type = 2;
                    if (GCFStruct_CreateRespHeader(gcfstrct, &msg->u.resp) != 0) {
                        ret = 1;
                        uarError(uar->cdispatcher, 1, s_0815e3d0, s_0815d5ac, 1247);
                    } else if (MsgQueue_SendMsg(uar->msgQueueSysCall, msg, 1) != 0) {
                        ret = 1;
                        GCFStruct_FreeGCFStruct(msg->u.resp);
                        uarFreeMsgQueueSysCallMessage(uar, msg);
                        uarError(uar->cdispatcher, 1, s_0815e41c, s_0815d5ac, 1261);
                    } else if (StarRec_PAL_MutexWait(uar->mutexLLAccess) != 0) {
                        ret = 1;
                        uarError(uar->cdispatcher, 1, s_0815e4a4, s_0815d5ac, 1270);
                    } else {
                        if (StarRec_LL_addFirst(uar->lstWaitSysCalls, msg->u.resp) != 0) {
                            ret = 1;
                            uarError(uar->cdispatcher, 1, s_0815e460, s_0815d5ac, 1282);
                        } else
                            queued = 1;
                        if (StarRec_PAL_MutexSignal(uar->mutexLLAccess) != 0) {
                            ret = 1;
                            uarError(uar->cdispatcher, 1, s_0815e4a4, s_0815d5ac, 1297);
                        }
                    }
                }
            }
            if (StarRec_PAL_MutexSignal(uar->mutexFlags) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815e4ec, s_0815d5ac, 1310);
            }
        }
        if (queued == 0)
            ret = uarSysCallSvcComp_SendIdentFVResp(uar, gcfstrct, s_0815d87c, s_0815dd10);
    }
    return ret;
}

int uarSysCallWaitResponse(struct uar *uar, struct GCFStruct *gcfRef, const char *result)
{
    struct GCFStruct *gcf = 0;
    int ret = 1;
    int run = 1;

    if (uar == 0) {
        ret = 0;
        uarError(0, 1, s_0815e534, s_0815d5ac, 1552);
    } else if (gcfRef == 0) {
        ret = 0;
        uarError(uar->cdispatcher, 1, s_0815e568, s_0815d5ac, 1559);
    } else if (result == 0) {
        ret = 0;
        uarError(uar->cdispatcher, 1, s_0815e5a0, s_0815d5ac, 1566);
    } else if (StarRec_PAL_MutexWait(uar->mutexLLAccess) != 0) {
        ret = 0;
        uarError(uar->cdispatcher, 1, s_0815e6bc, s_0815d5ac, 1575);
    } else {
        if (StarRec_LL_getFirst(uar->lstWaitSysCalls, &gcf) == 0) {
            do {
                if (gcf->id == gcfRef->id) {
                    if (StarRec_LL_remove(uar->lstWaitSysCalls, gcf) != 0) {
                        ret = 0;
                        uarError(uar->cdispatcher, 1, s_0815e5d8, s_0815d5ac, 1597);
                    } else if (GCFStruct_AppendIdentFV(gcf, s_0815d87c, result) != 0) {
                        ret = 0;
                        GCFStruct_FreeGCFStruct(gcf);
                        uarError(uar->cdispatcher, 1, s_0815e61c, s_0815d5ac, 1610);
                    } else if (CDispatcher_SendGCFStruct2Router(uar->cdispatcher, gcf) != 0) {
                        ret = 0;
                        GCFStruct_FreeGCFStruct(gcf);
                        uarError(uar->cdispatcher, 1, s_0815e668, s_0815d5ac, 1622);
                    }
                    run = 0;
                }
            } while (StarRec_LL_getNext(uar->lstWaitSysCalls, &gcf) == 0 && run == 1);
        }
        if (StarRec_PAL_MutexSignal(uar->mutexLLAccess) != 0) {
            ret = 0;
            uarError(uar->cdispatcher, 1, s_0815e6bc, s_0815d5ac, 1645);
        }
    }
    return ret;
}

int uarAbortWaitCallback(void *handle, struct GCFStruct *gcfstrct)
{
    struct uar *uar = 0;
    int ret = 0;

    if (handle == 0) {
        ret = 1;
        uarError(uar, 1, s_0815e704, s_0815d5ac, 1364);
    } else {
        uar = handle;
        if (gcfstrct == 0) {
            ret = 1;
            uarError(uar->cdispatcher, 1, s_0815e738, s_0815d5ac, 1374);
        } else if (gcfstrct->type != 3) {
            ret = 1;
            uarError(uar->cdispatcher, 1, s_0815e770, s_0815d5ac, 1383);
        } else if (uarSysCallWaitResponse(uar, gcfstrct, s_0815d884) == 0) {
            ret = 1;
            uarError(uar->cdispatcher, 1, s_0815e7a0, s_0815d5ac, 1392);
        }
    }
    return ret;
}
