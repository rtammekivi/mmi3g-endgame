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

int gc_ctx_mb16_left_avail(gc_ctx *c, int blk) __asm__("FUN_081e2300");
int gc_ctx_mb16_top_avail(gc_ctx *c) __asm__("FUN_081e2440");
int gc_ctx_mode16_fix(gc_ctx *c, int mode) __asm__("FUN_081e2120");

int gc_ctx_mode16_fix(gc_ctx *c, int mode)
{
    if (mode == 0) {
        int a = gc_ctx_mb16_left_avail(c, 0) && gc_ctx_mb16_left_avail(c, 3);
        int b = gc_ctx_mb16_left_avail(c, 4) && gc_ctx_mb16_left_avail(c, 7);
        bool t = gc_ctx_mb16_top_avail(c);
        switch ((t << 2) | (a << 1) | b) {
        case 0:
            return 4;
        case 1:
            return 6;
        case 2:
            return 5;
        case 3:
            return 7;
        case 4:
            return 8;
        case 5:
            return 10;
        case 6:
            return 9;
        case 7:
            return 0;
        default:
            return 4;
        }
    }
    return mode;
}
