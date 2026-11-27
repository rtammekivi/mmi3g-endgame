/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneCmd {
    int id;
    int type;
    short arg;
    char pad0a[0x48 - 0x0a];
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
    char padc58[0x1018 - 0xc58];
    int paused;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGetPINCountResp(struct sPhone *p, void *gcf, int pinCount, const char *result) __asm__("FUN_08124eb8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_GetPINCountCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08124f68");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_gpcInvalid[] __asm__("s_0831ca80");
extern const char msg_gpcType[] __asm__("s_0831cab0");
extern const char msg_gpcRespHeader[] __asm__("s_0831cae4");
extern const char msg_gpcNotOpen[] __asm__("s_0831cb28");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_gpcPaused[] __asm__("s_0831cb58");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_gpcRespAdd[] __asm__("s_0831cb88");
extern const char msg_gpcExecute[] __asm__("s_0831cbc0");
extern const char msg_gpcResp[] __asm__("s_0831cbf8");

int sPhone_GetPINCountCallback(void *handle, struct GcfMsg *msg)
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
            CDispatcher_SendError2Router(p->owner, msg_gpcInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_gpcType);
            err = 1;
        } else {
            cmd.type = 21;
            cmd.id = 0;
            cmd.arg = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_gpcRespHeader);
                err = 1;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_gpcNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_gpcPaused);
                result = res_notAllowed;
            } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_gpcRespAdd);
                err = 1;
            } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_gpcExecute);
                ResponseMgr_Remove(p->respMgr, resp);
                err = 1;
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGetPINCountResp(p, resp, 0, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_gpcResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
