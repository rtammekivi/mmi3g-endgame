/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-cse-follow-jumps -fno-cse-skip-blocks */
struct GcfSrv {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RemoteCtrl_SendGCFResp(struct GcfSrv *c, void *gcf, const char *ident, const char *value) __asm__("FUN_080fd4f0");
int sRemoteCtrl_DummyCallback(void *handle, int *msg) __asm__("FUN_080feee8");

extern const char str_result[] __asm__("s_082ecca4");
extern const char str_bthsResultOk[] __asm__("s_082ece0c");
extern const char msg_dcInvalid[] __asm__("s_082edc28");
extern const char msg_dcType[] __asm__("s_082edc58");
extern const char msg_dcCreateRespHeader[] __asm__("s_082edc8c");
extern const char msg_dcSendGCFResp[] __asm__("s_082edcd0");

int sRemoteCtrl_DummyCallback(void *handle, int *msg)
{
    int failed = 0;
    struct GcfSrv *c;
    void *resp = 0;

    if (handle == 0) {
        failed = 1;
    } else {
        c = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(c->owner, msg_dcInvalid);
            failed = 1;
        } else if (*msg != 1) {
            CDispatcher_SendError2Router(c->owner, msg_dcType);
            failed = 1;
        } else if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
            CDispatcher_SendError2Router(c->owner, msg_dcCreateRespHeader);
            failed = 1;
        } else if (RemoteCtrl_SendGCFResp(c, resp, str_result, str_bthsResultOk) != 0) {
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(c->owner, msg_dcSendGCFResp);
            failed = 1;
        }
    }
    return failed;
}
