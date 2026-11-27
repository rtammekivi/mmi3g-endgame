/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct;

struct NetAccess_Update {
    struct GCFStruct *resp;
    int len;
    char data[0x108 - 8];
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
    unsigned int updSize;
    int updFlag;
    int updCur;
    struct NetAccess_Update upd[2];
    int updAborted;
    int updDone;
};

struct NetAccess_Call {
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
void *StarRec_PAL_memset(void *p, int c, int n) __asm__("FUN_08047174");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

extern const char str_resultOk[] __asm__("s_08347ad4");
extern const char msg_invalidMsg[] __asm__("s_083495c4");
extern const char msg_badType[] __asm__("s_083495f4");
extern const char msg_respFailed[] __asm__("s_0834962c");
extern const char msg_notOpen[] __asm__("s_08349670");
extern const char str_resultNotOpen[] __asm__("s_08348448");
extern const char msg_notUpdate[] __asm__("s_083496a4");
extern const char str_resultNotAllowed[] __asm__("s_0834813c");
extern const char msg_mutexWait[] __asm__("s_083496e4");
extern const char msg_mutexSignal[] __asm__("s_08349724");
extern const char str_resultSystemError[] __asm__("s_08347c30");
extern const char str_updateError[] __asm__("s_08349768");
extern const char str_updateOk[] __asm__("s_0834977c");
extern const char str_updateAborted[] __asm__("s_08349790");
extern const char str_success[] __asm__("s_083497a8");
extern const char msg_appendFailed[] __asm__("s_083497b0");
extern const char str_result[] __asm__("s_08347acc");
extern const char msg_sendFailed[] __asm__("s_083497f4");

int sNetAccess_FiUpdateCallback(void *h, struct NetAccess_Call *call) __asm__("FUN_0814dd58");

int sNetAccess_FiUpdateCallback(void *h, struct NetAccess_Call *call)
{
    struct NetAccess *n;
    int err = 0;
    const char *result = str_resultOk;
    void *resp = 0;
    const char *success;
    int i;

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
            } else if (n->active != 1) {
                CDispatcher_SendError2Router(n->owner, msg_notOpen);
                result = str_resultNotOpen;
            } else if (n->status != 5) {
                CDispatcher_SendError2Router(n->owner, msg_notUpdate);
                result = str_resultNotAllowed;
            } else if (StarRec_PAL_MutexWait(n->readMutex) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                err = 1;
            } else {
                n->state = 3;
                StarRec_PAL_memset(n->upd, 0, sizeof(n->upd));
                if (StarRec_PAL_MutexSignal(n->readMutex) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                }
                i = 50;
                while ((n->state != 0 || n->powerState != 2) && i != 0) {
                    StarRec_PAL_msleep(100);
                    i--;
                }
                if (i == 0)
                    result = str_resultSystemError;
            }
            if (err == 0) {
                if (StarRec_PAL_strcmp(result, str_resultOk) != 0)
                    success = str_updateError;
                else if (n->updDone == 1)
                    success = str_updateOk;
                else {
                    if (n->updAborted == 1)
                        success = str_updateAborted;
                    else
                        success = str_updateError;
                    n->updAborted = 0;
                }
                if (GCFStruct_AppendIdentFV(resp, str_success, success) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_appendFailed);
                    err = 1;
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
