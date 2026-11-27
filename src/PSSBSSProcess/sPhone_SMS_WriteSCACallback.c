/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct ScaData {
    int type;
    char number[84];
};

struct sPhoneCmd {
    int id;
    int type;
    union {
        short none;
        struct ScaData *sca;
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
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SMS_WriteSCACallback(void *handle, struct GcfMsg *msg) __asm__("FUN_081397b0");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_paramError[] __asm__("s_08319054");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char id_result[] __asm__("s_08318674");
extern const char id_number[] __asm__("s_08319010");
extern const char id_numberType[] __asm__("s_08320150");
extern const char msg_wsInvalid[] __asm__("s_0832f438");
extern const char msg_wsType[] __asm__("s_0832f468");
extern const char msg_wsRespHeader[] __asm__("s_0832f4a0");
extern const char msg_wsNumber[] __asm__("s_0832f4e4");
extern const char msg_wsNumberType[] __asm__("s_0832f528");
extern const char msg_wsNotOpen[] __asm__("s_0832f574");
extern const char msg_wsPaused[] __asm__("s_0832f5a8");
extern const char msg_wsMalloc[] __asm__("s_0832f5d8");
extern const char msg_wsStrcpy[] __asm__("s_0832f614");
extern const char msg_wsRespAdd[] __asm__("s_0832f648");
extern const char msg_wsExecute[] __asm__("s_0832f684");
extern const char msg_wsResp[] __asm__("s_0832f6bc");

int sPhone_SMS_WriteSCACallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    void *resp = 0;
    int respId = 0;
    const char *number = 0;
    int *numberType = 0;
    struct ScaData *sca = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_wsInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_wsType);
            err = 1;
        } else {
            cmd.type = 64;
            cmd.id = 0;
            cmd.u.none = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_wsRespHeader);
                err = 1;
            } else if (GCFStruct_GetString(msg, id_number, &number) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_wsNumber);
                result = res_paramError;
            } else if (GCFStruct_GetInteger(msg, id_numberType, &numberType) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_wsNumberType);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_wsNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_wsPaused);
                result = res_notAllowed;
            } else if ((sca = internStarRec_PAL_malloc(88)) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_wsMalloc);
                err = 1;
            } else {
                sca->type = *numberType;
                cmd.u.sca = sca;
                if (StarRec_PAL_strcpy(sca->number, number) == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_wsStrcpy);
                    err = 1;
                } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_wsRespAdd);
                    err = 1;
                } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_wsExecute);
                    ResponseMgr_Remove(p->respMgr, resp);
                    err = 1;
                }
            }
            if (err != 0) {
                if (sca != 0)
                    internStarRec_PAL_free(sca);
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_wsResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
