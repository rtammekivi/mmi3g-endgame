/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneSmsWriteCmd {
    int id;
    int type;
    union {
        struct {
            int storage;
            void *pdu;
            int status;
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
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int pdu_InitString(void *pdu, const char *str, int flag) __asm__("FUN_08159bcc");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
struct sPhone;
int sPhone_SendSMSWritePDUResp(struct sPhone *p, void *gcf, int index, const char *result) __asm__("FUN_0812a780");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneSmsWriteCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SMS_WritePDUCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08139260");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_wpInvalid[] __asm__("s_0832ef00");
extern const char msg_wpType[] __asm__("s_0832ef30");
extern const char msg_wpRespHeader[] __asm__("s_0832ef68");
extern const char id_pdu[] __asm__("s_08323150");
extern const char msg_wpGetPdu[] __asm__("s_0832efac");
extern const char id_status[] __asm__("s_08320578");
extern const char msg_wpGetStatus[] __asm__("s_0832efec");
extern const char id_storage[] __asm__("s_0831f280");
extern const char msg_wpGetStorage[] __asm__("s_0832f034");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_wpNotOpen[] __asm__("s_0832f080");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_wpPaused[] __asm__("s_0832f0b4");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_wpAlloc[] __asm__("s_0832f0e4");
extern const char storage_0[] __asm__("s_0831f364");
extern const char storage_1[] __asm__("s_0831f37c");
extern const char storage_2[] __asm__("s_0831f394");
extern const char storage_3[] __asm__("s_0831f3ac");
extern const char storage_4[] __asm__("s_0831f3c4");
extern const char storage_5[] __asm__("s_0831f3dc");
extern const char msg_wpBadStorage[] __asm__("s_0832f120");
extern const char status_0[] __asm__("s_083208ec");
extern const char status_1[] __asm__("s_08325cf4");
extern const char status_2[] __asm__("s_08325d30");
extern const char status_3[] __asm__("s_08325d14");
extern const char msg_wpBadStatus[] __asm__("s_0832f158");
extern const char msg_spInitString[] __asm__("s_0832ebb4");
extern const char msg_wpRespAdd[] __asm__("s_0832f194");
extern const char msg_wpExecute[] __asm__("s_0832f1d0");
extern const char msg_wpResp[] __asm__("s_0832f208");

int sPhone_SMS_WritePDUCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneSmsWriteCmd cmd;
    const char *result = res_ok;
    const char *pdu = 0;
    const char *status = 0;
    void *resp = 0;
    int respId = 0;
    void *buf = 0;
    unsigned int statusVal = 0;
    const char *storage = 0;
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
            cmd.type = 63;
            cmd.id = 0;
            cmd.u.p.pdu = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_wpRespHeader);
                err = 1;
            } else if (GCFStruct_GetString(msg, id_pdu, &pdu) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_wpGetPdu);
                result = res_paramError;
            } else if (GCFStruct_GetIdentifier(msg, id_status, &status) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_wpGetStatus);
                result = res_paramError;
            } else if (GCFStruct_GetIdentifier(msg, id_storage, &storage) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_wpGetStorage);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_wpNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_wpPaused);
                result = res_notAllowed;
            } else {
                buf = internStarRec_PAL_malloc(240);
                if (buf == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_wpAlloc);
                    err = 1;
                } else {
                    if (StarRec_PAL_strcmp(storage, storage_0) == 0)
                        cmd.u.p.storage = 0;
                    else if (StarRec_PAL_strcmp(storage, storage_1) == 0)
                        cmd.u.p.storage = 1;
                    else if (StarRec_PAL_strcmp(storage, storage_2) == 0)
                        cmd.u.p.storage = 2;
                    else if (StarRec_PAL_strcmp(storage, storage_3) == 0)
                        cmd.u.p.storage = 3;
                    else if (StarRec_PAL_strcmp(storage, storage_4) == 0)
                        cmd.u.p.storage = 4;
                    else if (StarRec_PAL_strcmp(storage, storage_5) == 0)
                        cmd.u.p.storage = 5;
                    else {
                        CDispatcher_SendError2Router(p->owner, msg_wpBadStorage);
                        result = res_paramError;
                    }
                    if (StarRec_PAL_strcmp(status, status_0) == 0)
                        statusVal = 0;
                    else if (StarRec_PAL_strcmp(status, status_1) == 0)
                        statusVal = 1;
                    else if (StarRec_PAL_strcmp(status, status_2) == 0)
                        statusVal = 2;
                    else if (StarRec_PAL_strcmp(status, status_3) == 0)
                        statusVal = 3;
                    else {
                        CDispatcher_SendError2Router(p->owner, msg_wpBadStatus);
                        result = res_paramError;
                    }
                    if (__builtin_expect(StarRec_PAL_strcmp(result, res_ok), 0) == 0) {
                        int f = statusVal > 1;
                        cmd.u.p.pdu = buf;
                        cmd.u.p.status = statusVal;
                        if (pdu_InitString(buf, pdu, f) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_spInitString);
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
                }
            }
            if (err != 0) {
                if (buf != 0)
                    internStarRec_PAL_free(buf);
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendSMSWritePDUResp(p, resp, 0, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_wpResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
