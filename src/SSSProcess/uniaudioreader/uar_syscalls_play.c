/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "uar_syscalls.h"

extern char s_0815d5ac[], s_0815d87c[], s_0815dd04[], s_0815de44[], s_0815dec0[], s_0815def4[], s_0815df2c[],
    s_0815df5c[], s_0815df68[], s_0815dfa4[], s_0815dfe4[], s_0815e01c[], s_0815e058[], s_0815e094[], s_0815e0d0[],
    s_0815e110[], s_0815e17c[], s_0815e1c4[], s_0815e210[], s_0815e254[], s_0815e2a4[];

int uarSysCallPlayCallback(void *handle, struct GCFStruct *gcfstrct)
{
    struct GCFListElem *elem;
    int ret = 0;
    struct uar *uar = 0;
    struct uarSysCallMsg *msg = 0;
    struct GCFFV *fv = 0;
    int sent = 0;
    int count = 0;
    int i;
    char *name;

    if (handle == 0) {
        ret = 1;
        uarError(uar, 1, s_0815dec0, s_0815d5ac, 649);
    } else {
        uar = handle;
        if (gcfstrct == 0) {
            ret = 1;
            uarError(uar->cdispatcher, 1, s_0815def4, s_0815d5ac, 659);
        } else if (gcfstrct->type != 1) {
            ret = 1;
            uarError(uar->cdispatcher, 1, s_0815df2c, s_0815d5ac, 668);
        } else if (GCFStruct_GetNextFV4Name(gcfstrct->fvs, s_0815df5c, &fv) != 0) {
            ret = 1;
            uarError(uar->cdispatcher, 1, s_0815df68, s_0815d5ac, 679);
        } else if (GCFStruct_CountListElements(fv, &count) != 0) {
            ret = 1;
            uarError(uar->cdispatcher, 1, s_0815dfa4, s_0815d5ac,
                     689);
        } else if (count == 0) {
            ret = 1;
            uarInfo(uar->cdispatcher, s_0815dfe4);
        } else {
            msg = uarMalloc(uar, sizeof(struct uarSysCallMsg));
            if (msg == 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815e01c, s_0815d5ac,
                         713);
            } else {
                msg->type = 0;
                msg->u.play.count = 0;
                msg->u.play.files = 0;
                msg->u.play.files = uarMalloc(uar, count * sizeof(char *));
                if (msg->u.play.files == 0) {
                    ret = 1;
                    uarFree(uar, msg);
                    msg = 0;
                    uarError(uar->cdispatcher, 1, s_0815e058,
                             s_0815d5ac, 731);
                } else {
                    msg->type = 0;
                    msg->u.play.count = 0;
                    msg->u.play.virtualChannels = 0;
                    for (i = 0; i < count; i++)
                        msg->u.play.files[i] = 0;
                    if (count != 0)
                        elem = fv->list;
                    else
                        elem = fv->list;
                    while (elem != 0) {
                        name = elem->string;
                        if ((msg->u.play.files[msg->u.play.count] = uarMalloc(uar, StarRec_PAL_strlen(name) + 1)) == 0) {
                            ret = 1;
                            elem = 0;
                            uarError(uar->cdispatcher, 1, s_0815e094,
                                     s_0815d5ac, 765);
                        } else if (*name == '@') {
                            if (StarRec_PAL_strlen(name + 1) == 0) {
                                ret = 1;
                                uarError(uar->cdispatcher, 1,
                                         s_0815e094, s_0815d5ac, 782);
                            } else {
                                StarRec_PAL_strcpy(msg->u.play.files[msg->u.play.count], name + 1);
                                msg->u.play.virtualChannels = 1;
                                msg->u.play.count++;
                            }
                            elem = 0;
                        } else {
                            StarRec_PAL_strcpy(msg->u.play.files[msg->u.play.count], name);
                            (&msg->u.play)->count++;
                            elem = elem->next;
                        }
                    }
                    if (msg->u.play.virtualChannels == 1) {
                        if (count > 1) {
                            ret = 1;
                            uarError(uar->cdispatcher, 0,
                                     s_0815e0d0, s_0815d5ac, 819);
                        }
                        if (uar->mode == 0) {
                            ret = 1;
                            uarError(uar->cdispatcher, 0,
                                     s_0815e110,
                                     s_0815d5ac, 827);
                        }
                    }
                }
            }
        }
        if (ret == 0) {
            if (StarRec_PAL_MutexWait(uar->mutexFlags) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815e17c,
                         s_0815d5ac, 846);
            } else {
                if (uar->status != 2)
                    uar->status = 3;
                if (StarRec_PAL_MutexSignal(uar->mutexFlags) != 0) {
                    ret = 1;
                    uarError(uar->cdispatcher, 1,
                             s_0815e1c4, s_0815d5ac,
                             864);
                } else if (MsgQueue_SendMsg(uar->msgQueueSysCall, msg, 1) != 0) {
                    ret = 1;
                    uarError(uar->cdispatcher, 1, s_0815e210,
                             s_0815d5ac, 878);
                } else
                    sent = 1;
            }
        }
        elem = 0;
        if (sent == 0) {
            if (uarFreeMsgQueueSysCallMessage(uar, msg) == 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1,
                         s_0815e254, s_0815d5ac,
                         897);
            }
        }
        if (uarSysCallSvcComp_SendIdentFVResp(uar, gcfstrct, s_0815d87c, ret == 0 ? s_0815de44 : s_0815dd04) != 0) {
            ret = 1;
            uarError(uar->cdispatcher, 1,
                     s_0815e2a4, s_0815d5ac,
                     913);
        }
    }
    if (ret != 0)
        uarSetStatus(uar, 0);
    return ret;
}
