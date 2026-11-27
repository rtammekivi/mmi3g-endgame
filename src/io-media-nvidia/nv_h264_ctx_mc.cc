/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gc_ctx {
    char pad0[0x23c];
    int x23c;
};

void gc_ctx_mc_a(gc_ctx *c, int a, int b, int d, int e, int f) __asm__("gc_ctx_mc_a");
void gc_ctx_mc_b(gc_ctx *c, int a, int b, int d, int e, int f) __asm__("gc_ctx_mc_b");
__asm__(".set gc_ctx_mc_a, 0x081e2fe0\n"
        ".set gc_ctx_mc_b, 0x081e3320");

void gc_ctx_mc(gc_ctx *c, int a, int b, int d, int e, int f) __asm__("FUN_081e29a0");

void gc_ctx_mc(gc_ctx *c, int a, int b, int d, int e, int f)
{
    if (c->x23c)
        gc_ctx_mc_a(c, a, b, d, e, f);
    else
        gc_ctx_mc_b(c, a, b, d, e, f);
}
