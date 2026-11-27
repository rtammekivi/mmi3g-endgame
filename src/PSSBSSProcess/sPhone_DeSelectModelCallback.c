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
    char padc58[0xc8c - 0xc58];
    int vendor;
    int model;
    char padc94[0xf9c - 0xc94];
    int modelSelected;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_DeSelectModelCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08124bb8");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_dmInvalid[] __asm__("s_0831c660");
extern const char msg_dmType[] __asm__("s_0831c694");
extern const char msg_dmRespHeader[] __asm__("s_0831c6cc");
extern const char msg_dmNotOpen[] __asm__("s_0831c714");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_dmRespAdd[] __asm__("s_0831c748");
extern const char msg_dmExecute[] __asm__("s_0831c784");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_dmResp[] __asm__("s_0831c7c0");

int sPhone_DeSelectModelCallback(void *handle, struct GcfMsg *msg)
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
            CDispatcher_SendError2Router(p->owner, msg_dmInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_dmType);
            err = 1;
        } else {
            p->vendor = 0;
            p->model = 0;
            cmd.type = 7;
            cmd.id = 0;
            cmd.callId = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_dmRespHeader);
                err = 1;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_dmNotOpen);
                result = res_notOpen;
            } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_dmRespAdd);
                err = 1;
            } else {
                p->modelSelected = 0;
                if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_dmExecute);
                    ResponseMgr_Remove(p->respMgr, resp);
                    err = 1;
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
