/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneDriverModeCmd {
    int id;
    int type;
    int mode;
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
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneDriverModeCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SetDriverModeCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0813c7f4");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_dmInvalid[] __asm__("s_08332784");
extern const char msg_dmType[] __asm__("s_083327b8");
extern const char msg_dmRespHeader[] __asm__("s_083327f0");
extern const char id_mode[] __asm__("s_0831c054");
extern const char msg_dmGetMode[] __asm__("s_0831ad1c");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_dmNotOpen[] __asm__("s_08332838");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char mode_paused[] __asm__("s_0833286c");
extern const char mode_running[] __asm__("s_08332884");
extern const char msg_dmBadMode[] __asm__("s_083328a0");
extern const char msg_dmRespAdd[] __asm__("s_083328d8");
extern const char msg_dmExecute[] __asm__("s_08332914");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_dmResp[] __asm__("s_08332950");

int sPhone_SetDriverModeCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneDriverModeCmd cmd;
    const char *result = res_ok;
    void *resp = 0;
    const char *mode;
    int respId = 0;
    struct sPhone *p;

    mode = 0;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_dmInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_dmType);
            err = 1;
        } else {
            cmd.type = 8;
            cmd.id = 0;
            cmd.mode = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_dmRespHeader);
                err = 1;
            } else if (GCFStruct_GetIdentifier(msg, id_mode, &mode) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_dmGetMode);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_dmNotOpen);
                result = res_notOpen;
            } else {
                if (StarRec_PAL_strcmp(mode, mode_paused) == 0)
                    cmd.mode = 1;
                else if (StarRec_PAL_strcmp(mode, mode_running) == 0)
                    cmd.mode = 0;
                else {
                    CDispatcher_SendError2Router(p->owner, msg_dmBadMode);
                    result = res_paramError;
                }
                if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                    if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_dmRespAdd);
                        err = 1;
                    } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_dmExecute);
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
                    CDispatcher_SendError2Router(p->owner, msg_dmResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
