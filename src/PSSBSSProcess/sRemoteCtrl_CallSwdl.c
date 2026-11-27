/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct GRemoteCtrl {
    char pad0[0x7c];
    int busy;
};

struct GcfSrv {
    void *owner;
    char pad4[0xb0 - 4];
    int closed;
    char padb4[0xc0 - 0xb4];
    struct GRemoteCtrl *grc;
    char padc4[0x5c0 - 0xc4];
    int swdlType;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(struct GcfMsg *msg, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RemoteCtrl_SendGCFResp(struct GcfSrv *c, void *gcf, const char *ident, const char *value) __asm__("FUN_080fd4f0");
int GRemoteCtrl_SendMsg(struct GRemoteCtrl *grc, int id, void *data, int len) __asm__("FUN_08107198");
int sRemoteCtrl_CallSwdl(void *handle, struct GcfMsg *msg) __asm__("FUN_080fe328");

extern const char str_resultOk[] __asm__("s_082ecaf8");
extern const char str_resultNotOpen[] __asm__("s_082ecbdc");
extern const char str_result[] __asm__("s_082ecca4");
extern const char str_resultSystemError[] __asm__("s_082ecdb0");
extern const char msg_cswInvalid[] __asm__("s_082ecce8");
extern const char msg_cswType[] __asm__("s_082ecd14");
extern const char msg_cswRespHeader[] __asm__("s_082ecd44");
extern const char msg_cswNotOpen[] __asm__("s_082ecd80");
extern const char msg_cswSendResp[] __asm__("s_082ecdd0");

int sRemoteCtrl_CallSwdl(void *handle, struct GcfMsg *msg)
{
    int failed = 0;
    struct GcfSrv *c;
    void *resp = 0;
    const char *result = str_resultOk;
    int type;

    if (handle == 0) {
        failed = 1;
    } else {
        c = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(c->owner, msg_cswInvalid);
            failed = 1;
        } else if ((type = msg->type) != 1) {
            CDispatcher_SendError2Router(c->owner, msg_cswType);
            failed = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(c->owner, msg_cswRespHeader);
                failed = 1;
            } else if (c->closed != 0) {
                result = str_resultNotOpen;
                CDispatcher_SendError2Router(c->owner, msg_cswNotOpen);
                failed = 1;
            } else if (c->grc->busy == 0) {
                c->swdlType = type;
                GRemoteCtrl_SendMsg(c->grc, 5, 0, 2);
                c->grc->busy = type;
            } else {
                result = str_resultSystemError;
            }
            if (failed == 0) {
                if (RemoteCtrl_SendGCFResp(c, resp, str_result, result) != 0) {
                    GCFStruct_FreeGCFStruct(resp);
                    if (c != 0)
                        CDispatcher_SendError2Router(c->owner, msg_cswSendResp);
                    failed = 1;
                }
            } else if (resp != 0) {
                GCFStruct_FreeGCFStruct(resp);
            }
        }
    }
    return failed;
}
