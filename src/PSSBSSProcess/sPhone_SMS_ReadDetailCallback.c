/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneCmd {
    int id;
    int type;
    char *index;
    int storage;
    void *buf;
    char pad14[0x48 - 0x14];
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
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendSMSPeekDetailResp(void *p, void *gcf, const char *serviceCenter, int year, int month, int day,
                                 int hour, int minute, int second, int timezone, const char *name,
                                 const char *number, const char *status, const char *text,
                                 const char *result) __asm__("FUN_08127f40");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SMS_ReadDetailCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0812811c");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_rdInvalid[] __asm__("s_08320618");
extern const char msg_rdType[] __asm__("s_08320648");
extern const char msg_rdRespHeader[] __asm__("s_08320680");
extern const char id_index[] __asm__("s_08319370");
extern const char msg_rdIndex[] __asm__("s_083206c8");
extern const char id_storage[] __asm__("s_0831f280");
extern const char msg_rdStorage[] __asm__("s_08320710");
extern const char msg_rdBadIndex[] __asm__("s_0832075c");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_rdNotOpen[] __asm__("s_08320798");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_rdPaused[] __asm__("s_083207cc");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_rdCalloc[] __asm__("s_083207fc");
extern const char storage_sm[] __asm__("s_0831f364");
extern const char storage_me[] __asm__("s_0831f37c");
extern const char storage_mt[] __asm__("s_0831f394");
extern const char storage_bm[] __asm__("s_0831f3ac");
extern const char storage_ta[] __asm__("s_0831f3c4");
extern const char storage_sr[] __asm__("s_0831f3dc");
extern const char msg_rdBadStorage[] __asm__("s_0832083c");
extern const char msg_rdRespAdd[] __asm__("s_08320874");
extern const char msg_rdExecute[] __asm__("s_083208b0");
extern const char d_0830d8e2[] __asm__("d_0830d8e2");
extern const char status_unread[] __asm__("s_083208ec");
extern const char msg_rdResp[] __asm__("s_0832090c");

int sPhone_SMS_ReadDetailCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    void *resp = 0;
    int *index = 0;
    const char *storage;
    int respId = 0;
    struct sPhone *p;

    storage = 0;
    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_rdInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_rdType);
            err = 1;
        } else {
            cmd.type = 56;
            cmd.id = 0;
            cmd.buf = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rdRespHeader);
                err = 1;
            } else if (GCFStruct_GetInteger(msg, id_index, &index) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rdIndex);
                result = res_paramError;
            } else if (GCFStruct_GetIdentifier(msg, id_storage, &storage) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rdStorage);
                result = res_paramError;
            } else if (*index < 0) {
                CDispatcher_SendError2Router(p->owner, msg_rdBadIndex);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rdNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rdPaused);
                result = res_notAllowed;
            } else {
                cmd.buf = internStarRec_PAL_calloc(1, 0x128);
                if (cmd.buf == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rdCalloc);
                    err = 1;
                } else {
                    cmd.index = (char *)*index;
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
                        CDispatcher_SendError2Router(p->owner, msg_rdBadStorage);
                        result = res_paramError;
                    }
                    if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                        if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_rdRespAdd);
                            err = 1;
                        } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_rdExecute);
                            ResponseMgr_Remove(p->respMgr, resp);
                            err = 1;
                        }
                    }
                }
            }
            if (err != 0) {
                if (cmd.buf != 0) {
                    internStarRec_PAL_free(cmd.buf);
                    cmd.buf = 0;
                }
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendSMSPeekDetailResp(p, resp, d_0830d8e2 + 2, 0, 0, 0, 0, 0, 0, 0, d_0830d8e2 + 2,
                                                 d_0830d8e2 + 2, status_unread, d_0830d8e2 + 2, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rdResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
