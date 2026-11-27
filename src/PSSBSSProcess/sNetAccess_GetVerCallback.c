/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct;

struct NetAccess {
    void *owner;
    char pad4[0x28 - 4];
    void *readMutex;
    char pad2c[0x16c - 0x2c];
    const char *nadInfo;
    const char *hwRevision;
    const char *swRevision;
    char pad178[0x180 - 0x178];
    int status;
    int pad184;
    int state;
    int powerState;
    char pad190[0x540 - 0x190];
    struct GCFStruct *verResp;
};

struct NetAccess_Call {
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, struct GCFStruct **resp) __asm__("FUN_080489a0");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int sNetAccess_SendVersionResponse(struct NetAccess *n, void *resp, const char *result) __asm__("FUN_0814ec28");

extern const char str_resultOk[] __asm__("s_08347ad4");
extern const char msg_invalidMsg[] __asm__("s_0834a78c");
extern const char msg_badType[] __asm__("s_0834a7bc");
extern const char msg_respFailed[] __asm__("s_0834a7f0");
extern const char msg_alreadyActive[] __asm__("s_0834a834");
extern const char str_resultNotAllowed[] __asm__("s_0834813c");
extern const char msg_sendVersion[] __asm__("s_0834a870");
extern const char msg_mutexWait[] __asm__("s_08348b4c");
extern const char str_resultSystemError[] __asm__("s_08347c30");
extern const char msg_mutexSignal[] __asm__("s_08348d6c");

int sNetAccess_GetVerCallback(void *h, struct NetAccess_Call *call) __asm__("FUN_0814efbc");

int sNetAccess_GetVerCallback(void *h, struct NetAccess_Call *call)
{
    struct NetAccess *n;
    int err = 0;
    int pending = 0;
    const char *result = str_resultOk;
    struct GCFStruct *resp = 0;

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
        } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
            CDispatcher_SendError2Router(n->owner, msg_respFailed);
            err = 1;
        } else if (n->verResp != 0) {
            CDispatcher_SendError2Router(n->owner, msg_alreadyActive);
            if (sNetAccess_SendVersionResponse(n, resp, str_resultNotAllowed) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_sendVersion);
                err = 1;
            }
        } else if (StarRec_PAL_MutexWait(n->readMutex) != 0) {
            CDispatcher_SendError2Router(n->owner, msg_mutexWait);
            err = 1;
        } else {
            if (n->swRevision == 0 || n->hwRevision == 0 || n->nadInfo == 0) {
                if (n->status != 6) {
                    if (n->powerState == 1 || n->powerState == 3)
                        pending = 1;
                    else
                        result = str_resultSystemError;
                }
            }
            if (pending == 1) {
                n->verResp = resp;
                if (StarRec_PAL_MutexSignal(n->readMutex) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                    err = 1;
                }
            } else {
                if (StarRec_PAL_MutexSignal(n->readMutex) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                }
                if (sNetAccess_SendVersionResponse(n, resp, result) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_sendVersion);
                    err = 1;
                }
            }
        }
    }
    return err;
}
