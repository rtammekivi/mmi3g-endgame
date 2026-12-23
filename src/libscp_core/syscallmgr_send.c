#include "scp.h"

typedef struct CallInfo {
    void *a;
    const char *name;
    void *arg;
    int (*compose)(void *gcf, void *arg);
} CallInfo;

typedef struct RespData {
    void *a0;
    const char *name;
    void *arg;
    int (*compose)(void *gcf, void *arg);
    int seconds;
    int a20;
} RespData;

typedef struct SysSlot {
    int id;
    RespData *info;
    StarRec_PAL_Sema sema;
    int timedOut;
    unsigned int countdown;
} SysSlot;

typedef struct SysMgr {
    unsigned int count;
    unsigned int timeout;
    StarRec_PAL_Mutex mutex;
    SysSlot *slots;
    void *disp;
} SysMgr;

typedef struct SysWorker {
    StarRec_PAL_Sema sema;
} SysWorker;

extern SysWorker *sysWorker __asm__("d_00059e08") __attribute__((visibility("hidden")));

int StarRec_PAL_sprintf(char *buf, const char *format, ...);
int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_SendGCFStruct2Router(void *d, void *gcf);
int GCFStruct_FreeGCFStruct(void *gcf);
int SysCallMgr_CreateCallHeader(void *a, const char *b, int id, void **gcf);
int sSysCallMgr_NextCallId(SysMgr *mgr) __asm__("FUN_00034e04");

int SysCallMgr_Send(SysMgr *mgr, RespData *data, unsigned int factor)
{
    SysMgr *m = mgr;
    int ret = 0;
    SysSlot *slot = NULL;
    void *gcf = NULL;
    int id;
    unsigned int i;
    register unsigned int none __asm__ ("r7");
    unsigned int ms;
    SysSlot *found;
    char text[256];

    if (m == NULL) {
        ret = 2;
    } else if (data == NULL) {
        ret = 2;
        CDispatcher_SendError2Router(m->disp, "SysCallMgr_Send(), invalid parameter \"pSysCallRespData\".");
    } else if (sysWorker == NULL) {
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(m->mutex) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->disp, "SysCallMgr_Send(), wait for \"pSysCallMgr->pMuxLock\"...failed.");
        } else {
            id = sSysCallMgr_NextCallId(m);
            if (SysCallMgr_CreateCallHeader(data->a0, data->name, id, &gcf) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->disp, "SysCallMgr_Send(), GCFStruct_CreateCallHeader() failed.");
            } else {
                none = 0;
                for (i = none, found = NULL; i < m->count; i++) {
                    if (m->slots[i].id == 0) {
                        found = &m->slots[i];
                        i = m->count;
                    }
                }
                slot = found;
                if (slot == NULL) {
                    GCFStruct_FreeGCFStruct(gcf);
                    ret = 1;
                    CDispatcher_SendError2Router(m->disp,
                                                 "SysCallMgr_Send(), function call sSysCallMgr_GetFreeSysCallAryPosition() failed.");
                } else {
                    ms = m->timeout * factor;
                    slot->id = id;
                    slot->info = data;
                    slot->countdown = ms / 500;
                    if (ms != slot->countdown * 500) {
                        slot->countdown++;
                    }
                    slot->timedOut = 0;
                    if (data->compose != NULL && data->arg != NULL) {
                        ret = data->compose(gcf, data->arg);
                        if (ret != 0) {
                            GCFStruct_FreeGCFStruct(gcf);
                            ret = 1;
                            CDispatcher_SendError2Router(m->disp,
                                                         "SysCallMgr_Send(), function call fpCallDataComposeFunc() failed.");
                        }
                    }
                }
            }
            if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
                GCFStruct_FreeGCFStruct(gcf);
                ret = 1;
                CDispatcher_SendError2Router(m->disp,
                                             "SysCallMgr_Send(), signal for \"pSysCallData->pMuxLock\" failed.");
            }
        }
        if (ret == 0) {
            if (CDispatcher_SendGCFStruct2Router(m->disp, gcf) != 0) {
                ret = 1;
                GCFStruct_FreeGCFStruct(gcf);
                CDispatcher_SendError2Router(m->disp, "SysCallMgr_Send(), send GCF message to router failed.");
            } else if (StarRec_PAL_SemaSignal(sysWorker->sema) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->disp,
                                             "SysCallMgr_Send(), signal for \"mg_pSysCallMgrThreadData->pSemaActive\" failed.");
            } else if (slot != NULL) {
                if (StarRec_PAL_SemaWait(slot->sema) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->disp,
                                                 "SysCallMgr_Send(), wait for \"pSysCallMgr->pSemaResp\" failed.");
                }
            } else {
                ret = 1;
                CDispatcher_SendError2Router(m->disp,
                                             "SysCallMgr_Send(), can't wait for \"pSysCallData->pSemaResp\", because "
                                             "\"pSysCallData\" is NULL.");
            }
        }
        if (m == NULL) {
            ret = 1;
            CDispatcher_SendError2Router(m->disp,
                                         "SysCallMgr_Send(), invalid system call manager instance (pSysCallMgr is NULL).");
        } else if (StarRec_PAL_MutexWait(m->mutex) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->disp, "SysCallMgr_Send(), wait for \"pSysCallMgr->pMuxLock\" failed.");
        } else {
            if (slot == NULL) {
                ret = 1;
                CDispatcher_SendError2Router(m->disp, "SysCallMgr_Send(), \"pSysCallData\" is NULL.");
            } else {
                int callId = slot->id;

                slot->id = 0;
                slot->countdown = 0;
                slot->info = NULL;
                if (slot->timedOut == 1) {
                    ret = 4;
                    StarRec_PAL_sprintf(text, "SysCallMgr_Send(), timeout (%d ms) for system call id %s:%d -> %s.",
                                        m->timeout * factor, data->a0, callId, data->name);
                    CDispatcher_SendError2Router(m->disp, text);
                }
            }
            if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->disp,
                                             "SysCallMgr_Send(), signal for \"pSysCallMgr->pMuxLock\" failed.");
            }
        }
    }
    return ret;
}
