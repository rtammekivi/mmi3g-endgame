/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhone {
    void *owner;
    char pad04[0xe0 - 0x04];
    int notOpen;
    char pade4[0xee4 - 0xe4];
    const char *handsfreeMode;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_GetHandsfreeCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_081245a8");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_hfInvalid[] __asm__("s_0831bf74");
extern const char msg_hfType[] __asm__("s_0831bfa4");
extern const char msg_hfRespHeader[] __asm__("s_0831bfdc");
extern const char msg_hfNotOpen[] __asm__("s_0831c020");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_hfAppend[] __asm__("s_0831c05c");
extern const char id_mode[] __asm__("s_0831c054");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_hfResp[] __asm__("s_0831c0a0");

int sPhone_GetHandsfreeCallback(void *handle, struct GcfMsg *msg)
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
            CDispatcher_SendError2Router(p->owner, msg_hfInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_hfType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_hfRespHeader);
                err = 1;
            } else {
                if (p->notOpen != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_hfNotOpen);
                    result = res_notOpen;
                }
                if (GCFStruct_AppendIdentFV(resp, id_mode, p->handsfreeMode) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_hfAppend);
                    err = 1;
                }
            }
            if (err == 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_hfResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            } else if (resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    return err;
}
