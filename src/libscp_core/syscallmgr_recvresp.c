#include "scp.h"

typedef struct RespCall {
    int a0[4];
    void *arg;
    int (*cb)(void *resp, void *arg);
} RespCall;

typedef struct RespEntry {
    int id;
    RespCall *call;
    StarRec_PAL_Sema sema;
    int a12;
    int active;
} RespEntry;

typedef struct RespMgr {
    unsigned int count;
    int a4;
    StarRec_PAL_Mutex mutex;
    RespEntry *entries;
    void *disp;
} RespMgr;

typedef struct RespMsg {
    int type;
    int a4;
    int id;
} RespMsg;

int StarRec_PAL_sprintf(char *buf, const char *format, ...);
void *memset(void *s, int c, unsigned int n);
int CDispatcher_SendError2Router(void *d, const char *text);
int SysCallMgr_RecvResp(RespMgr *m, RespMsg *resp);

static const char invalidParameter[] __attribute__((aligned(4))) =
    "SysCallMgr_RecvResp(), invalid parameter \"pRespGCFStruct\".";
static const char invalidType[] __attribute__((aligned(4))) = "SysCallMgr_RecvResp(), invalid message type.";
static const char mutexWaitFailed[] __attribute__((aligned(4))) =
    "SysCallMgr_RecvResp(), StarRec_PAL_MutexWait() failed.";
extern const char syscallEmptyText[128] __attribute__((visibility("hidden")));
static const char notFound[45];
static const char invalidCall[66];
static const char semaSignalFailed[56];
static const char mutexSignalFailed[57];

int SysCallMgr_RecvResp(RespMgr *mgr, RespMsg *resp)
{
    RespMgr *m = mgr;
    int ret = 0;
    RespEntry *entry;
    RespEntry *found;
    unsigned int i;
    register unsigned int none __asm__ ("r7");
    int id;
    RespCall *call;
    char text[128];

    if (m == NULL) {
        ret = 2;
    } else if (resp == NULL) {
        ret = 2;
        CDispatcher_SendError2Router(m->disp, invalidParameter);
    } else if (resp->type != 2) {
        ret = 1;
        CDispatcher_SendError2Router(m->disp, invalidType);
    } else if (StarRec_PAL_MutexWait(m->mutex) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->disp, mutexWaitFailed);
    } else {
        id = resp->id;
        none = 0;
        for (i = none, found = NULL; i < m->count; i++) {
            if (id == m->entries[i].id) {
                found = &m->entries[i];
                i = m->count;
            }
        }
        entry = found;
        if (entry == NULL) {
            text[0] = syscallEmptyText[0];
            memset(text + 1, 0, 127);
            ret = 3;
            StarRec_PAL_sprintf(text, notFound, resp->id);
            CDispatcher_SendError2Router(m->disp, text);
        } else {
            call = entry->call;
            entry->id = 0;
            entry->a12 = 0;
            entry->active = 0;
            if (call == NULL) {
                ret = 1;
                CDispatcher_SendError2Router(m->disp, invalidCall);
            } else {
                if (call->cb != NULL && call->arg != NULL) {
                    ret = call->cb(resp, call->arg);
                }
                if (StarRec_PAL_SemaSignal(entry->sema) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->disp, semaSignalFailed);
                }
            }
        }
        if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->disp, mutexSignalFailed);
        }
    }
    return ret;
}

const char syscallEmptyText[128] __attribute__((visibility("hidden"), aligned(4))) = "";
static const char notFound[45] __attribute__((aligned(4))) = "SysCallMgr_RecvResp(), call id %d not found.";
static const char invalidCall[66] __attribute__((aligned(4))) =
    "SysCallMgr_RecvResp(), invalid system call response data pointer.";
static const char semaSignalFailed[56] __attribute__((aligned(4))) =
    "SysCallMgr_RecvResp(), StarRec_PAL_SemaSignal() failed.";
static const char mutexSignalFailed[57] __attribute__((aligned(4))) =
    "SysCallMgr_RecvResp(), StarRec_PAL_MutexSignal() failed.";
