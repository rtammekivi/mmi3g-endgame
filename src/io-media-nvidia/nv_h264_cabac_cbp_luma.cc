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
    char pad4f34[0x6c70 - 0x4efc - sizeof(ga_nb)];
    int mbaff;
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

int ga_bypass(ga_parser *p) __asm__("FUN_081db320");

int ga_cbp_luma_ctx(ga_parser *p, int blk, int *bits) __asm__("FUN_081d9b60");
int ga_cbp_chroma_ctx(ga_parser *p, int bin) __asm__("FUN_081d9de0");
int ga_bypass_bin2(ga_parser *p) __asm__("FUN_081d9f40");


int ga_cbp_luma_ctx(ga_parser *p, int blk, int *bits)
{
    ga_ctx *c = &p->c;
    int x = blk & 1;
    int y = (blk >> 1) & 1;
    int mbA, blkA, mbB, blkB;
    if (c->mbaff) {
        int s;
        if (!x) {
            int top = c->nb.top;
            int v = (top & 1) << 2 | y * 2;
            int a = c->nb.a;
            v >>= c->nb.mbs[a].field - c->nb.mbs[top].field + 1;
            mbA = a | ((v >> 1) & 1);
            s = v & 1;
        } else {
            mbA = c->nb.top;
            s = y;
        }
        blkA = s * 2 | (x ^ 1);
        if (!y) {
            int top = c->nb.top;
            int ft = c->nb.mbs[top].field;
            if (~ft & top & 1)
                mbB = top & ~1;
            else
                mbB = c->nb.b | ((ft & c->nb.mbs[c->nb.b].field & ~top) ^ 1);
        } else {
            mbB = c->nb.top;
        }
        blkB = blk ^ 2;
    } else {
        mbA = !x ? c->nb.a : c->nb.top;
        blkA = blk ^ 1;
        mbB = !y ? c->nb.b : c->nb.top;
        blkB = blk ^ 2;
    }
    int a, b;
    if (mbA != c->nb.top) {
        if (mbA < 0 || c->infos[c->nb.mbs[mbA].blk].type == 25 || (!(c->blks[c->nb.mbs[mbA].blk].flags & 8) && ((c->nb.mbs[mbA].cbp >> blkA) & 1)))
            a = 0;
        else
            a = 1;
    } else
        a = !bits[blkA];
    if (mbB != c->nb.top) {
        if (mbB < 0 || c->infos[c->nb.mbs[mbB].blk].type == 25 || (!(c->blks[c->nb.mbs[mbB].blk].flags & 8) && ((c->nb.mbs[mbB].cbp >> blkB) & 1)))
            b = 0;
        else
            b = 1;
    } else
        b = !bits[blkB];
    return a + b * 2;
}

