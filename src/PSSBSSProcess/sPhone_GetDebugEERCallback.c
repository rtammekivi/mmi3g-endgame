/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneEERCmd {
    int id;
    int kind;
    int type;
    char pad0c[0x48 - 0x0c];
    int flags;
};

struct sPhone {
    void *owner;
    char pad04[0x0c - 0x04];
    void *phone;
    char pad10[0xe0 - 0x10];
    int notOpen;
    char pade4[0xc54 - 0xe4];
    void *respMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGetDebugEERResp(struct sPhone *p, void *gcf, int locationId, int reason, int ssRelease, const char *result) __asm__("FUN_0812b03c");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneEERCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_GetDebugEERCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0813c110");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_eerInvalid[] __asm__("s_083321b0");
extern const char msg_eerType[] __asm__("s_083321e0");
extern const char msg_eerRespHeader[] __asm__("s_08332214");
extern const char msg_eerNotOpen[] __asm__("s_08332258");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_eerRespAdd[] __asm__("s_08332288");
extern const char msg_eerExecute[] __asm__("s_083322c0");
extern const char msg_eerResp[] __asm__("s_083322f8");

int sPhone_GetDebugEERCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneEERCmd cmd;
    const char *result = res_ok;
    void *resp = 0;
    int respId = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_eerInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_eerType);
            err = 1;
        } else {
            cmd.kind = 1;
            cmd.type = 4;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_eerRespHeader);
                err = 1;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_eerNotOpen);
                result = res_notOpen;
            } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_eerRespAdd);
                err = 1;
            } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_eerExecute);
                ResponseMgr_Remove(p->respMgr, resp);
                err = 1;
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGetDebugEERResp(p, resp, 0, 0, err, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_eerResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
