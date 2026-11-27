/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneCmd {
    int id;
    int type;
    void *buf;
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
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
int pdu_InitString(void *pdu, const char *str, int flag) __asm__("FUN_08159bcc");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendSendPDUResp(void *p, void *gcf, int msgReference, const char *result) __asm__("FUN_0812a6d0");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SendPDUCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08138dc8");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_spInvalid[] __asm__("s_0832ea48");
extern const char msg_spType[] __asm__("s_0832ea74");
extern const char msg_spRespHeader[] __asm__("s_0832eaa4");
extern const char d_0832314d[] __asm__("d_0832314d");
extern const char msg_spPdu[] __asm__("s_0832eae4");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_spNotOpen[] __asm__("s_0832eb24");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_spPaused[] __asm__("s_0832eb50");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_spMalloc[] __asm__("s_0832eb7c");
extern const char msg_spInitString[] __asm__("s_0832ebb4");
extern const char msg_spRespAdd[] __asm__("s_0832ebe8");
extern const char msg_spExecute[] __asm__("s_0832ec1c");
extern const char msg_spResp[] __asm__("s_0832ec50");

int sPhone_SendPDUCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    void *resp;
    const char *pdu = 0;
    int respId;
    void *buf = 0;
    struct sPhone *p;

    resp = 0;
    respId = 0;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_spInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_spType);
            err = 1;
        } else {
            cmd.type = 61;
            cmd.id = 0;
            cmd.buf = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_spRespHeader);
                err = 1;
            } else if (GCFStruct_GetString(msg, d_0832314d + 3, &pdu) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_spPdu);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_spNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_spPaused);
                result = res_notAllowed;
            } else {
                buf = internStarRec_PAL_malloc(0xf0);
                if (buf == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_spMalloc);
                    err = 1;
                } else {
                    cmd.buf = buf;
                    if (pdu_InitString(buf, pdu, 1) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_spInitString);
                        err = 1;
                    } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_spRespAdd);
                        err = 1;
                    } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_spExecute);
                        ResponseMgr_Remove(p->respMgr, resp);
                        err = 1;
                    }
                }
            }
            if (err != 0) {
                if (buf != 0)
                    internStarRec_PAL_free(buf);
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendSendPDUResp(p, resp, 0, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_spResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
