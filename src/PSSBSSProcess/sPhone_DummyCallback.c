/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhone {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int sPhone_DummyCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08125f00");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_dcInvalid[] __asm__("s_0831de1c");
extern const char msg_dcType[] __asm__("s_0831de48");
extern const char msg_dcRespHeader[] __asm__("s_0831de78");
extern const char msg_dcResp[] __asm__("s_0831deb8");

int sPhone_DummyCallback(void *handle, struct GcfMsg *msg)
{
    struct sPhone *p = 0;
    int err = 0;
    void *resp = 0;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_dcInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_dcType);
            err = 1;
        } else if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_dcRespHeader);
            err = 1;
        } else if (sPhone_SendGCFResp(p, resp, id_result, res_ok) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_dcResp);
            GCFStruct_FreeGCFStruct(resp);
            err = 1;
        }
    }
    return err;
}
