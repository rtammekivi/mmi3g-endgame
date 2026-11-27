/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneCmd {
    int id;
    int type;
    union {
        short none;
        int mute;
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
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SetMuteStateCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0813b864");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_paramError[] __asm__("s_08319054");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char id_result[] __asm__("s_08318674");
extern const char id_muteState[] __asm__("s_08323688");
extern const char mute_on[] __asm__("s_0832618c");
extern const char mute_off[] __asm__("s_08326178");
extern const char msg_smInvalid[] __asm__("s_083318e4");
extern const char msg_smType[] __asm__("s_08331914");
extern const char msg_smRespHeader[] __asm__("s_0833194c");
extern const char msg_smMuteState[] __asm__("s_08331990");
extern const char msg_smNotOpen[] __asm__("s_083319dc");
extern const char msg_smPaused[] __asm__("s_08331a10");
extern const char msg_smBadState[] __asm__("s_08331a40");
extern const char msg_smRespAdd[] __asm__("s_08331a74");
extern const char msg_smExecute[] __asm__("s_08331ab0");
extern const char msg_smResp[] __asm__("s_08331ae8");

int sPhone_SetMuteStateCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    void *resp = 0;
    const char *muteState = 0;
    int respId = 0;
    int mute = -1;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_smInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_smType);
            err = 1;
        } else {
            cmd.type = 87;
            cmd.id = 0;
            cmd.u.none = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_smRespHeader);
                err = 1;
            } else if (GCFStruct_GetIdentifier(msg, id_muteState, &muteState) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_smMuteState);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_smNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_smPaused);
                result = res_notAllowed;
            } else {
                if (StarRec_PAL_strcmp(muteState, mute_on) == 0)
                    mute = 1;
                else if (StarRec_PAL_strcmp(muteState, mute_off) == 0)
                    mute = 0;
                else {
                    CDispatcher_SendError2Router(p->owner, msg_smBadState);
                    result = res_paramError;
                }
                if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                    cmd.u.mute = mute;
                    if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_smRespAdd);
                        err = 1;
                    } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_smExecute);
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
                    CDispatcher_SendError2Router(p->owner, msg_smResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
