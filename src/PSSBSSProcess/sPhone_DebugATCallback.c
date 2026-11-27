/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneDebugATCmd {
    int id;
    int type;
    union {
        struct {
            char *at;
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
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneDebugATCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_DebugATCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08134674");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_daInvalid[] __asm__("s_0832b2f0");
extern const char msg_daType[] __asm__("s_0832b31c");
extern const char msg_daRespHeader[] __asm__("s_0832b34c");
extern const char id_atString[] __asm__("s_0832b38c");
extern const char msg_daGetString[] __asm__("s_0832b398");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_daNotOpen[] __asm__("s_0832b3dc");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_daPaused[] __asm__("s_0832b408");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_daCalloc[] __asm__("s_0832b434");
extern const char msg_daStrcpy[] __asm__("s_0832b46c");
extern const char msg_daRespAdd[] __asm__("s_0832b4a4");
extern const char msg_daExecute[] __asm__("s_0832b4d8");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_daResp[] __asm__("s_0832b50c");

int sPhone_DebugATCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneDebugATCmd cmd;
    const char *result = res_ok;
    const char *at = 0;
    void *resp = 0;
    int respId = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_daInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_daType);
            err = 1;
        } else {
            cmd.type = 26;
            cmd.id = 0;
            cmd.u.p.at = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_daRespHeader);
                err = 1;
            } else if (GCFStruct_GetString(msg, id_atString, &at) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_daGetString);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_daNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_daPaused);
                result = res_notAllowed;
            } else {
                cmd.u.p.at = internStarRec_PAL_calloc(StarRec_PAL_strlen(at) + 1, 1);
                if (cmd.u.p.at == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_daCalloc);
                    err = 1;
                } else if (StarRec_PAL_strcpy(cmd.u.p.at, at) == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_daStrcpy);
                    err = 1;
                }
                if (err == 0) {
                    if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_daRespAdd);
                        err = 1;
                    } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_daExecute);
                        ResponseMgr_Remove(p->respMgr, resp);
                        err = 1;
                    }
                }
            }
            if (err != 0) {
                if (cmd.u.p.at != 0)
                    internStarRec_PAL_free(cmd.u.p.at);
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_daResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
