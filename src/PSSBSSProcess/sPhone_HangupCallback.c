/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneCmd {
    int id;
    int type;
    short callId;
    char pad0a[0x48 - 0x0a];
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
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_HangupCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08123f4c");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_huInvalid[] __asm__("s_0831b86c");
extern const char msg_huType[] __asm__("s_0831b898");
extern const char msg_huRespHeader[] __asm__("s_0831b8c8");
extern const char id_callId[] __asm__("s_08318e60");
extern const char msg_huCallId[] __asm__("s_0831b908");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_huNotOpen[] __asm__("s_0831b948");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_huPaused[] __asm__("s_0831b974");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_huRespAdd[] __asm__("s_0831b99c");
extern const char msg_huExecute[] __asm__("s_0831b9d0");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_huResp[] __asm__("s_0831ba04");

int sPhone_HangupCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    void *resp = 0;
    int *callId = 0;
    int respId = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_huInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_huType);
            err = 1;
        } else {
            cmd.callId = 0;
            cmd.type = 15;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_huRespHeader);
                err = 1;
            } else if (GCFStruct_GetInteger(msg, id_callId, &callId) != 0 || *callId > 7) {
                CDispatcher_SendError2Router(p->owner, msg_huCallId);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_huNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_huPaused);
                result = res_notAllowed;
            } else {
                cmd.callId = *callId;
                if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_huRespAdd);
                    err = 1;
                } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_huExecute);
                    ResponseMgr_Remove(p->respMgr, resp);
                    err = 1;
                }
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_huResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
