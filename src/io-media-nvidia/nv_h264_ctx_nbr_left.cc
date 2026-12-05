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

extern const int gc_nb_left_in[] __asm__("gc_nb_left_in");
extern const int gc_nb_left_off[] __asm__("gc_nb_left_off");
__asm__(".set gc_nb_left_in, 0x08379464\n"
        ".set gc_nb_left_off, 0x083794e4");

int gc_ctx_left_avail(gc_ctx *c, int blk) __asm__("FUN_081e14a0");

int gc_ctx_left_avail(gc_ctx *c, int blk)
{
    if (!gc_nb_left_in[blk])
        return 1;
    int n = c->b.mb->left;
    if (n < 0)
        return 0;
    if (c->a.x228 != 1) {
    yes:
        return 1;
    }
    if (c->a.x234) {
        if (!(c->b.flags[c->b.mb->x52[gc_nb_left_off[blk]] + n].flags & 0x100))
            return 0;
        if (c->b.mb->intra || !c->b.mbs[n].intra)
            goto yes;
        int m = n + 1;
        if (c->b.flags[m].flags & 0x100)
            goto yes;
    } else {
        if (c->b.flags[n].flags & 0x100)
            goto yes;
        return 0;
    }
    return 0;
}
