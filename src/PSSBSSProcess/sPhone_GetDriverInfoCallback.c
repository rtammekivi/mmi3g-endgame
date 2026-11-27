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
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sPhone_SendGetDriverInfoResp(struct sPhone *p, void *gcf, const char *name, const char *version,
                                 const char *result) __asm__("FUN_0812a2cc");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_GetDriverInfoCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0813ac08");

extern const char d_0830d8e2[] __asm__("d_0830d8e2");
extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_diInvalid[] __asm__("s_08330ab8");
extern const char msg_diType[] __asm__("s_08330aec");
extern const char msg_diRespHeader[] __asm__("s_08330b24");
extern const char msg_diNotOpen[] __asm__("s_08330b6c");
extern const char msg_diMalloc[] __asm__("s_08330ba0");
extern const char msg_diRespAdd[] __asm__("s_08330be0");
extern const char msg_diExecute[] __asm__("s_08330c1c");
extern const char msg_diResp[] __asm__("s_08330c58");

int sPhone_GetDriverInfoCallback(void *handle, struct GcfMsg *msg)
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
            CDispatcher_SendError2Router(p->owner, msg_diInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_diType);
            err = 1;
        } else {
            cmd.type = 18;
            cmd.id = 0;
            cmd.buf = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_diRespHeader);
                err = 1;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_diNotOpen);
                result = res_notOpen;
            } else if ((cmd.buf = internStarRec_PAL_malloc(36)) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_diMalloc);
                err = 1;
            } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_diRespAdd);
                err = 1;
            } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_diExecute);
                ResponseMgr_Remove(p->respMgr, resp);
                err = 1;
            }
            if (err != 0) {
                if (cmd.buf != 0) {
                    internStarRec_PAL_free(cmd.buf);
                    cmd.buf = 0;
                }
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGetDriverInfoResp(p, resp, d_0830d8e2 + 2, d_0830d8e2 + 2, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_diResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
