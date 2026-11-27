/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneCmd {
    int id;
    int type;
    char pad08[0x48 - 0x08];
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
int sPhone_SendIdentifyCradleResp(struct sPhone *p, void *gcf, int serviceId, int recordLocalId, const char *partNumber,
                                  const char *hwDate, const char *swDate, int suplierId, const char *manufacturingDate,
                                  const char *serialNumber, const char *result) __asm__("FUN_0812ab70");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_IdentifyCradleCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08134898");

extern const char diag_ok[] __asm__("s_08326018");
extern const char msg_icInvalid[] __asm__("s_0832b544");
extern const char msg_icType[] __asm__("s_0832b578");
extern const char msg_icRespHeader[] __asm__("s_0832b5b0");
extern const char msg_icNotOpen[] __asm__("s_0832b5f8");
extern const char diag_notAllowed[] __asm__("s_0832b62c");
extern const char msg_icPaused[] __asm__("s_0832b644");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_icRespAdd[] __asm__("s_0832b674");
extern const char msg_icExecute[] __asm__("s_0832b6b0");
extern const char d_0830d8e2[] __asm__("d_0830d8e2");
extern const char msg_icResp[] __asm__("s_0832b6ec");

int sPhone_IdentifyCradleCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = diag_ok;
    void *resp = 0;
    int respId = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_icInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_icType);
            err = 1;
        } else {
            cmd.type = 77;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_icRespHeader);
                err = 1;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_icNotOpen);
                result = diag_notAllowed;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_icPaused);
                result = res_notAllowed;
            } else if (StarRec_PAL_strcmp(result, diag_ok) == 0) {
                if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_icRespAdd);
                    err = 1;
                } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_icExecute);
                    ResponseMgr_Remove(p->respMgr, resp);
                    err = 1;
                }
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, diag_ok) != 0) {
                if (sPhone_SendIdentifyCradleResp(p, resp, 0, 0, d_0830d8e2 + 2, d_0830d8e2 + 2, d_0830d8e2 + 2, 0,
                                                  d_0830d8e2 + 2, d_0830d8e2 + 2, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_icResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
