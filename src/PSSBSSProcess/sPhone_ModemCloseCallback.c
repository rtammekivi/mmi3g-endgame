/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhone {
    void *owner;
    char pad04[0xe4 - 0x04];
    int modemOpen;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int sPhone_ModemCloseCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0813e3fc");

extern const char msg_mcInvalid[] __asm__("s_083339b4");
extern const char msg_mcType[] __asm__("s_083339e4");
extern const char msg_mcRespHeader[] __asm__("s_08333a18");
extern const char msg_mcNotOpen[] __asm__("s_08333a5c");
extern const char id_result[] __asm__("s_08318674");
extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_mcResp[] __asm__("s_08333a9c");

int sPhone_ModemCloseCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    void *resp = 0;
    struct sPhone *p = 0;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_mcInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_mcType);
            err = 1;
        } else if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_mcRespHeader);
            err = 1;
        } else if (p->modemOpen != 1)
            CDispatcher_SendError2Router(p->owner, msg_mcNotOpen);
        else {
            p->modemOpen = 0;
            if (sPhone_SendGCFResp(p, resp, id_result, res_ok) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_mcResp);
                GCFStruct_FreeGCFStruct(resp);
                err = 1;
            }
        }
    }
    return err;
}
