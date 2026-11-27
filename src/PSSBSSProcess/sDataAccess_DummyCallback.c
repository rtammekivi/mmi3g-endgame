/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sDataAccess {
    void *owner;
};

int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int sDataAccess_SendGCFResp(struct sDataAccess *s, void *resp, const char *name, const char *value) __asm__("FUN_08065c18");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

extern const char msg_invalidMsg[] __asm__("s_0826c0f4");
extern const char msg_invalidType[] __asm__("s_0826c124");
extern const char msg_createFailed[] __asm__("s_0826c158");
extern const char id_result[] __asm__("s_082683e4");
extern const char str_resultOk[] __asm__("s_08269988");
extern const char msg_sendRespFailed[] __asm__("s_0826c19c");

int sDataAccess_DummyCallback(struct sDataAccess *handle, struct GcfMsg *msg) __asm__("FUN_080677c4");

int sDataAccess_DummyCallback(struct sDataAccess *handle, struct GcfMsg *msg)
{
    struct sDataAccess *s = 0;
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
    } else if (sDataAccess_SendGCFResp(s, resp, id_result, str_resultOk) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_sendRespFailed);
        GCFStruct_FreeGCFStruct(resp);
        ok = 1;
    }
    return ok;
}
