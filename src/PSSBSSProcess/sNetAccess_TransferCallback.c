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
    char pad3c4[0x7f8 - 0x3c4];
    void *codecMgr;
};

struct NetAccess_Call {
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_StrCodecMgrDecode(void *mgr, const char *codec, const char *str, unsigned int len, void *out, unsigned int *outLen) __asm__("FUN_08047a34");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

extern const char str_resultOk[] __asm__("s_08347ad4");
extern const char msg_invalidMsg[] __asm__("s_083492a8");
extern const char msg_badType[] __asm__("s_083492d8");
extern const char msg_respFailed[] __asm__("s_08349310");
extern const char msg_notOpen[] __asm__("s_08349354");
extern const char str_resultNotOpen[] __asm__("s_08348448");
extern const char msg_mutexWait[] __asm__("s_08349388");
extern const char msg_notPowerUpdate[] __asm__("s_083493c8");
extern const char msg_statusUpdate[] __asm__("s_0834940c");
extern const char str_resultNotAllowed[] __asm__("s_0834813c");
extern const char msg_excessData[] __asm__("s_08349448");
extern const char str_data[] __asm__("s_083484a0");
extern const char msg_getString[] __asm__("s_0834947c");
extern const char str_codecHex[] __asm__("s_08346d38");
extern const char msg_tooLarge[] __asm__("s_083494c0");
extern const char str_resultParamError[] __asm__("s_08348084");
extern const char msg_decodeFailed[] __asm__("s_08349500");
extern const char msg_mutexSignal[] __asm__("s_08349544");
extern const char str_result[] __asm__("s_08347acc");
extern const char msg_sendFailed[] __asm__("s_08349588");

int sNetAccess_TransferCallback(void *h, struct NetAccess_Call *call) __asm__("FUN_0814dac8");

int sNetAccess_TransferCallback(void *h, struct NetAccess_Call *call)
{
    struct NetAccess *n;
    int err = 0;
    const char *result = str_resultOk;
    void *resp = 0;
    const char *data = 0;
    unsigned int outLen = 0;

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
            } else if (StarRec_PAL_MutexWait(n->readMutex) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                err = 1;
            } else {
                if (n->powerState != 5) {
                    CDispatcher_SendError2Router(n->owner, msg_notPowerUpdate);
                    result = str_resultNotAllowed;
                } else if (n->status != 5) {
                    CDispatcher_SendError2Router(n->owner, msg_statusUpdate);
                    result = str_resultNotAllowed;
                } else if (n->updSize == 0) {
                    CDispatcher_SendError2Router(n->owner, msg_excessData);
                    result = str_resultNotAllowed;
                } else if (GCFStruct_GetString(call, str_data, &data) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_getString);
                    result = str_resultParamError;
                } else if (StarRec_StrCodecMgrDecode(n->codecMgr, str_codecHex, data, StarRec_PAL_strlen(data), 0, &outLen) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_decodeFailed);
                    err = 1;
                } else if (outLen > 0x100) {
                    CDispatcher_SendError2Router(n->owner, msg_tooLarge);
                    result = str_resultParamError;
                } else if (StarRec_StrCodecMgrDecode(n->codecMgr, str_codecHex, data, StarRec_PAL_strlen(data), n->upd[n->updCur].data, &outLen) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_decodeFailed);
                    err = 1;
                } else {
                    n->upd[n->updCur].len = outLen;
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
                        CDispatcher_SendError2Router(n->owner, msg_sendFailed);
                        internStarRec_PAL_free(resp);
                        resp = 0;
                        err = 1;
                    }
                }
            } else if (resp != 0) {
                internStarRec_PAL_free(resp);
                resp = 0;
            }
        }
    }
    return err;
}
