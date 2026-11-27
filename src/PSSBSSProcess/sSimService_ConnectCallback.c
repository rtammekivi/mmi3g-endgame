/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sSimService {
    void *owner;
    char pad04[0x24];
    int handle;
    char pad2c[0x08];
    const char *dst;
    char pad38[0x14];
    void *f4c;
    int f50;
    int f54;
    void *mutex;
    int f5c;
    char pad60[0x08];
    int state;
    char pad6c[0x04];
    void *pendingResp;
    char pad74[0x18];
    char client[0x66c];
    int simState;
};

int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int SIMClient_connect(void *client) __asm__("FUN_0815e9f8");
int sSimService_SendReadCall(struct sSimService *s, int handle, const char *dst) __asm__("FUN_08156350");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int sSimService_SendGCFResp(struct sSimService *s, void *resp, const char *name, const char *value) __asm__("FUN_08154c9c");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

extern const char str_resultOk[] __asm__("s_0834db38");
extern const char msg_invalidMsg[] __asm__("s_0834f478");
extern const char msg_invalidType[] __asm__("s_0834f4a8");
extern const char msg_createFailed[] __asm__("s_0834f4e0");
extern const char msg_notOpened[] __asm__("s_0834f524");
extern const char str_resultNotOpen[] __asm__("s_0834dc34");
extern const char msg_mutexWaitFailed[] __asm__("s_0834f55c");
extern const char msg_mutexSignalFailed[] __asm__("s_0834f59c");
extern const char msg_connectFailed[] __asm__("s_0834f5e0");
extern const char msg_readCallFailed[] __asm__("s_0834f61c");
extern const char id_result[] __asm__("s_0834dc90");
extern const char msg_sendRespFailed[] __asm__("s_0834dc98");

int sSimService_ConnectCallback(struct sSimService *handle, struct GcfMsg *msg) __asm__("FUN_08156464");

int sSimService_ConnectCallback(struct sSimService *handle, struct GcfMsg *msg)
{
    struct sSimService *s;
    int ok = 0;
    void *resp = 0;
    const char *result = str_resultOk;

    if (handle == 0)
        ok = 1;
    else if (s = handle, msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_invalidMsg);
        ok = 1;
    } else if (msg->type != 1) {
        CDispatcher_SendError2Router(s->owner, msg_invalidType);
        ok = 1;
    } else {
        if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_createFailed);
            ok = 1;
        } else if (s->state != 1) {
            CDispatcher_SendError2Router(s->owner, msg_notOpened);
            result = str_resultNotOpen;
        } else {
            if (StarRec_PAL_MutexWait(s->mutex) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_mutexWaitFailed);
                ok = 1;
            } else {
                if (s->f4c != 0) {
                    internStarRec_PAL_free(s->f4c);
                    s->f4c = 0;
                }
                s->f50 = 0;
                s->f54 = 0;
                s->f5c = 0;
                if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
                    CDispatcher_SendError2Router(s->owner, msg_mutexSignalFailed);
                    ok = 1;
                }
            }
            if (ok == 0) {
                s->simState = 1;
                if (SIMClient_connect(s->client) != 0) {
                    CDispatcher_SendError2Router(s->owner, msg_connectFailed);
                    ok = 1;
                } else {
                    s->state = 2;
                    if (sSimService_SendReadCall(s, s->handle, s->dst) != 0)
                        CDispatcher_SendError2Router(s->owner, msg_readCallFailed);
                }
            }
        }
        if (ok == 0) {
            if (StarRec_PAL_strcmp(result, str_resultOk) == 0)
                s->pendingResp = resp;
            else if (sSimService_SendGCFResp(s, resp, id_result, result) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_sendRespFailed);
                GCFStruct_FreeGCFStruct(resp);
                ok = 1;
            }
        } else if (resp != 0)
            GCFStruct_FreeGCFStruct(resp);
    }
    return ok;
}
