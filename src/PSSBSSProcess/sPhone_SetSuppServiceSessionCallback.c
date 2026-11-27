/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneSSSessionCmd {
    int id;
    int type;
    union {
        short arg;
        int mode;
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
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneSSSessionCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SetSuppServiceSessionCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0813bc08");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_ssInvalid[] __asm__("s_08331cf0");
extern const char msg_ssType[] __asm__("s_08331d2c");
extern const char msg_ssRespHeader[] __asm__("s_08331d6c");
extern const char id_sessionMode[] __asm__("s_08331dbc");
extern const char msg_ssGetMode[] __asm__("s_08331dcc");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_ssNotOpen[] __asm__("s_08331e24");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_ssPaused[] __asm__("s_08331e60");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char mode_on[] __asm__("s_08331e98");
extern const char mode_off[] __asm__("s_08331eb8");
extern const char msg_ssBadMode[] __asm__("s_08331ed8");
extern const char msg_ssRespAdd[] __asm__("s_08331f18");
extern const char msg_ssExecute[] __asm__("s_08331f5c");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_ssResp[] __asm__("s_08331fa0");

int sPhone_SetSuppServiceSessionCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneSSSessionCmd cmd;
    const char *result = res_ok;
    void *resp = 0;
    const char *mode = 0;
    int respId = 0;
    int on = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_ssInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_ssType);
            err = 1;
        } else {
            cmd.type = 89;
            cmd.id = 0;
            cmd.u.arg = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ssRespHeader);
                err = 1;
            } else if (GCFStruct_GetIdentifier(msg, id_sessionMode, &mode) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ssGetMode);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ssNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ssPaused);
                result = res_notAllowed;
            } else {
                if (StarRec_PAL_strcmp(mode, mode_on) == 0)
                    on = 1;
                else if (StarRec_PAL_strcmp(mode, mode_off) == 0)
                    on = 0;
                else {
                    CDispatcher_SendError2Router(p->owner, msg_ssBadMode);
                    result = res_paramError;
                }
                if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                    cmd.u.mode = on;
                    if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_ssRespAdd);
                        err = 1;
                    } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_ssExecute);
                        ResponseMgr_Remove(p->respMgr, resp);
                        err = 1;
                    }
                }
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ssResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
