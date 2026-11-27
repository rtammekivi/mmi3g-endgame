/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneCmd {
    int id;
    int type;
    union {
        short none;
        char *buf;
    } u;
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
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sPhone_SendSMSReadSCAResp(struct sPhone *p, void *gcf, const char *number, int numberType, const char *result) __asm__("FUN_0812a8f8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SMS_ReadSCACallback(void *handle, struct GcfMsg *msg) __asm__("FUN_081395dc");

extern const char d_0830d8e2[] __asm__("d_0830d8e2");
extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_rsInvalid[] __asm__("s_0832f248");
extern const char msg_rsType[] __asm__("s_0832f278");
extern const char msg_rsRespHeader[] __asm__("s_0832f2ac");
extern const char msg_rsNotOpen[] __asm__("s_0832f2f0");
extern const char msg_rsPaused[] __asm__("s_0832f320");
extern const char msg_rsMalloc[] __asm__("s_0832f350");
extern const char msg_rsRespAdd[] __asm__("s_0832f38c");
extern const char msg_rsExecute[] __asm__("s_0832f3c4");
extern const char msg_rsResp[] __asm__("s_0832f3fc");

int sPhone_SMS_ReadSCACallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    void *resp = 0;
    int respId = 0;
    char *buf = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_rsInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_rsType);
            err = 1;
        } else {
            cmd.type = 60;
            cmd.id = 0;
            cmd.u.none = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rsRespHeader);
                err = 1;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rsNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rsPaused);
                result = res_notAllowed;
            } else if ((buf = internStarRec_PAL_malloc(88)) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_rsMalloc);
                err = 1;
            } else {
                cmd.u.buf = buf;
                if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rsRespAdd);
                    err = 1;
                } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rsExecute);
                    ResponseMgr_Remove(p->respMgr, resp);
                    err = 1;
                }
            }
            if (err != 0) {
                if (buf != 0)
                    internStarRec_PAL_free(buf);
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendSMSReadSCAResp(p, resp, d_0830d8e2 + 2, 0, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rsResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
