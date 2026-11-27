/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct;

struct NetAccess_Update {
    struct GCFStruct *resp;
    char data[0x108 - 4];
};

struct NetAccess {
    void *owner;
    char pad4[0x28 - 4];
    void *readMutex;
    char pad2c[0x17c - 0x2c];
    int active;
    int status;
    int pad184;
    int state;
    int powerState;
    char pad190[0x1a4 - 0x190];
    void *updSema;
    int updSize;
    int updFlag;
    int updCur;
    struct NetAccess_Update upd[2];
    int pad3c4;
    int updDone;
};

struct NetAccess_Call {
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_SemaInit(void *sema, int value) __asm__("FUN_08047120");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
void *StarRec_PAL_memset(void *p, int c, int n) __asm__("FUN_08047174");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

extern const char str_resultOk[] __asm__("s_08347ad4");
extern const char msg_invalidMsg[] __asm__("s_08348ff4");
extern const char msg_badType[] __asm__("s_08349024");
extern const char msg_respFailed[] __asm__("s_0834905c");
extern const char msg_notOpen[] __asm__("s_083490a0");
extern const char str_resultNotOpen[] __asm__("s_08348448");
extern const char msg_alreadyUpdate[] __asm__("s_083490d4");
extern const char str_resultNotAllowed[] __asm__("s_0834813c");
extern const char str_datasize[] __asm__("s_08349118");
extern const char msg_getInteger[] __asm__("s_08349124");
extern const char str_resultParamError[] __asm__("s_08348084");
extern const char msg_mutexWait[] __asm__("s_08349168");
extern const char msg_powerState[] __asm__("s_083491a8");
extern const char msg_semaInit[] __asm__("s_083491e8");
extern const char msg_mutexSignal[] __asm__("s_08349228");
extern const char str_result[] __asm__("s_08347acc");
extern const char msg_sendFailed[] __asm__("s_0834926c");

int sNetAccess_StUpdateCallback(void *h, struct NetAccess_Call *call) __asm__("FUN_0814d8b4");

int sNetAccess_StUpdateCallback(void *h, struct NetAccess_Call *call)
{
    struct NetAccess *n;
    int err = 0;
    const char *result = str_resultOk;
    void *resp;
    int *size = 0;
    int active;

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
            } else if ((active = n->active) != 1) {
                CDispatcher_SendError2Router(n->owner, msg_notOpen);
                result = str_resultNotOpen;
            } else if (n->status == 5) {
                CDispatcher_SendError2Router(n->owner, msg_alreadyUpdate);
                result = str_resultNotAllowed;
            } else if (GCFStruct_GetInteger(call, str_datasize, &size) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_getInteger);
                result = str_resultParamError;
            } else if (StarRec_PAL_MutexWait(n->readMutex) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                err = 1;
            } else {
                if (n->powerState == 0) {
                    CDispatcher_SendError2Router(n->owner, msg_powerState);
                    result = str_resultNotAllowed;
                } else if (StarRec_PAL_SemaInit(&n->updSema, 0) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(n->owner, msg_semaInit);
                } else {
                    n->updSize = *size;
                    n->updDone = 0;
                    n->state = 5;
                    n->updCur = 0;
                    n->updFlag = active;
                    StarRec_PAL_memset(n->upd, 0, sizeof(n->upd));
                    n->upd[n->updCur].resp = resp;
                    n->updCur = 1 - n->updCur;
                    if (n->updSema != 0)
                        StarRec_PAL_SemaSignal(n->updSema);
                }
                if (StarRec_PAL_MutexSignal(n->readMutex) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                    err = 1;
                }
            }
            if (err == 0) {
                if (StarRec_PAL_strcmp(result, str_resultOk) != 0) {
                    if (sNetAccess_SendGCFResp(n, resp, str_result, result) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(n->owner, msg_sendFailed);
                    }
                }
            }
            if (err != 0 && resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    return err;
}
