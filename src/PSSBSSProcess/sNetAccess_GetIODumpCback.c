/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct NetAccess_Dump {
    unsigned int pos;
    char data[256];
};

struct NetAccess {
    void *owner;
    char pad4[0x180 - 4];
    int status;
    int pad184;
    int state;
    int powerState;
    char pad190[0x7f8 - 0x190];
    void *codecMgr;
    char pad7fc[0x800 - 0x7fc];
    struct NetAccess_Dump dump;
};

struct NetAccess_Call {
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out, int *outLen) __asm__("FUN_08049244");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

extern const char str_resultOk[] __asm__("s_08347ad4");
extern const char msg_invalidMsg[] __asm__("s_0834a304");
extern const char msg_badType[] __asm__("s_0834a334");
extern const char msg_respFailed[] __asm__("s_0834a368");
extern const char msg_statusUpdate[] __asm__("s_0834a3ac");
extern const char str_resultNotAllowed[] __asm__("s_0834813c");
extern const char str_codecHex[] __asm__("s_08346d38");
extern const char msg_callocFailed[] __asm__("s_0834a3e8");
extern const char msg_encodeFailed[] __asm__("s_0834a424");
extern const char str_data[] __asm__("s_083484a0");
extern const char msg_appendFailed[] __asm__("s_0834a468");
extern const char str_empty[] __asm__("d_0834707c");
extern const char str_result[] __asm__("s_08347acc");
extern const char msg_sendFailed[] __asm__("s_0834a4a8");

int sNetAccess_GetIODumpCback(void *h, struct NetAccess_Call *call) __asm__("FUN_0814e9c0");

int sNetAccess_GetIODumpCback(void *h, struct NetAccess_Call *call)
{
    char buf[257];
    void *resp;
    int outLen;
    const char *result = str_resultOk;
    int err = 0;
    char *enc = 0;
    struct NetAccess *n;
    unsigned int len = 0;
    int i;
    struct NetAccess_Dump *d;

    resp = 0;
    outLen = 0;
    if (h == 0)
        err = 1;
    else {
        n = h;
        if (call == 0) {
            CDispatcher_SendError2Router(n->owner, msg_invalidMsg);
            err = 1;
        } else if (call->type != 1) {
            CDispatcher_SendError2Router(n->owner, msg_badType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_respFailed);
                err = 1;
            } else if (n->status == 5) {
                CDispatcher_SendError2Router(n->owner, msg_statusUpdate);
                result = str_resultNotAllowed;
            } else {
                i = 50;
                while (n->powerState != 2 && n->powerState != 5 && n->powerState != 6 && i != 0) {
                    StarRec_PAL_msleep(100);
                    i--;
                }
                if (i == 0)
                    result = str_resultNotAllowed;
                else {
                    for (;;) {
                        if (len > 255)
                            break;
                        d = &n->dump;
                        buf[len++] = d->data[d->pos];
                        d->pos = (unsigned char)(d->pos + 1);
                    }
                    if (len != 0)
                        buf[len] = 0;
                    if (StarRec_StrCodecMgrEncode(n->codecMgr, str_codecHex, buf, 0x100, 0, &outLen) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_encodeFailed);
                        err = 1;
                    } else if ((enc = internStarRec_PAL_calloc(outLen + 1, 1)) == 0) {
                        CDispatcher_SendError2Router(n->owner, msg_callocFailed);
                        err = 1;
                    } else if (StarRec_StrCodecMgrEncode(n->codecMgr, str_codecHex, buf, 0x100, enc, &outLen) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_encodeFailed);
                        err = 1;
                    } else if (GCFStruct_AppendStringFV(resp, str_data, enc) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_appendFailed);
                        err = 1;
                    }
                }
            }
            if (err == 0) {
                if (StarRec_PAL_strcmp(result, str_resultOk) != 0) {
                    if (GCFStruct_AppendStringFV(resp, str_data, str_empty) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(n->owner, msg_appendFailed);
                    }
                }
                if (sNetAccess_SendGCFResp(n, resp, str_result, result) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_sendFailed);
                    err = 1;
                } else if (enc != 0)
                    internStarRec_PAL_free(enc);
            } else if (resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    return err;
}
