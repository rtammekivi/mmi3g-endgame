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
    char padc58[0x1018 - 0xc58];
    int paused;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGetRegisterStateResp(struct sPhone *p, void *gcf, const char *registerState, const char *result) __asm__("FUN_0812595c");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_GetRegisterStateCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_081259fc");

extern const char msg_Invalid[] __asm__("s_0831d7d4");
extern const char msg_Type[] __asm__("s_0831d808");
extern const char msg_RespHeader[] __asm__("s_0831d844");
extern const char msg_NotOpen[] __asm__("s_0831d88c");
extern const char msg_RespAdd[] __asm__("s_0831d8c4");
extern const char msg_Execute[] __asm__("s_0831d904");
extern const char msg_Resp[] __asm__("s_0831d958");
extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char rs_unknown[] __asm__("s_0831d940");

int sPhone_GetRegisterStateCallback(void *handle, struct GcfMsg *msg)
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
            CDispatcher_SendError2Router(p->owner, msg_Invalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_Type);
            err = 1;
        } else {
            cmd.type = 1;
            cmd.arg = 12;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_RespHeader);
                err = 1;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_NotOpen);
                result = res_notOpen;
            } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_RespAdd);
                err = 1;
            } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_Execute);
                ResponseMgr_Remove(p->respMgr, resp);
                err = 1;
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGetRegisterStateResp(p, resp, rs_unknown, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_Resp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
