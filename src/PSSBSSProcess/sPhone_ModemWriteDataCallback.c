/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneWriteCmd {
    int id;
    int type;
    void *len;
    int count;
    char *buf;
    char pad14[0x48 - 0x14];
    int flags;
};

struct sPhone {
    void *owner;
    char pad04[0x0c - 0x04];
    void *phone;
    char pad10[0xe4 - 0x10];
    int modemOpen;
    char pade8[0xc54 - 0xe8];
    void *respMgr;
    char padc58[0xc64 - 0xc58];
    void *codecMgr;
    char padc68[0xc88 - 0xc68];
    int modemState;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_StrCodecMgrDecode(void *mgr, const char *codec, const char *str, unsigned int len, void *out, int *outLen) __asm__("FUN_08047a34");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneWriteCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int sPhone_ModemWriteDataCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0813e6e0");

extern const char res_none[] __asm__("s_08326da8");
extern const char msg_mwInvalid[] __asm__("s_08333d30");
extern const char msg_mwType[] __asm__("s_08333d64");
extern const char msg_mwRespHeader[] __asm__("s_08333d9c");
extern const char msg_mwNotOpen[] __asm__("s_08333de4");
extern const char res_notOpen[] __asm__("s_08333e28");
extern const char msg_mwState[] __asm__("s_08333e40");
extern const char id_data[] __asm__("s_08319654");
extern const char msg_mwGetData[] __asm__("s_08333e74");
extern const char id_codec[] __asm__("s_08318550");
extern const char msg_mwGetCodec[] __asm__("s_08333eb8");
extern const char res_default[] __asm__("s_08324ecc");
extern const char msg_mwDecode[] __asm__("s_08333f00");
extern const char msg_mwCalloc[] __asm__("s_08333f48");
extern const char msg_mwRespAdd[] __asm__("s_08333f88");
extern const char msg_mwExecute[] __asm__("s_08333fc4");
extern const char id_error[] __asm__("s_08324eb0");
extern const char msg_mwResp[] __asm__("s_08334000");

int sPhone_ModemWriteDataCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneWriteCmd cmd;
    void *resp;
    const char *data;
    const char *codec;
    int outLen;
    int respId;
    const char *result;
    struct sPhone *p;

    result = res_none;
    outLen = 0;
    resp = 0;
    respId = 0;
    codec = 0;
    data = 0;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_mwInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_mwType);
            err = 1;
        } else {
            cmd.type = 99;
            cmd.id = 0;
            cmd.buf = 0;
            cmd.count = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_mwRespHeader);
                err = 1;
            } else if (p->modemOpen != 1) {
                CDispatcher_SendError2Router(p->owner, msg_mwNotOpen);
                result = res_notOpen;
            } else if (p->modemState != 1) {
                CDispatcher_SendError2Router(p->owner, msg_mwState);
                result = res_default;
            } else if (GCFStruct_GetString(msg, id_data, &data) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_mwGetData);
                result = res_default;
            } else if (GCFStruct_GetIdentifier(msg, id_codec, &codec) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_mwGetCodec);
                result = res_default;
            } else {
                if (StarRec_StrCodecMgrDecode(p->codecMgr, codec, data, StarRec_PAL_strlen(data), 0, &outLen) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_mwDecode);
                    err = 1;
                } else {
                    cmd.buf = internStarRec_PAL_calloc(outLen, 1);
                    if (cmd.buf == 0) {
                        CDispatcher_SendError2Router(p->owner, msg_mwCalloc);
                        err = 1;
                    } else if (StarRec_StrCodecMgrDecode(p->codecMgr, codec, data, StarRec_PAL_strlen(data), cmd.buf, &outLen) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_mwDecode);
                        err = 1;
                    } else {
                        cmd.len = (void *)outLen;
                        if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_mwRespAdd);
                            err = 1;
                        } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_mwExecute);
                            ResponseMgr_Remove(p->respMgr, resp);
                            err = 1;
                        }
                    }
                }
            }
            if (err == 0) {
                if (StarRec_PAL_strcmp(result, res_none) != 0) {
                    if (sPhone_SendGCFResp(p, resp, id_error, result) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_mwResp);
                        GCFStruct_FreeGCFStruct(resp);
                        err = 1;
                    }
                }
            } else {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
                if (cmd.buf != 0)
                    internStarRec_PAL_free(cmd.buf);
            }
        }
    }
    return err;
}
