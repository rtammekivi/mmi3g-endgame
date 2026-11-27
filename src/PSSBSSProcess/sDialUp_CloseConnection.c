/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DialUp {
    void *owner;
    void *msgMgr;
    void *procList;
};

struct DialUpCallCtx {
    struct DialUp *d;
    void *resp;
    void *args;
};

int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int sDialUp_InsertSysCall(struct DialUpCallCtx *ctx, void *req, void (*cb)(void)) __asm__("FUN_08160d90");
void sDialUp_CloseConnectionCallback(void) __asm__("FUN_081610a4");
int sDialUp_CloseConnection(struct DialUp *d, void *req) __asm__("FUN_081610e4");

extern const char str_device[] __asm__("s_08351b04");

int sDialUp_CloseConnection(struct DialUp *d, void *req)
{
    const char *device = 0;
    struct DialUpCallCtx *ctx;
    char *args;

    if (GCFStruct_GetString(req, str_device, &device) != 0)
        return 1;
    ctx = internStarRec_PAL_calloc(1, 12);
    if (ctx == 0)
        return 1;
    args = internStarRec_PAL_malloc(StarRec_PAL_strlen(device) + 1);
    if (args == 0) {
        internStarRec_PAL_free(ctx);
        return 1;
    }
    StarRec_PAL_strcpy(args, device);
    ctx->args = args;
    ctx->d = d;
    return sDialUp_InsertSysCall(ctx, req, sDialUp_CloseConnectionCallback);
}
