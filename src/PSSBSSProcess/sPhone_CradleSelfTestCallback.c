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
int sPhone_SendCradleSelfTestResp(struct sPhone *p, void *gcf, const char *status, const char *audioConnection,
                                  const char *mobileConnection, const char *hwDefect, const char *result)
    __asm__("FUN_0812aca8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_CradleSelfTestCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08135280");

extern const char msg_Invalid[] __asm__("s_0832c100");
extern const char msg_Type[] __asm__("s_0832c134");
extern const char msg_RespHeader[] __asm__("s_0832c16c");
extern const char msg_NotOpen[] __asm__("s_0832c1b4");
extern const char msg_Paused[] __asm__("s_0832c1e8");
extern const char msg_RespAdd[] __asm__("s_0832c218");
extern const char msg_Execute[] __asm__("s_0832c254");
extern const char msg_Resp[] __asm__("s_0832c290");
extern const char res_ok[] __asm__("s_08326018");
extern const char res_diagNotAllowed[] __asm__("s_0832b62c");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char res_systemError[] __asm__("s_0832b838");
extern const char status_failed[] __asm__("s_083247a8");
extern const char diag_error[] __asm__("s_08324794");

int sPhone_CradleSelfTestCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    void *resp = 0;
    int respId = 0;
    struct sPhone *p = handle;

    if (p == 0)
        err = 1;
    else {
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_Invalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_Type);
            err = 1;
        } else if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_RespHeader);
            err = 1;
        } else {
            cmd.type = 78;
            cmd.id = 0;
            cmd.flags = 0;
            if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_NotOpen);
                result = res_diagNotAllowed;
                err = 1;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_Paused);
                result = res_notAllowed;
            } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_RespAdd);
                result = res_systemError;
                err = 1;
            } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_Execute);
                ResponseMgr_Remove(p->respMgr, resp);
                result = res_systemError;
                err = 1;
            }
            if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendCradleSelfTestResp(p, resp, status_failed, diag_error, diag_error, diag_error,
                                                  result) != 0) {
                    GCFStruct_FreeGCFStruct(resp);
                    CDispatcher_SendError2Router(p->owner, msg_Resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
