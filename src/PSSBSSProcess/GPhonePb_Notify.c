/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhonePb {
    unsigned int flags;
    void (*cb)(void *ctx);
    void *cbCtx;
};

void GPhonePb_Notify(struct GPhonePb *p) __asm__("FUN_081a4ed0");

void GPhonePb_Notify(struct GPhonePb *p)
{
    p->cb(p->cbCtx);
}
