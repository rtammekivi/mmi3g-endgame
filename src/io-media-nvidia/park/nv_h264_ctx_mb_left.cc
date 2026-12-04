/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-gcse */
struct gc_mbf {
    unsigned short flags;
    char pad[8];
};

struct gc_mbi {
    char x0[6];
    signed char intra;
    char x7[5];
    signed char dt;
    char x13;
    signed char dtr;
    char x15[44 - 15];
    short left;
    short top;
    short topr;
    short x50;
    unsigned char *x52;
    char pad56[0x1c4 - 56];
};

struct gc_pa {
    char pad0[28];
    int w;
    int h;
    int x220;
    int x224;
    int x228;
    int x22c;
    int x230;
    int x234;
    int x238;
};

struct gc_pb {
    int x23c;
    int cur;
    gc_mbf *flags;
    gc_mbf *flag;
    gc_mbi *mbs;
    gc_mbi *mb;
};

struct gc_ctx {
    char pad0[0x1fc];
    gc_pa a;
    gc_pb b;
};

int gc_ctx_mode_fix(gc_ctx *c, int mode) __asm__("FUN_081e1f00");
int gc_ctx_mb_left_avail(gc_ctx *c) __asm__("FUN_081e1f80");
int gc_ctx_mb_top_avail(gc_ctx *c) __asm__("FUN_081e2080");

int gc_ctx_mode_fix(gc_ctx *c, int mode)
{
    if (mode == 2) {
        int l = gc_ctx_mb_left_avail(c);
        int t = gc_ctx_mb_top_avail(c);
        if (l && t)
            return 2;
        if (l)
            return 5;
        if (t)
            return 6;
        return 4;
    }
    return mode;
}

int gc_ctx_mb_left_avail(gc_ctx *c)
{
    gc_pb *b = &c->b;
    gc_mbi *mb = b->mb;
    int n = mb->left;
    if (n < 0)
        return 0;
    gc_pa *a = &c->a;
    if (a->x228 != 1) {
    yes:
        return 1;
    }
    int m;
    if (a->x234) {
        if (!(b->flags[mb->x52[0] + n].flags & 0x100))
            return 0;
        int ni = !b->mbs[n].intra;
        m = n + 1;
        if (mb->intra && !((b->cur & 1) | ni))
            m = n;
        if (!b->mb->intra && (~b->cur & 1 & ni))
            m = b->mb->left;
    } else {
        m = n;
    }
    if (b->flags[m].flags & 0x100)
        goto yes;
    return 0;
}
