/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct TTYdev {
    char pad00[0xb0];
    void *phoneCtrl;
};

struct TTYdev_GetModemsCtx {
    void *cb;
    void *arg;
};

int TTYdev_PhoneCtrlCreateCall(void *pc, void **gcf, const char *name) __asm__("FUN_0816016c");
int TTYdev_PhoneCtrlSendCall(void *pc, void *gcf, void *cb, void *ctx, int flags) __asm__("FUN_081601b8");
void sTTYdev_GetModems_respCallback(void) __asm__("FUN_0815f380");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int TTYdev_GetModems(struct TTYdev *t, void *arg, void *cb) __asm__("FUN_0815f4e8");

extern const char str_getModems[] __asm__("s_083514a4");

int TTYdev_GetModems(struct TTYdev *t, void *arg, void *cb)
{
    void *gcf = 0;
    struct TTYdev_GetModemsCtx *ctx;

    if (TTYdev_PhoneCtrlCreateCall(t->phoneCtrl, &gcf, str_getModems) == 0)
        return 0;
    ctx = internStarRec_PAL_malloc(8);
    if (ctx != 0) {
        ctx->cb = cb;
        ctx->arg = arg;
        if (TTYdev_PhoneCtrlSendCall(t->phoneCtrl, gcf, sTTYdev_GetModems_respCallback, ctx, 0) != 0)
            return 1;
        internStarRec_PAL_free(ctx);
    }
    GCFStruct_FreeGCFStruct(gcf);
    return 0;
}
