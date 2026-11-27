/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhone {
    void *owner;
    char pad04[0xe0 - 0x04];
    int notOpen;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int sPhone_AppendCallList(void *p, void *gcf) __asm__("FUN_08121584");
int sPhone_GetCallListCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_081244b0");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_clInvalid[] __asm__("s_0831be20");
extern const char msg_clType[] __asm__("s_0831be50");
extern const char msg_clRespHeader[] __asm__("s_0831be84");
extern const char msg_clNotOpen[] __asm__("s_0831bec8");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_clAppend[] __asm__("s_0831bef8");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_clResp[] __asm__("s_0831bf38");

int sPhone_GetCallListCallback(void *handle, struct GcfMsg *msg)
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
            CDispatcher_SendError2Router(p->owner, msg_clInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_clType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_clRespHeader);
                err = 1;
            } else {
                if (p->notOpen != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_clNotOpen);
                    result = res_notOpen;
                }
                if (sPhone_AppendCallList(p, resp) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_clAppend);
                    err = 1;
                }
            }
            if (err == 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_clResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            } else if (resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    return err;
}
