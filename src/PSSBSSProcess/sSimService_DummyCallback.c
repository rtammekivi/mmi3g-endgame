/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sSimService {
    void *owner;
};

int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int sSimService_SendGCFResp(struct sSimService *s, void *resp, const char *name, const char *value) __asm__("FUN_08154c9c");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

extern const char msg_invalidMsg[] __asm__("s_0834f1e8");
extern const char msg_invalidType[] __asm__("s_0834f218");
extern const char msg_createFailed[] __asm__("s_0834f250");
extern const char id_result[] __asm__("s_0834dc90");
extern const char str_resultOk[] __asm__("s_0834db38");
extern const char msg_sendRespFailed[] __asm__("s_0834f294");

int sSimService_DummyCallback(struct sSimService *handle, struct GcfMsg *msg) __asm__("FUN_081562ac");

int sSimService_DummyCallback(struct sSimService *handle, struct GcfMsg *msg)
{
    struct sSimService *s = 0;
    int ok = 0;
    void *resp = 0;

    if (handle == 0)
        ok = 1;
    else if (s = handle, msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_invalidMsg);
        ok = 1;
    } else if (msg->type != 1) {
        CDispatcher_SendError2Router(s->owner, msg_invalidType);
        ok = 1;
    } else if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_createFailed);
        ok = 1;
    } else if (sSimService_SendGCFResp(s, resp, id_result, str_resultOk) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_sendRespFailed);
        GCFStruct_FreeGCFStruct(resp);
        ok = 1;
    }
    return ok;
}
