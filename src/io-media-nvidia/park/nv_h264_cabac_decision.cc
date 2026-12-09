/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-gcse */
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

extern const unsigned char ga_lps[64][8] __asm__("ga_lps");
__asm__(".set ga_lps, 0x082bad2c");

int ga_decision(ga_parser *p, int ctx) __asm__("FUN_081d99c0");

int ga_decision(ga_parser *p, int ctx)
{
    ga_ctx *c = &p->c;
    unsigned char *s = c->st[ctx];
    int range = c->range;
    int state = s[0];
    int bit = s[1];
    int value = c->value;
    const unsigned char *row = ga_lps[state];
    int lps = row[(range >> 15) - 4] << 9;
    range -= lps;
    if (value < range) {
        s[0] = row[5];
        if (range <= 0x1ffff) {
            if (!((value & 0x1ff) == 0x100)) {
                c->value = value * 2;
                c->range = range * 2;
            } else {
                range *= 2;
                p->bs.pos += 8;
                value += p->bs.data[p->bs.pos >> 3] * 2 - 255;
                c->range = range;
                c->value = value * 2;
                __asm__ volatile ("" : : "r" (value));
            }
        } else {
            c->range = range;
        }
    } else {
        s[0] = row[4];
        bit ^= 1;
        if (state == 0)
            s[1] = bit;
        value -= range;
        range = lps;
        do {
            if (__builtin_expect(!!((value & 0x1ff) == 0x100), 0)) {
                value += p->bs.data[p->bs.pos >> 3] * 2 - 255;
                p->bs.pos += 8;
            }
            value *= 2;
            range *= 2;
            __asm__ volatile ("" : : "r" (value));
        } while (range <= 0x1ffff);
        { register __typeof__(c) c_h __asm__("r4") = c;
        c_h->value = value;
        }
        c->range = range;
    }
    return bit;
}
