/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct TTYdev_data {
    char pad00[0x30];
    void *codecMgr;
    struct PhoneCtrl *phoneCtrl;
};

struct TTYdev {
    char pad00[0x7c];
    struct TTYdev_data data;
};

struct TTYdev_WriteCtx {
    void *cb;
    void *arg;
};

int TTYdev_PhoneCtrlCreateCall(void *pc, void **gcf, const char *name) __asm__("FUN_0816016c");
int TTYdev_PhoneCtrlSendCall(void *pc, void *gcf, void *cb, void *ctx, int flags) __asm__("FUN_081601b8");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out, int *outLen)
    __asm__("FUN_08049244");
void sTTYdev_Write_respCallback(void) __asm__("FUN_0815fb64");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int TTYdev_Write(struct TTYdev *t, const char *callName, void *arg, void *cb, const void *data, int len, int handle)
    __asm__("FUN_0815fbbc");

extern const char str_handle[] __asm__("s_08351524");
extern const char str_codec[] __asm__("s_08351568");
extern const char str_codecHex[] __asm__("s_0835155c");
extern const char str_data[] __asm__("s_08351554");

int TTYdev_Write(struct TTYdev *t, const char *callName, void *arg, void *cb, const void *data, int len, int handle)
{
    void *gcf = 0;
    int outLen;
    int ok = 0;
    char *buf;
    struct TTYdev_WriteCtx *ctx;

    if (TTYdev_PhoneCtrlCreateCall(t->data.phoneCtrl, &gcf, callName) == 0)
        return 0;
    if (GCFStruct_AppendIntFV(gcf, str_handle, handle) == 0
        && GCFStruct_AppendIdentFV(gcf, str_codec, str_codecHex) == 0) {
        if (StarRec_StrCodecMgrEncode(t->data.codecMgr, str_codecHex, data, len, 0, &outLen) == 0
            && (buf = internStarRec_PAL_malloc(outLen + 1)) != 0) {
            if (StarRec_StrCodecMgrEncode(t->data.codecMgr, str_codecHex, data, len, buf, &outLen) == 0
                && GCFStruct_AppendStringFV(gcf, str_data, buf) == 0)
                ok = 1;
            internStarRec_PAL_free(buf);
        }
        if (ok == 1 && (ctx = internStarRec_PAL_malloc(8)) != 0) {
            ctx->cb = cb;
            ctx->arg = arg;
            if (TTYdev_PhoneCtrlSendCall(t->data.phoneCtrl, gcf, sTTYdev_Write_respCallback, ctx, 0) == 1)
                return 1;
            internStarRec_PAL_free(ctx);
        }
    }
    GCFStruct_FreeGCFStruct(gcf);
    return 0;
}
