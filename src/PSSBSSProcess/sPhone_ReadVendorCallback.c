/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneCmd {
    int id;
    int type;
    char *buf;
    int len;
    char pad10[0x48 - 0x10];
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
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendReadStringResp(void *p, void *gcf, const char *ident, const char *value,
                              const char *resultIdent, const char *result) __asm__("FUN_08127108");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_ReadVendorCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08127554");

extern const char d_0830d8e2[] __asm__("d_0830d8e2");
extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char id_result[] __asm__("s_08318674");
extern const char id_vendor[] __asm__("s_08319b6c");
extern const char msg_rvInvalid[] __asm__("s_0831f974");
extern const char msg_rvType[] __asm__("s_0831f9a4");
extern const char msg_rvRespHeader[] __asm__("s_0831f9d8");
extern const char msg_rvNotOpen[] __asm__("s_0831fa1c");
extern const char msg_rvPaused[] __asm__("s_0831fa4c");
extern const char msg_rvCalloc[] __asm__("s_0831fa78");
extern const char msg_rvRespAdd[] __asm__("s_0831fab4");
extern const char msg_rvExecute[] __asm__("s_0831faec");
extern const char msg_rvResp[] __asm__("s_0831fb24");

int sPhone_ReadVendorCallback(void *handle, struct GcfMsg *msg)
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
            CDispatcher_SendError2Router(p->owner, msg_rvInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_rvType);
            err = 1;
        } else {
            cmd.type = 48;
            cmd.len = 100;
            cmd.id = 0;
            cmd.buf = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rvRespHeader);
                err = 1;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rvNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rvPaused);
                result = res_notAllowed;
            } else {
                cmd.buf = internStarRec_PAL_calloc(cmd.len + 1, 1);
                if (cmd.buf == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rvCalloc);
                    err = 1;
                } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rvRespAdd);
                    err = 1;
                } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rvExecute);
                    ResponseMgr_Remove(p->respMgr, resp);
                    err = 1;
                }
            }
            if (err != 0) {
                if (cmd.buf != 0) {
                    internStarRec_PAL_free(cmd.buf);
                    cmd.buf = 0;
                }
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendReadStringResp(p, resp, id_vendor, d_0830d8e2 + 2, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rvResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
