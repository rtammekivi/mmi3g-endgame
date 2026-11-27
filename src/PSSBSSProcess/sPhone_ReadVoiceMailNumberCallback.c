/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneCmd {
    int id;
    int type;
    void *buf;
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
void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendReadVoiceMailNumberResp(void *p, void *gcf, const char *number, int numberType,
                                       const char *result) __asm__("FUN_08127cb4");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_ReadVoiceMailNumberCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08127d7c");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_vmInvalid[] __asm__("s_08320240");
extern const char msg_vmType[] __asm__("s_08320278");
extern const char msg_vmRespHeader[] __asm__("s_083202b4");
extern const char msg_vmNotOpen[] __asm__("s_08320300");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_vmPaused[] __asm__("s_08320338");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_vmCalloc[] __asm__("s_08320370");
extern const char msg_vmRespAdd[] __asm__("s_083203b4");
extern const char msg_vmExecute[] __asm__("s_083203f4");
extern const char d_0830d8e2[] __asm__("d_0830d8e2");
extern const char msg_vmResp[] __asm__("s_08320434");

int sPhone_ReadVoiceMailNumberCallback(void *handle, struct GcfMsg *msg)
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
            CDispatcher_SendError2Router(p->owner, msg_vmInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_vmType);
            err = 1;
        } else {
            cmd.type = 70;
            cmd.id = 0;
            cmd.buf = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_vmRespHeader);
                err = 1;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_vmNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_vmPaused);
                result = res_notAllowed;
            } else {
                cmd.buf = internStarRec_PAL_malloc(88);
                if (cmd.buf == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_vmCalloc);
                    err = 1;
                } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_vmRespAdd);
                    err = 1;
                } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_vmExecute);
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
                if (sPhone_SendReadVoiceMailNumberResp(p, resp, d_0830d8e2 + 2, 0, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_vmResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
