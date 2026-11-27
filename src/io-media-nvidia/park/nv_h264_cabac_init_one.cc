/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ga_mb {
    int x0;
    int type;
    int blk;
    int field;
    char pad16[40 - 16];
    int i16;
    int cbp;
    int dqp;
    char pad52[80 - 52];
    int ref[2][4];
};

struct ga_blk {
    unsigned short flags;
    char pad[8];
};

struct ga_info {
    int x0;
    short type;
    short x6;
    unsigned char sub[4];
    char pad[452 - 12];
};

struct ga_nb {
    ga_mb *cur;
    char pad4[20 - 4];
    ga_mb *mbs;
    char pad24[36 - 24];
    int top;
    int a;
    int b;
    int left;
    int up;
};

struct ga_ctx {
    char pad0[64];
    int x64;
    ga_blk *blks;
    int x72;
    ga_info *infos;
    ga_info *info;
    char pad84[0x4b38 - 84];
    unsigned char st[460][2];
    int range;
    int value;
    char pad4ed8[0x4efc - 0x4ed8];
    ga_nb nb;
};

struct ga_bits {
    unsigned char *data;
    int x4;
    unsigned int pos;
};

struct ga_parser {
    char pad0[68];
    ga_ctx c;
    char padc[0x7e0c - 68 - sizeof(ga_ctx)];
    ga_bits bs;
};

void ga_init_one(ga_parser *p, int ctx, int m, int n, int qp) __asm__("FUN_081d98e0");

static inline int ga_clip(int lo, int hi, int v)
{
    return v < lo ? lo : v > hi ? hi : v;
}

static inline int ga_clip2(int lo, int hi, int v)
{
    int r = lo;
    if (v >= lo) {
        r = v;
        if (v > hi)
            r = hi;
    }
    return r;
}

static inline int ga_clip3(int lo, int hi, int v)
{
    int r;
    if (v >= lo) {
        r = v;
        if (v > hi)
            r = hi;
    } else {
        r = lo;
    }
    return r;
}

static inline int ga_clip4(int lo, int hi, int v)
{
    return v >= lo ? (v > hi ? hi : v) : lo;
}

void ga_init_one(ga_parser *p, int ctx, int m, int n, int qp)
{
    int q = ga_clip2(0, 51, qp);
    int pre = ga_clip2(1, 126, ((m * q) >> 4) + n);
    ga_ctx *c = &p->c;
    if (pre <= 63) {
        unsigned char *s = c->st[ctx];
        s[0] = 63 - pre;
        s[1] = 0;
    } else {
        unsigned char *s = c->st[ctx];
        s[0] = pre - 64;
        s[1] = 1;
    }
}
