/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneReadCmd {
    int id;
    int type;
    int len;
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
    char padc58[0xee0 - 0xc58];
    const char *codec;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneReadCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SendReadStringResp(void *p, void *gcf, const char *ident, const char *value,
                              const char *resultIdent, const char *result) __asm__("FUN_08127108");
int sPhone_ModemReadDataCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0813e4bc");

extern const char res_none[] __asm__("s_08326d98");
extern const char msg_mrInvalid[] __asm__("s_08333ad8");
extern const char msg_mrType[] __asm__("s_08333b0c");
extern const char msg_mrRespHeader[] __asm__("s_08333b44");
extern const char msg_mrNotOpen[] __asm__("s_08333b8c");
extern const char id_codec[] __asm__("s_08318550");
extern const char msg_mrGetCodec[] __asm__("s_08333bc0");
extern const char codec_none[] __asm__("s_0830d674");
extern const char codec_hex[] __asm__("s_0830d680");
extern const char msg_mrBadCodec[] __asm__("s_08333c08");
extern const char msg_mrCalloc[] __asm__("s_08333c38");
extern const char msg_mrRespAdd[] __asm__("s_08333c78");
extern const char msg_mrExecute[] __asm__("s_08333cb4");
extern const char id_data[] __asm__("s_08319654");
extern const char str_empty[] __asm__("d_0830d8e2+2");
extern const char id_error[] __asm__("s_08324eb0");
extern const char msg_mrResp[] __asm__("s_08333cf0");

int sPhone_ModemReadDataCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneReadCmd cmd;
    const char *result = res_none;
    void *resp = 0;
    const char *codec = 0;
    int respId = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_mrInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_mrType);
            err = 1;
        } else {
            cmd.type = 100;
            cmd.len = 128;
            cmd.id = 0;
            cmd.buf = 0;
            cmd.count = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_mrRespHeader);
                err = 1;
            } else if (p->modemOpen != 1)
                CDispatcher_SendError2Router(p->owner, msg_mrNotOpen);
            else if (GCFStruct_GetIdentifier(msg, id_codec, &codec) != 0)
                CDispatcher_SendError2Router(p->owner, msg_mrGetCodec);
            else {
                if (StarRec_PAL_strcmp(codec_none, codec) == 0)
                    p->codec = codec_none;
                else if (StarRec_PAL_strcmp(codec_hex, codec) == 0)
                    p->codec = codec_hex;
                else {
                    p->codec = codec_hex;
                    CDispatcher_SendError2Router(p->owner, msg_mrBadCodec);
                    err = 1;
                }
                if (err == 0) {
                    cmd.buf = internStarRec_PAL_calloc(cmd.len, 1);
                    if (cmd.buf == 0) {
                        CDispatcher_SendError2Router(p->owner, msg_mrCalloc);
                        err = 1;
                    } else if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_mrRespAdd);
                        err = 1;
                    } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_mrExecute);
                        ResponseMgr_Remove(p->respMgr, resp);
                        err = 1;
                    }
                    if (err == 0) {
                        if (StarRec_PAL_strcmp(result, res_none) != 0) {
                            if (sPhone_SendReadStringResp(p, resp, id_data, str_empty, id_error, result) != 0) {
                                CDispatcher_SendError2Router(p->owner, msg_mrResp);
                                GCFStruct_FreeGCFStruct(resp);
                                err = 1;
                            }
                        }
                    } else {
                        if (cmd.buf != 0) {
                            internStarRec_PAL_free(cmd.buf);
                            cmd.buf = 0;
                        }
                        if (resp != 0)
                            GCFStruct_FreeGCFStruct(resp);
                    }
                } else if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            }
        }
    }
    return err;
}
