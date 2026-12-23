#include "scp.h"

#define HIDDEN __attribute__((visibility("hidden")))

int sGCFRouter_Check(GCFRouterIf *r, void *b, int *out) __asm__("FUN_0000b008") HIDDEN;
int sMemMgr_ReleaseChecked(void *o, char *data) __asm__("FUN_0000b04c") HIDDEN;
int sRouter_ParseSend(GCFRouterIf *router, void *key, char *text, int timeout) __asm__("FUN_0000b080") HIDDEN;
int sRouter_QueueMsg(GCFRouterIf *router, void *src, char *text, int prio) __asm__("FUN_0000b170") HIDDEN;
int sRouter_PostMsg(GCFRouterIf *router, void *key, const char *name, const char *text) __asm__("FUN_0000b230") HIDDEN;
int sRouter_PostMsgSync(GCFRouterIf *router, void *key, const char *name, const char *text)
    __asm__("FUN_0000b2e4") HIDDEN;
int sGCFRouter_Thread(void *arg) __asm__("FUN_00009d08") HIDDEN;
int sNode_New(void **out, void *a) __asm__("FUN_0000c08c");
void sGCFRouter_Free(GCFRouterIf **router) __asm__("sGCFRouter_FreePub");
int sGCFRouter_Init(GCFRouterIf **out, const char *name, unsigned int queueSize, int memSize, int memCount)
    __asm__("FUN_00009034");

extern const char *errPrefix __asm__("d_00059b80") HIDDEN;
extern const char *errOutOfMemory __asm__("d_00059b84") HIDDEN;

const char gcfRouterName[] HIDDEN __attribute__((aligned(4))) = "GCFROUTER";

int sGCFRouter_Init(GCFRouterIf **out, const char *name, unsigned int queueSize, int memSize, int memCount)
{
    int ret = 0;
    const char *n = gcfRouterName;
    GCFRouterData *r;
    int *msg;
    int len;

    if (out == NULL) {
        ret = 2;
    } else if (queueSize == 0) {
        ret = 2;
    } else if (memSize == 0) {
        ret = 2;
    } else if (memCount == 0) {
        ret = 2;
    } else if ((*out = internStarRec_PAL_calloc(1, 28)) == NULL) {
        ret = 5;
    } else {
        r = internStarRec_PAL_calloc(1, 68);
        if (r == NULL) {
            ret = 5;
        } else {
            (*out)->data = r;
            (*out)->fn[0] = sGCFRouter_Check;
            (*out)->fn[1] = sMemMgr_ReleaseChecked;
            (*out)->fn[2] = sRouter_ParseSend;
            (*out)->fn[3] = sRouter_QueueMsg;
            (*out)->fn[4] = sRouter_PostMsg;
            (*out)->fn[5] = sRouter_PostMsgSync;
            if (StarRec_PAL_MutexInit(&r->listMutex) != 0 || StarRec_PAL_MutexInit(&r->lockMutex) != 0 ||
                StarRec_PAL_SemaInit(&r->sema, 1) != 0) {
                ret = 12;
            } else if (StarRec_PAL_ThreadInit(&r->thread, "RouterThread", 3) != 0) {
                ret = 12;
            } else if (MsgQueue_Init(&r->queue, queueSize) != 0) {
                ret = 12;
            } else if ((r->mem = MemMgr_Init(memSize, memCount)) == NULL) {
                ret = 12;
            } else if (sNode_New(&r->table, r->mem) != 0) {
                ret = 12;
            } else {
                if (name != NULL && *name != 0) {
                    n = name;
                }
                r->name = MemMgr_Malloc(r->mem, StarRec_PAL_strlen(n) + 1, NULL);
                if (r->name == NULL) {
                    ret = 5;
                } else {
                    StarRec_PAL_strcpy(r->name, name);
                    len = StarRec_PAL_strlen(errPrefix);
                    len += StarRec_PAL_strlen(r->name);
                    len += StarRec_PAL_strlen(errOutOfMemory);
                    msg = MemMgr_Malloc(r->mem, len + 9, NULL);
                    if (msg == NULL) {
                        ret = 5;
                    } else {
                        msg[0] = 0;
                        r->errMsg = (char *)(msg + 2);
                        msg[1] = 1;
                        StarRec_PAL_strcpy(r->errMsg, errPrefix);
                        StarRec_PAL_strcat(r->errMsg, r->name);
                        StarRec_PAL_strcat(r->errMsg, errOutOfMemory);
                        r->modeIn = 1;
                        r->modeOut = 1;
                        if (GCFParse_Init(&r->parser) != 0) {
                            ret = 12;
                        }
                        if (ret == 0) {
                            if (StarRec_PAL_ThreadCreate(r->thread, sGCFRouter_Thread, *out) != 0) {
                                ret = 12;
                            }
                        }
                    }
                }
            }
        }
        if (ret != 0) {
            sGCFRouter_Free(out);
        }
    }
    return ret;
}
