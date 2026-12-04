/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneRingtoneCmd {
    int id;
    int type;
    union {
        struct {
            int a;
            int b;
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
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneRingtoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SetRingtoneCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0813afe0");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_srInvalid[] __asm__("s_08330ec4");
extern const char msg_srType[] __asm__("s_08330ef4");
extern const char msg_srRespHeader[] __asm__("s_08330f28");
extern const char id_srA[] __asm__("s_08330f6c");
extern const char msg_srGetA[] __asm__("s_08330f74");
extern const char id_srB[] __asm__("s_08330fb8");
extern const char msg_srGetB[] __asm__("s_08330fc0");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_srRange[] __asm__("s_08331004");
extern const char msg_srNotOpen[] __asm__("s_08331038");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_srPaused[] __asm__("s_08331068");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_srRespAdd[] __asm__("s_08331098");
extern const char msg_srExecute[] __asm__("s_083310d0");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_srResp[] __asm__("s_08331108");

int sPhone_SetRingtoneCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneRingtoneCmd cmd;
    const char *result = res_ok;
    void *resp = 0;
    int respId = 0;
    int *a = 0;
    int *b = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_srInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_srType);
            err = 1;
        } else {
            cmd.type = 72;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_srRespHeader);
                err = 1;
            } else if (GCFStruct_GetInteger(msg, id_srA, &a) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_srGetA);
                result = res_paramError;
            } else if (GCFStruct_GetInteger(msg, id_srB, &b) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_srGetB);
                result = res_paramError;
            } else if (*a < 0 || *b < 0) {
                CDispatcher_SendError2Router(p->owner, msg_srRange);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_srNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_srPaused);
                result = res_notAllowed;
            } else {
                cmd.u.p.a = *a;
                cmd.u.p.b = *b;
                if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_srRespAdd);
                    err = 1;
                } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_srExecute);
                    ResponseMgr_Remove(p->respMgr, resp);
                    err = 1;
                }
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_srResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
