/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneCmd {
    int id;
    int type;
    char *number;
    char *arg;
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
int GCFStruct_GetString(void *gcf, const char *key, char **value) __asm__("FUN_08048268");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_WriteProductionDataCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08122498");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_wpInvalid[] __asm__("s_08319594");
extern const char msg_wpType[] __asm__("s_083195cc");
extern const char msg_wpRespHeader[] __asm__("s_08319608");
extern const char id_data[] __asm__("s_08319654");
extern const char msg_wpData[] __asm__("s_0831965c");
extern const char msg_wpNotOpen[] __asm__("s_083196a8");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_wpPaused[] __asm__("s_083196e0");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_wpCalloc[] __asm__("s_08319718");
extern const char msg_wpStrcpy[] __asm__("s_0831975c");
extern const char msg_wpRespAdd[] __asm__("s_083197a0");
extern const char msg_wpExecute[] __asm__("s_083197e0");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_wpResp[] __asm__("s_08319820");

int sPhone_WriteProductionDataCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    char *data = 0;
    void *resp = 0;
    int respId = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_wpInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_wpType);
            err = 1;
        } else {
            cmd.type = 75;
            cmd.id = 0;
            cmd.number = 0;
            cmd.arg = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_wpRespHeader);
                err = 1;
            } else if (GCFStruct_GetString(msg, id_data, &data) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_wpData);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_wpNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_wpPaused);
                result = res_notAllowed;
            } else {
                cmd.arg = (char *)(StarRec_PAL_strlen(data) + 1);
                cmd.number = internStarRec_PAL_calloc(StarRec_PAL_strlen(data) + 1, 1);
                if (cmd.number == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_wpCalloc);
                    err = 1;
                } else if (StarRec_PAL_strcpy(cmd.number, data) == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_wpStrcpy);
                    err = 1;
                } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_wpRespAdd);
                    err = 1;
                } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_wpExecute);
                    ResponseMgr_Remove(p->respMgr, resp);
                    err = 1;
                }
            }
            if (err != 0) {
                if (cmd.number != 0)
                    internStarRec_PAL_free(cmd.number);
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_wpResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
