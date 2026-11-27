/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneLock {
    int type;
    char code[24];
};

struct sPhoneCmd {
    int id;
    int type;
    struct sPhoneLock *lock;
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
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_UnlockCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08123610");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_ulInvalid[] __asm__("s_0831ac70");
extern const char msg_ulType[] __asm__("s_0831ac9c");
extern const char msg_ulRespHeader[] __asm__("s_0831accc");
extern const char id_lockCodeType[] __asm__("s_0831ad0c");
extern const char msg_ulLockCodeType[] __asm__("s_0831ad1c");
extern const char id_lockCode[] __asm__("s_0831ad68");
extern const char msg_ulLockCode[] __asm__("s_0831ad74");
extern const char msg_ulNotOpen[] __asm__("s_0831adb4");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_ulPaused[] __asm__("s_0831ade0");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_ulCalloc[] __asm__("s_0831ae08");
extern const char lock_pin[] __asm__("s_0831ae40");
extern const char lock_puk[] __asm__("s_0831ae54");
extern const char msg_ulBadType[] __asm__("s_0831ae68");
extern const char msg_ulStrcpy[] __asm__("s_0831ae9c");
extern const char msg_ulRespAdd[] __asm__("s_0831aecc");
extern const char msg_ulExecute[] __asm__("s_0831af00");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_ulResp[] __asm__("s_0831af34");

int sPhone_UnlockCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    const char *lockType = 0;
    void *resp = 0;
    const char *lockCode = 0;
    int respId = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_ulInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_ulType);
            err = 1;
        } else {
            cmd.type = 9;
            cmd.id = 0;
            cmd.lock = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ulRespHeader);
                err = 1;
            } else if (GCFStruct_GetIdentifier(msg, id_lockCodeType, &lockType) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ulLockCodeType);
                result = res_paramError;
            } else if (GCFStruct_GetString(msg, id_lockCode, &lockCode) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ulLockCode);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ulNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ulPaused);
                result = res_notAllowed;
            } else {
                cmd.lock = internStarRec_PAL_calloc(1, 28);
                if (cmd.lock == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ulCalloc);
                    err = 1;
                } else {
                    if (StarRec_PAL_strcmp(lockType, lock_pin) == 0)
                        cmd.lock->type = 0;
                    else if (StarRec_PAL_strcmp(lockType, lock_puk) == 0)
                        cmd.lock->type = 1;
                    else {
                        CDispatcher_SendError2Router(p->owner, msg_ulBadType);
                        result = res_paramError;
                    }
                    if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                        if (StarRec_PAL_strcpy(cmd.lock->code, lockCode) == 0) {
                            CDispatcher_SendError2Router(p->owner, msg_ulStrcpy);
                            err = 1;
                        } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_ulRespAdd);
                            err = 1;
                        } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_ulExecute);
                            ResponseMgr_Remove(p->respMgr, resp);
                            err = 1;
                        }
                    }
                }
            }
            if (err != 0) {
                if (cmd.lock != 0) {
                    internStarRec_PAL_free(cmd.lock);
                    cmd.lock = 0;
                }
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ulResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
