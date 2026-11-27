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
int sPhone_ReadRevisionCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_081271a0");

extern const char d_0830d8e2[] __asm__("d_0830d8e2");
extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char id_result[] __asm__("s_08318674");
extern const char id_model[] __asm__("s_08319bbc");
extern const char msg_rrInvalid[] __asm__("s_0831f58c");
extern const char msg_rrType[] __asm__("s_0831f5bc");
extern const char msg_rrRespHeader[] __asm__("s_0831f5f4");
extern const char msg_rrNotOpen[] __asm__("s_0831f638");
extern const char msg_rrPaused[] __asm__("s_0831f66c");
extern const char msg_rrCalloc[] __asm__("s_0831f69c");
extern const char msg_rrRespAdd[] __asm__("s_0831f6d8");
extern const char msg_rrExecute[] __asm__("s_0831f714");
extern const char msg_rrResp[] __asm__("s_0831f74c");

int sPhone_ReadRevisionCallback(void *handle, struct GcfMsg *msg)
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
            CDispatcher_SendError2Router(p->owner, msg_rrInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_rrType);
            err = 1;
        } else {
            cmd.type = 51;
            cmd.len = 200;
            cmd.id = 0;
            cmd.buf = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rrRespHeader);
                err = 1;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rrNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rrPaused);
                result = res_notAllowed;
            } else {
                cmd.buf = internStarRec_PAL_calloc(cmd.len + 1, 1);
                if (cmd.buf == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rrCalloc);
                    err = 1;
                } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rrRespAdd);
                    err = 1;
                } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rrExecute);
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
                if (sPhone_SendReadStringResp(p, resp, id_model, d_0830d8e2 + 2, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rrResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
