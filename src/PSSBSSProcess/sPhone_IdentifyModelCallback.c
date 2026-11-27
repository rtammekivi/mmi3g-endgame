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
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendIdentifyModelResp(void *p, void *gcf, const char *vendor, const char *model, const char *version,
                                 const char *result) __asm__("FUN_08124954");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_IdentifyModelCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08124a18");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_imInvalid[] __asm__("s_0831c490");
extern const char msg_imType[] __asm__("s_0831c4c4");
extern const char msg_imRespHeader[] __asm__("s_0831c4fc");
extern const char msg_imNotOpen[] __asm__("s_0831c544");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_imPaused[] __asm__("s_0831c578");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_imRespAdd[] __asm__("s_0831c5a8");
extern const char msg_imExecute[] __asm__("s_0831c5e4");
extern const char vendor_undefined[] __asm__("s_08319cbc");
extern const char model_undefined[] __asm__("s_08319df8");
extern const char version_undefined[] __asm__("s_0831ab24");
extern const char msg_imResp[] __asm__("s_0831c620");

int sPhone_IdentifyModelCallback(void *handle, struct GcfMsg *msg)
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
            CDispatcher_SendError2Router(p->owner, msg_imInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_imType);
            err = 1;
        } else {
            cmd.type = 5;
            cmd.id = 0;
            cmd.callId = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_imRespHeader);
                err = 1;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_imNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_imPaused);
                result = res_notAllowed;
            } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_imRespAdd);
                err = 1;
            } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_imExecute);
                ResponseMgr_Remove(p->respMgr, resp);
                err = 1;
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendIdentifyModelResp(p, resp, vendor_undefined, model_undefined, version_undefined,
                                                 result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_imResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
