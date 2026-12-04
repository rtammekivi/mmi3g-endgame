/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-crossjumping */
struct gc_ctx {
    char pad0[0x23c];
    int x23c;
};

void gc_ctx_mc_a(gc_ctx *c, int a, int b, int d, int e, int f) __asm__("gc_ctx_mc_a");
void gc_ctx_mc_b(gc_ctx *c, int a, int b, int d, int e, int f) __asm__("gc_ctx_mc_b");
__asm__(".set gc_ctx_mc_a, 0x081e2fe0\n"
        ".set gc_ctx_mc_b, 0x081e3320");

struct gc_mv {
    int x;
    int y;
};

struct gc_nb {
    int ref;
    int a;
    int b;
    gc_mv mv;
    int c;
};

int gc_ctx_nb_a(gc_ctx *c, int a, int b, int d, int e, int *ref, int *pa, int *pb, gc_mv *mv, int *pc) __asm__("gc_ctx_nb_a");
void gc_ctx_nb_b(gc_ctx *c, int a, int b, int d, int e, int *ref, int *pa, int *pb, gc_mv *mv, int *pc) __asm__("gc_ctx_nb_b");
void gc_ctx_pred_mv(gc_ctx *c, int a, int b, int d, int e, int f, int *mv) __asm__("gc_ctx_pred_mv");
__asm__(".set gc_ctx_nb_a, 0x081e5380\n"
        ".set gc_ctx_nb_b, 0x081e54c0\n"
        ".set gc_ctx_pred_mv, 0x081e37c0");

void gc_ctx_skip_mv(gc_ctx *c, int *mv, int *ref) __asm__("FUN_081e2880");
void gc_ctx_skip_mv(gc_ctx *c, int *mv, int *ref)
{
    gc_nb a;
    gc_nb b;

    gc_ctx_nb_a(c, 0, 0, -1, 0, &a.ref, &a.a, &a.b, &a.mv, &a.c);
    if (a.ref < 0 || (!a.c && !a.mv.x && !a.mv.y)) {
        mv[0] = 0;
        mv[1] = 0;
        *ref = 0;
        return;
    }
    gc_ctx_nb_b(c, 0, 0, -1, 0, &b.ref, &b.a, &b.b, &b.mv, &b.c);
    if (b.ref < 0 || (!b.c && !b.mv.x && !b.mv.y)) {
        mv[0] = 0;
        mv[1] = 0;
        *ref = 0;
        return;
    }
    gc_ctx_pred_mv(c, 0, 0, -1, 0, 0, mv);
    *ref = 0;
}
