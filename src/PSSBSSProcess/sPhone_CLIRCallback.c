/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneClirCmd {
    int id;
    int type;
    union {
        struct {
            int action;
            int mode;
        } p;
        char *str[16];
    } u;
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
int GPhone_Execute(void *phone, struct sPhoneClirCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_CLIRCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08131fcc");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_clInvalid[] __asm__("s_08328d78");
extern const char msg_clType[] __asm__("s_08328da0");
extern const char msg_clRespHeader[] __asm__("s_08328dd0");
extern const char id_action[] __asm__("s_0831b068");
extern const char msg_clGetAction[] __asm__("s_08328e0c");
extern const char id_mode[] __asm__("s_0831c054");
extern const char msg_clGetMode[] __asm__("s_08328e4c");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_clNotOpen[] __asm__("s_08328e8c");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_clPaused[] __asm__("s_08328eb8");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char act_activate[] __asm__("s_0831b340");
extern const char act_query[] __asm__("s_0831b374");
extern const char msg_clBadAction[] __asm__("s_08328ee0");
extern const char mode_invoke[] __asm__("s_08328f14");
extern const char mode_dependant[] __asm__("s_08328f2c");
extern const char mode_suppress[] __asm__("s_08328f48");
extern const char msg_clBadMode[] __asm__("s_08328f60");
extern const char msg_clRespAdd[] __asm__("s_08328f8c");
extern const char msg_clExecute[] __asm__("s_08328fc0");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_clResp[] __asm__("s_08328ff0");

int sPhone_CLIRCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneClirCmd cmd;
    const char *result = res_ok;
    void *resp = 0;
    const char *action = 0;
    const char *mode = 0;
    int respId = 0;
    int act = 0;
    int clir = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_clInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_clType);
            err = 1;
        } else {
            cmd.type = 68;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_clRespHeader);
                err = 1;
            } else if (GCFStruct_GetIdentifier(msg, id_action, &action) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_clGetAction);
                result = res_paramError;
            } else if (GCFStruct_GetIdentifier(msg, id_mode, &mode) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_clGetMode);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_clNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_clPaused);
                result = res_notAllowed;
            } else {
                if (StarRec_PAL_strcmp(action, act_activate) == 0)
                    act = 1;
                else if (StarRec_PAL_strcmp(action, act_query) == 0)
                    act = 2;
                else {
                    CDispatcher_SendError2Router(p->owner, msg_clBadAction);
                    result = res_paramError;
                }
                if (StarRec_PAL_strcmp(mode, mode_invoke) == 0)
                    clir = 1;
                else if (StarRec_PAL_strcmp(mode, mode_dependant) == 0)
                    clir = 0;
                else if (StarRec_PAL_strcmp(mode, mode_suppress) == 0)
                    clir = 2;
                else {
                    CDispatcher_SendError2Router(p->owner, msg_clBadMode);
                    result = res_paramError;
                }
                if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                    cmd.u.p.action = act;
                    cmd.u.p.mode = clir;
                    if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_clRespAdd);
                        err = 1;
                    } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_clExecute);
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
                    CDispatcher_SendError2Router(p->owner, msg_clResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
