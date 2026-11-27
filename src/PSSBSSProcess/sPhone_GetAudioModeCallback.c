/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhone {
    void *owner;
    char pad04[0xe0 - 0x04];
    int notOpen;
    char pade4[0xee8 - 0xe4];
    const char *audioMode;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_GetAudioModeCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_081246ac");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_amInvalid[] __asm__("s_0831c0dc");
extern const char msg_amType[] __asm__("s_0831c10c");
extern const char msg_amRespHeader[] __asm__("s_0831c144");
extern const char msg_amNotOpen[] __asm__("s_0831c188");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_amAppend[] __asm__("s_0831c1bc");
extern const char id_mode[] __asm__("s_0831c054");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_amResp[] __asm__("s_0831c200");

int sPhone_GetAudioModeCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    const char *result = res_ok;
    void *resp = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_amInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_amType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_amRespHeader);
                err = 1;
            } else {
                if (p->notOpen != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_amNotOpen);
                    result = res_notOpen;
                }
                if (GCFStruct_AppendIdentFV(resp, id_mode, p->audioMode) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_amAppend);
                    err = 1;
                }
            }
            if (err == 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_amResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            } else if (resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    return err;
}
