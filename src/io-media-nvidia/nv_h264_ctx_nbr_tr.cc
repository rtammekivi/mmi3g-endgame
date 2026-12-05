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

extern const int gc_nb_tr_in[] __asm__("gc_nb_tr_in");
extern const int gc_nb_tr_none[] __asm__("gc_nb_tr_none");
__asm__(".set gc_nb_tr_in, 0x08379524\n"
        ".set gc_nb_tr_none, 0x08379564");

int gc_ctx_top_avail(gc_ctx *c, int blk) __asm__("FUN_081e1580");
int gc_ctx_tr_avail(gc_ctx *c, int blk) __asm__("FUN_081e1620");

int gc_ctx_tr_avail(gc_ctx *c, int blk)
{
    int n;
    gc_pa *a;
    gc_pb *b;

    if (gc_nb_tr_in[blk])
        return 1;
    if (gc_nb_tr_none[blk])
        return 0;
    if (__builtin_expect(blk <= 4, 1))
        return gc_ctx_top_avail(c, blk);
    a = &c->a;
    if (a->x234) {
        b = &c->b;
        n = b->mb->topr + b->mb->dtr;
        if (b->mb->dtr == -1)
            n = -1;
        if (n >= 0 && (a->x228 != 1 || (b->flags[n].flags & 0x100)))
            return 1;
        return 0;
    }
    gc_pb *b2 = &c->b;
    int m = b2->mb->topr;
    if (m >= 0 && (a->x228 != 1 || (b2->flags[m].flags & 0x100)))
        return 1;
    return 0;
}
