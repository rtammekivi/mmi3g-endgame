/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneOperator {
    int pad;
    char code[44];
};

struct sPhoneCmd {
    int id;
    int type;
    int mode;
    struct sPhoneOperator *op;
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
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendCallHandlingResp(void *p, void *gcf, const char *reason, const char *result) __asm__("FUN_08126854");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SelectNetworkOperatorCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_081268f4");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_paramError[] __asm__("s_08319054");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char reason_unknown[] __asm__("s_08319278");
extern const char id_mode[] __asm__("s_0831c054");
extern const char id_code[] __asm__("s_0831eb5c");
extern const char mode_auto[] __asm__("s_0831ec6c");
extern const char mode_manu[] __asm__("s_0831ec84");
extern const char mode_deregister[] __asm__("s_0831ec9c");
extern const char mode_manuAuto[] __asm__("s_0831ecbc");
extern const char msg_snoInvalid[] __asm__("s_0831ea40");
extern const char msg_snoType[] __asm__("s_0831ea7c");
extern const char msg_snoRespHeader[] __asm__("s_0831eabc");
extern const char msg_snoMode[] __asm__("s_0831eb0c");
extern const char msg_snoCode[] __asm__("s_0831eb64");
extern const char msg_snoNotOpen[] __asm__("s_0831ebb0");
extern const char msg_snoPaused[] __asm__("s_0831ebec");
extern const char msg_snoCalloc[] __asm__("s_0831ec24");
extern const char msg_snoBadMode[] __asm__("s_0831ecdc");
extern const char msg_snoStrcpy[] __asm__("s_0831ed1c");
extern const char msg_snoRespAdd[] __asm__("s_0831ed5c");
extern const char msg_snoExecute[] __asm__("s_0831eda0");
extern const char msg_snoResp[] __asm__("s_0831ede4");

int sPhone_SelectNetworkOperatorCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    const char *mode = 0;
    void *resp = 0;
    const char *code = 0;
    int respId = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_snoInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_snoType);
            err = 1;
        } else {
            cmd.type = 37;
            cmd.id = 0;
            cmd.op = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_snoRespHeader);
                err = 1;
            } else if (GCFStruct_GetIdentifier(msg, id_mode, &mode) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_snoMode);
                result = res_paramError;
            } else if (GCFStruct_GetString(msg, id_code, &code) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_snoCode);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_snoNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_snoPaused);
                result = res_notAllowed;
            } else {
                cmd.op = internStarRec_PAL_calloc(1, 48);
                if (cmd.op == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_snoCalloc);
                    err = 1;
                } else {
                    if (StarRec_PAL_strcmp(mode, mode_auto) == 0)
                        cmd.mode = 0;
                    else if (StarRec_PAL_strcmp(mode, mode_manu) == 0)
                        cmd.mode = 1;
                    else if (StarRec_PAL_strcmp(mode, mode_deregister) == 0)
                        cmd.mode = 2;
                    else if (StarRec_PAL_strcmp(mode, mode_manuAuto) == 0)
                        cmd.mode = 3;
                    else {
                        CDispatcher_SendError2Router(p->owner, msg_snoBadMode);
                        result = res_paramError;
                    }
                    if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                        if (StarRec_PAL_strcpy(cmd.op->code, code) == 0) {
                            CDispatcher_SendError2Router(p->owner, msg_snoStrcpy);
                            err = 1;
                        } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_snoRespAdd);
                            err = 1;
                        } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_snoExecute);
                            ResponseMgr_Remove(p->respMgr, resp);
                            err = 1;
                        }
                    }
                }
            }
            if (err != 0) {
                if (cmd.op != 0) {
                    internStarRec_PAL_free(cmd.op);
                    cmd.op = 0;
                }
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendCallHandlingResp(p, resp, reason_unknown, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_snoResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
