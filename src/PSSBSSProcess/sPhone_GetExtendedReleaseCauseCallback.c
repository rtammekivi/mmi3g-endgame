/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneRelCauseCmd {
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
int sPhone_SendGetExtendedReleaseCauseResp(struct sPhone *p, void *gcf, const char *releaseCause, const char *result) __asm__("FUN_0812b114");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneRelCauseCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_GetExtendedReleaseCauseCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0813c364");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_ercInvalid[] __asm__("s_0833233c");
extern const char msg_ercType[] __asm__("s_08332378");
extern const char msg_ercRespHeader[] __asm__("s_083323b8");
extern const char msg_ercNotOpen[] __asm__("s_08332408");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_ercRespAdd[] __asm__("s_08332444");
extern const char msg_ercExecute[] __asm__("s_08332488");
extern const char relcs_unknown[] __asm__("s_08324d9c");
extern const char msg_ercResp[] __asm__("s_083324cc");

int sPhone_GetExtendedReleaseCauseCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneRelCauseCmd cmd;
    const char *result = res_ok;
    void *resp = 0;
    int respId = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_ercInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_ercType);
            err = 1;
        } else {
            cmd.kind = 1;
            cmd.type = 5;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ercRespHeader);
                err = 1;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ercNotOpen);
                result = res_notOpen;
            } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ercRespAdd);
                err = 1;
            } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ercExecute);
                ResponseMgr_Remove(p->respMgr, resp);
                err = 1;
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGetExtendedReleaseCauseResp(p, resp, relcs_unknown, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ercResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
