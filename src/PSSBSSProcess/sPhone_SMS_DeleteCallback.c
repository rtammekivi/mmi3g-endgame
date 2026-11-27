/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneCmd {
    int id;
    int type;
    int index;
    int storage;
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
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SMS_DeleteCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08126e74");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_paramError[] __asm__("s_08319054");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char id_result[] __asm__("s_08318674");
extern const char id_index[] __asm__("s_08319370");
extern const char id_storage[] __asm__("s_0831f280");
extern const char storage_sm[] __asm__("s_0831f364");
extern const char storage_me[] __asm__("s_0831f37c");
extern const char storage_mt[] __asm__("s_0831f394");
extern const char storage_bm[] __asm__("s_0831f3ac");
extern const char storage_ta[] __asm__("s_0831f3c4");
extern const char storage_sr[] __asm__("s_0831f3dc");
extern const char msg_sdInvalid[] __asm__("s_0831f194");
extern const char msg_sdType[] __asm__("s_0831f1c4");
extern const char msg_sdRespHeader[] __asm__("s_0831f1f8");
extern const char msg_sdIndex[] __asm__("s_0831f23c");
extern const char msg_sdStorage[] __asm__("s_0831f288");
extern const char msg_sdBadIndex[] __asm__("s_0831f2d0");
extern const char msg_sdNotOpen[] __asm__("s_0831f308");
extern const char msg_sdPaused[] __asm__("s_0831f338");
extern const char msg_sdBadStorage[] __asm__("s_0831f3f4");
extern const char msg_sdRespAdd[] __asm__("s_0831f428");
extern const char msg_sdExecute[] __asm__("s_0831f460");
extern const char msg_sdResp[] __asm__("s_0831f498");

int sPhone_SMS_DeleteCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    void *resp = 0;
    int *index = 0;
    int respId = 0;
    const char *storage = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_sdInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_sdType);
            err = 1;
        } else {
            cmd.type = 52;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_sdRespHeader);
                err = 1;
            } else if (GCFStruct_GetInteger(msg, id_index, &index) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_sdIndex);
                result = res_paramError;
            } else if (GCFStruct_GetIdentifier(msg, id_storage, &storage) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_sdStorage);
                result = res_paramError;
            } else if (*index < 0) {
                CDispatcher_SendError2Router(p->owner, msg_sdBadIndex);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_sdNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_sdPaused);
                result = res_notAllowed;
            } else {
                cmd.index = *index;
                if (StarRec_PAL_strcmp(storage, storage_sm) == 0)
                    cmd.storage = 0;
                else if (StarRec_PAL_strcmp(storage, storage_me) == 0)
                    cmd.storage = 1;
                else if (StarRec_PAL_strcmp(storage, storage_mt) == 0)
                    cmd.storage = 2;
                else if (StarRec_PAL_strcmp(storage, storage_bm) == 0)
                    cmd.storage = 3;
                else if (StarRec_PAL_strcmp(storage, storage_ta) == 0)
                    cmd.storage = 4;
                else if (StarRec_PAL_strcmp(storage, storage_sr) == 0)
                    cmd.storage = 5;
                else {
                    CDispatcher_SendError2Router(p->owner, msg_sdBadStorage);
                    result = res_paramError;
                }
                if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                    if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_sdRespAdd);
                        err = 1;
                    } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_sdExecute);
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
                    CDispatcher_SendError2Router(p->owner, msg_sdResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
