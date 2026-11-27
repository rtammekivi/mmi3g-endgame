/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sSimService {
    void *owner;
    char pad04[0x64];
    int state;
    int connMode;
    char pad70[0x04];
    void *pendingResp;
    char pad78[0x14];
    char client[0x66c];
    int simState;
};

int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int SIMClient_disconnect(void *client, int mode) __asm__("FUN_0815ea50");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int sSimService_SendGCFResp(struct sSimService *s, void *resp, const char *name, const char *value) __asm__("FUN_08154c9c");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

extern const char str_resultOk[] __asm__("s_0834db38");
extern const char msg_invalidMsg[] __asm__("s_0834db50");
extern const char msg_invalidType[] __asm__("s_0834db80");
extern const char msg_createFailed[] __asm__("s_0834dbb8");
extern const char msg_notOpened[] __asm__("s_0834dbfc");
extern const char str_resultNotOpen[] __asm__("s_0834dc34");
extern const char msg_disconnectFailed[] __asm__("s_0834dc50");
extern const char id_result[] __asm__("s_0834dc90");
extern const char msg_sendRespFailed[] __asm__("s_0834dc98");

int sSimService_DisconCallback(struct sSimService *s, struct GcfMsg *msg) __asm__("FUN_08154fe4");

int sSimService_DisconCallback(struct sSimService *handle, struct GcfMsg *msg)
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
            ok = 1;
            CDispatcher_SendError2Router(s->owner, msg_createFailed);
        } else if (s->state == 0) {
            CDispatcher_SendError2Router(s->owner, msg_notOpened);
            result = str_resultNotOpen;
        } else if (s->simState == 0 || s->simState == 3)
            ;
        else {
            if (s->connMode == 1) {
                if (SIMClient_disconnect(s->client, 0) != 0) {
                    ok = 1;
                    CDispatcher_SendError2Router(s->owner, msg_disconnectFailed);
                } else
                    s->simState = 3;
            } else {
                if (SIMClient_disconnect(s->client, 1) != 0) {
                    ok = 1;
                    CDispatcher_SendError2Router(s->owner, msg_disconnectFailed);
                } else
                    s->simState = 3;
            }
            if (s->simState == 3)
                s->state = 4;
            s->connMode = 0;
        }
        if (ok == 0) {
            if (StarRec_PAL_strcmp(result, str_resultOk) == 0 && s->simState != 0)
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
