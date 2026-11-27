/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct NetAccess {
    void *owner;
    char pad4[0x28 - 4];
    void *readMutex;
    char pad2c[0x44 - 0x2c];
    void *mutex;
    char pad48[0x180 - 0x48];
    int status;
    int pad184;
    int state;
    int powerState;
    char pad190[0x53c - 0x190];
    void *resp;
};

struct NetAccess_Call {
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

extern const char str_resultOk[] __asm__("s_08347ad4");
extern const char msg_invalidMsg[] __asm__("s_0834a120");
extern const char msg_badType[] __asm__("s_0834a150");
extern const char msg_respFailed[] __asm__("s_0834a188");
extern const char msg_notReady[] __asm__("s_0834a1cc");
extern const char str_resultNotAllowed[] __asm__("s_0834813c");
extern const char msg_mutexWait[] __asm__("s_0834a20c");
extern const char msg_powerOn[] __asm__("s_0834a24c");
extern const char msg_mutexSignal[] __asm__("s_0834a284");
extern const char str_result[] __asm__("s_08347acc");
extern const char msg_sendFailed[] __asm__("s_0834a2c8");

int sNetAccess_RestFactCallback(void *h, struct NetAccess_Call *call) __asm__("FUN_0814e84c");

int sNetAccess_RestFactCallback(void *h, struct NetAccess_Call *call)
{
    struct NetAccess *n;
    int err = 0;
    const char *result = str_resultOk;
    void *resp;

    resp = 0;
    if (h == 0)
        err = 1;
    else {
        n = h;
        if (call == 0) {
            CDispatcher_SendError2Router(n->owner, msg_invalidMsg);
            err = 1;
        } else if (call->type != 1) {
            CDispatcher_SendError2Router(n->owner, msg_badType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_respFailed);
                err = 1;
            } else if (n->status != 3) {
                CDispatcher_SendError2Router(n->owner, msg_notReady);
                result = str_resultNotAllowed;
            } else if (StarRec_PAL_MutexWait(n->readMutex) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                err = 1;
            } else {
                if (n->powerState != 4) {
                    CDispatcher_SendError2Router(n->owner, msg_powerOn);
                    result = str_resultNotAllowed;
                } else
                    n->state = 4;
                if (StarRec_PAL_MutexSignal(n->readMutex) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                    err = 1;
                }
            }
            if (err == 0) {
                if (StarRec_PAL_strcmp(result, str_resultOk) == 0) {
                    if (StarRec_PAL_MutexWait(n->mutex) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                        err = 1;
                    } else {
                        n->resp = resp;
                        if (StarRec_PAL_MutexSignal(n->mutex) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                            err = 1;
                        }
                    }
                } else if (sNetAccess_SendGCFResp(n, resp, str_result, result) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_sendFailed);
                    err = 1;
                }
            }
            if (err != 0 && resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    return err;
}
