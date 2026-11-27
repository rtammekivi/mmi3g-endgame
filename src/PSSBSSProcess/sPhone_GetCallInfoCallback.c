/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneCall {
    int state;
    char pad04[0x08 - 0x04];
    char number[0xac - 0x08];
    int numberType;
    char name[0x16c - 0xb0];
};

struct sPhone {
    void *owner;
    char pad04[0xe0 - 0x04];
    int notOpen;
    char pade4[0xec - 0xe4];
    struct sPhoneCall call[8];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_GetCallInfoCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08128bb8");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_ciInvalid[] __asm__("s_08321214");
extern const char msg_ciType[] __asm__("s_08321244");
extern const char msg_ciRespHeader[] __asm__("s_08321278");
extern const char id_callId[] __asm__("s_08318e60");
extern const char msg_ciCallId[] __asm__("s_083212bc");
extern const char msg_ciParam[] __asm__("s_08321300");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_ciNotOpen[] __asm__("s_08321334");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_csParam[] __asm__("s_0831bd14");
extern const char id_number[] __asm__("s_08319010");
extern const char id_numberType[] __asm__("s_08320150");
extern const char msg_csAppendInt[] __asm__("s_08321364");
extern const char id_name[] __asm__("s_0831dcd4");
extern const char msg_csAppendString[] __asm__("s_083213a4");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_csAppendIdent[] __asm__("s_0831bd54");
extern const char msg_csSend[] __asm__("s_0831bd98");
extern const char msg_ciResp[] __asm__("s_083213e8");

static int sPhone_SendGetCallInfoResp(struct sPhone *p, void *gcf, const char *number, int numberType,
                                      const char *name, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_csParam);
        err = 1;
    } else if (GCFStruct_AppendStringFV(gcf, id_number, number) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_csAppendString);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_numberType, numberType) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_csAppendInt);
        err = 1;
    } else if (GCFStruct_AppendStringFV(gcf, id_name, name) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_csAppendString);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_csAppendIdent);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_csSend);
        err = 1;
    }
    return err;
}

int sPhone_GetCallInfoCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    const char *result = res_ok;
    void *resp = 0;
    int *callId = 0;
    const char *number = 0;
    const char *name = 0;
    int numberType = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_ciInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_ciType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                err = 1;
                CDispatcher_SendError2Router(p->owner, msg_ciRespHeader);
            } else if (GCFStruct_GetInteger(msg, id_callId, &callId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ciCallId);
                result = res_paramError;
            } else if (*callId > 7) {
                CDispatcher_SendError2Router(p->owner, msg_ciParam);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ciNotOpen);
                result = res_notOpen;
            } else {
                number = p->call[*callId - 1].number;
                numberType = p->call[*callId - 1].numberType;
                name = p->call[*callId - 1].name;
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (sPhone_SendGetCallInfoResp(p, resp, number, numberType, name, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ciResp);
                GCFStruct_FreeGCFStruct(resp);
                err = 1;
            }
        }
    }
    return err;
}
