/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneCmd {
    int id;
    int type;
    int arg;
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
int sPhone_SendGetNetworkOperatorResp(void *p, void *gcf, const char *code, const char *name, const char *shortName,
                                      const char *mode, const char *result) __asm__("FUN_08128958");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_GetNetworkOperatorCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08128a3c");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_goInvalid[] __asm__("s_08321038");
extern const char msg_goType[] __asm__("s_08321070");
extern const char msg_goRespHeader[] __asm__("s_083210ac");
extern const char msg_goNotOpen[] __asm__("s_083210f8");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_goRespAdd[] __asm__("s_08321130");
extern const char msg_goExecute[] __asm__("s_08321170");
extern const char d_0830d8e2[] __asm__("d_0830d8e2");
extern const char mode_undefined[] __asm__("s_083211b0");
extern const char msg_goResp[] __asm__("s_083211d0");

int sPhone_GetNetworkOperatorCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    void *resp = 0;
    int respId = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_goInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_goType);
            err = 1;
        } else {
            cmd.type = 1;
            cmd.arg = 10;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_goRespHeader);
                err = 1;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_goNotOpen);
                result = res_notOpen;
            } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_goRespAdd);
                err = 1;
            } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_goExecute);
                ResponseMgr_Remove(p->respMgr, resp);
                err = 1;
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGetNetworkOperatorResp(p, resp, d_0830d8e2 + 2, d_0830d8e2 + 2, d_0830d8e2 + 2,
                                                      mode_undefined, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_goResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
