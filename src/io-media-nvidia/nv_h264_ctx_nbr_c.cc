/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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

int gc_ctx_ctop_avail(gc_ctx *c, int blk) __asm__("FUN_081e1ba0");

int gc_ctx_ctop_avail(gc_ctx *c, int blk)
{
    int n;
    gc_pa *a;
    gc_pb *b;

    if (blk > 1)
        return 1;
    a = &c->a;
    if (a->x234) {
        b = &c->b;
        n = b->mb->top + b->mb->dt;
        if (b->mb->dt == -1)
            n = b->cur - 1;
    } else {
        b = &c->b;
        n = b->mb->top;
    }
    if (n >= 0 && (a->x228 != 1 || (b->flags[n].flags & 0x100)))
        goto yes;
    return 0;
yes:
    return 1;
}
