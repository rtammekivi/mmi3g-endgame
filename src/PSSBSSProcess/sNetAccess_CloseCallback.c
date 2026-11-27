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
};

struct NetAccess {
    void *owner;
    char pad4[0x18 - 4];
    void *mutex;
    char pad1c[0x17c - 0x1c];
    int active;
    char pad180[0x3cc - 0x180];
    char *ownerName;
    char pad3d0[0x41c - 0x3d0];
    struct NetAccess_Port ports[4];
    char pad50c[0x514 - 0x50c];
    unsigned int openCount;
    char pad518[0x520 - 0x518];
    int dunPort;
    char pad524[0x544 - 0x524];
    void *readResp[4];
    int readPending[4];
    void *queues[4];
};

struct NetAccess_Call {
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_AppendStringFV(void *resp, const char *ident, const char *value) __asm__("FUN_08046764");
int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int StarRec_PAL_MsgQueueReceive(void *q, struct NetAccess_Msg **msg) __asm__("FUN_08047adc");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

extern const char str_resultOk[] __asm__("s_08347ad4");
extern const char msg_invalidMsg[] __asm__("s_08348300");
extern const char msg_badType[] __asm__("s_08348330");
extern const char msg_respFailed[] __asm__("s_08348364");
extern const char str_handle[] __asm__("s_083480c0");
extern const char msg_getInteger[] __asm__("s_083483a8");
extern const char str_resultParamError[] __asm__("s_08348084");
extern const char msg_notOpen[] __asm__("s_083483ec");
extern const char msg_portNotOpen[] __asm__("s_0834841c");
extern const char str_resultNotOpen[] __asm__("s_08348448");
extern const char msg_mutexWait[] __asm__("s_08348464");
extern const char str_data[] __asm__("s_083484a0");
extern const char str_empty[] __asm__("d_0834707c");
extern const char msg_appendFailed[] __asm__("s_083484a8");
extern const char str_error[] __asm__("s_083484ec");
extern const char str_readErrorNone[] __asm__("s_083484f4");
extern const char msg_sendFailed[] __asm__("s_08348504");
extern const char msg_mutexSignal[] __asm__("s_08348540");
extern const char str_result[] __asm__("s_08347acc");

int sNetAccess_CloseCallback(void *h, struct NetAccess_Call *call) __asm__("FUN_0814cccc");

int sNetAccess_CloseCallback(void *h, struct NetAccess_Call *call)
{
    struct MsgQueueStatus status;
    struct NetAccess *n;
    int anyOpen = 0;
    int err = 0;
    void *resp = 0;
    const char *result = str_resultOk;
    int *handle = 0;
    struct NetAccess_Msg *msg = 0;
    unsigned int max;
    unsigned int i;
    int idx;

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
                err = 1;
                CDispatcher_SendError2Router(n->owner, msg_respFailed);
            } else if (GCFStruct_GetInteger(call, str_handle, &handle) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_getInteger);
                result = str_resultParamError;
            } else if (n->active != 1) {
                CDispatcher_SendError2Router(n->owner, msg_notOpen);
                result = str_resultNotOpen;
            } else if (n->ports[*handle - 1].open == 0) {
                CDispatcher_SendError2Router(n->owner, msg_portNotOpen);
                result = str_resultNotOpen;
            } else {
                if (n->dunPort == *handle)
                    n->dunPort = 0;
                n->ports[*handle - 1].open = 0;
                if (n->openCount == 0)
                    n->ports[*handle - 1].owned = 0;
                n->ports[*handle - 1].flag = 0;
                idx = *handle - 1;
                MsgQueue_GetStatus(n->queues[idx], &status);
                while (status.count-- != 0) {
                    StarRec_PAL_MsgQueueReceive(n->queues[idx], &msg);
                    internStarRec_PAL_free(msg->data);
                    msg->data = 0;
                    internStarRec_PAL_free(msg);
                    msg = 0;
                }
                if (StarRec_PAL_MutexWait(n->mutex) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                    err = 1;
                } else {
                    if (n->readPending[idx] != 0) {
                        if (GCFStruct_AppendStringFV(n->readResp[idx], str_data, str_empty) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_appendFailed);
                            err = 1;
                        } else if (sNetAccess_SendGCFResp(n, n->readResp[idx], str_error, str_readErrorNone) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_sendFailed);
                            internStarRec_PAL_free(n->readResp[idx]);
                            n->readResp[idx] = 0;
                            err = 1;
                        } else
                            n->readResp[idx] = 0;
                    }
                    n->readPending[idx] = 0;
                    if (StarRec_PAL_MutexSignal(n->mutex) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                        err = 1;
                    }
                }
                max = n->openCount;
                if (max == 0)
                    max = 1;
                max++;
                for (i = 1; i < max; i++)
                    if (n->ports[i - 1].open == 1)
                        anyOpen = 1;
                if (anyOpen == 0) {
                    n->active = anyOpen;
                    if (n->ownerName != 0) {
                        internStarRec_PAL_free(n->ownerName);
                        n->ownerName = 0;
                    }
                }
            }
            if (err == 0) {
                if (sNetAccess_SendGCFResp(n, resp, str_result, result) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_sendFailed);
                    internStarRec_PAL_free(resp);
                    resp = 0;
                    err = 1;
                }
            } else if (resp != 0) {
                internStarRec_PAL_free(resp);
                resp = 0;
            }
        }
    }
    return err;
}
