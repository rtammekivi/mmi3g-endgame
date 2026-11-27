/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MsgQueueStatus {
    int count;
    int pad4;
    int max;
};

struct NetAccess_Port {
    int open;
    int owned;
    char flag;
    char pad9[60 - 9];
};

struct NetAccess_Msg {
    void *data;
    int len;
};

struct NetAccess {
    void *owner;
    char pad4[0x18 - 4];
    void *mutex;
    char pad1c[0x28 - 0x1c];
    void *readMutex;
    char pad2c[0x180 - 0x2c];
    int status;
    char pad184[0x41c - 0x184];
    struct NetAccess_Port ports[4];
    char pad50c[0x544 - 0x50c];
    void *readResp[4];
    int readPending[4];
    void *queues[4];
    char pad574[0x7a4 - 0x574];
    char codec[4][21];
    void *codecMgr;
};

struct NetAccess_Call {
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_AppendStringFV(void *resp, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int StarRec_PAL_MsgQueueReceive(void *q, struct NetAccess_Msg **msg) __asm__("FUN_08047adc");
int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out, int *outLen) __asm__("FUN_08049244");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

extern const char str_readErrorNone[] __asm__("s_083484f4");
extern const char msg_invalidMsg[] __asm__("s_08348580");
extern const char msg_badType[] __asm__("s_083485ac");
extern const char msg_respFailed[] __asm__("s_083485e0");
extern const char msg_mutexWait[] __asm__("s_08348620");
extern const char msg_update[] __asm__("s_0834865c");
extern const char str_readErrorPhoneOff[] __asm__("s_08348694");
extern const char str_handle[] __asm__("s_083480c0");
extern const char msg_getInteger[] __asm__("s_083486ac");
extern const char str_resultParamError[] __asm__("s_08348084");
extern const char msg_portNotOpen[] __asm__("s_083486ec");
extern const char str_readErrorNotOpen[] __asm__("s_08348718");
extern const char str_codec[] __asm__("s_0834872c");
extern const char msg_getString[] __asm__("s_08348734");
extern const char str_readErrorDefault[] __asm__("s_08348774");
extern const char msg_strcpyFailed[] __asm__("s_08348788");
extern const char msg_getStatus[] __asm__("s_083487c0");
extern const char msg_receiveFailed[] __asm__("s_083487f8");
extern const char msg_callocFailed[] __asm__("s_08348834");
extern const char msg_encodeFailed[] __asm__("s_0834886c");
extern const char str_data[] __asm__("s_083484a0");
extern const char msg_appendFailed[] __asm__("s_083488ac");
extern const char str_error[] __asm__("s_083484ec");
extern const char msg_sendFailed[] __asm__("s_083488ec");
extern const char msg_threadMutexWait[] __asm__("s_08348464");
extern const char msg_threadMutexSignal[] __asm__("s_08348540");
extern const char msg_mutexSignal[] __asm__("s_08348924");
extern const char str_empty[] __asm__("d_0834707c");

int sNetAccess_ReadCallback(void *h, struct NetAccess_Call *call) __asm__("FUN_0814cfb8");

int sNetAccess_ReadCallback(void *h, struct NetAccess_Call *call)
{
    struct MsgQueueStatus status;
    struct NetAccess *n;
    int err = 0;
    void *resp = 0;
    const char *result = str_readErrorNone;
    int *handle = 0;
    const char *codec;
    struct NetAccess_Msg *msg;
    int outLen;
    char *buf;

    msg = 0;
    outLen = 0;
    codec = 0;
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
            } else if (StarRec_PAL_MutexWait(n->readMutex) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                err = 1;
            } else {
                if (n->status == 5) {
                    CDispatcher_SendError2Router(n->owner, msg_update);
                    result = str_readErrorPhoneOff;
                } else if (GCFStruct_GetInteger(call, str_handle, &handle) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_getInteger);
                    result = str_resultParamError;
                } else if (n->ports[*handle - 1].open == 0) {
                    CDispatcher_SendError2Router(n->owner, msg_portNotOpen);
                    result = str_readErrorNotOpen;
                } else if (GCFStruct_GetIdentifier(call, str_codec, &codec) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_getString);
                    result = str_readErrorDefault;
                } else if (StarRec_PAL_strcpy(n->codec[*handle - 1], codec) == 0) {
                    CDispatcher_SendError2Router(n->owner, msg_strcpyFailed);
                    err = 1;
                } else if (MsgQueue_GetStatus(n->queues[*handle - 1], &status) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_getStatus);
                    err = 1;
                } else if (status.count > 0) {
                    if (StarRec_PAL_MsgQueueReceive(n->queues[*handle - 1], &msg) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(n->owner, msg_receiveFailed);
                    }
                    if (StarRec_StrCodecMgrEncode(n->codecMgr, n->codec[*handle - 1], msg->data, msg->len, 0, &outLen) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_encodeFailed);
                        err = 1;
                    } else if ((buf = internStarRec_PAL_calloc(outLen + 1, 1)) == 0) {
                        CDispatcher_SendError2Router(n->owner, msg_callocFailed);
                        err = 1;
                    } else if (StarRec_StrCodecMgrEncode(n->codecMgr, n->codec[*handle - 1], msg->data, msg->len, buf, &outLen) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_encodeFailed);
                        err = 1;
                    } else if (GCFStruct_AppendStringFV(resp, str_data, buf) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_appendFailed);
                        err = 1;
                    } else if (sNetAccess_SendGCFResp(n, resp, str_error, result) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_sendFailed);
                        err = 1;
                    } else {
                        internStarRec_PAL_free(msg->data);
                        msg->data = 0;
                        internStarRec_PAL_free(msg);
                        msg = 0;
                        internStarRec_PAL_free(buf);
                    }
                } else if (StarRec_PAL_MutexWait(n->mutex) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_threadMutexWait);
                    err = 1;
                } else {
                    n->readResp[*handle - 1] = resp;
                    n->readPending[*handle - 1] = 1;
                    if (StarRec_PAL_MutexSignal(n->mutex) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_threadMutexSignal);
                        err = 1;
                    }
                }
                if (StarRec_PAL_MutexSignal(n->readMutex) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                    err = 1;
                }
            }
            if (StarRec_PAL_strcmp(result, str_readErrorNone) != 0) {
                if (GCFStruct_AppendStringFV(resp, str_data, str_empty) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_appendFailed);
                    err = 1;
                } else if (sNetAccess_SendGCFResp(n, resp, str_error, result) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_sendFailed);
                    err = 1;
                }
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
                if (msg != 0) {
                    if (msg->data != 0) {
                        internStarRec_PAL_free(msg->data);
                        msg->data = 0;
                    }
                    internStarRec_PAL_free(msg);
                    msg = 0;
                }
            }
        }
    }
    return err;
}
