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

extern const signed char ga_tab0[2][11] __asm__("ga_tab0");
extern const signed char ga_tab11[3][2][13] __asm__("ga_tab11");
extern const signed char ga_tab24[3][2][16] __asm__("ga_tab24");
extern const signed char ga_tab40[3][2][14] __asm__("ga_tab40");
extern const signed char ga_tab54[3][2][6] __asm__("ga_tab54");
extern const signed char ga_tab399[4][2][3] __asm__("ga_tab399");
extern const signed char ga_tab60[2][10] __asm__("ga_tab60");
extern const signed char ga_tab70[35][4][2] __asm__("ga_tab70");
extern const signed char ga_tab105[61][4][2] __asm__("ga_tab105");
extern const signed char ga_tab166[61][4][2] __asm__("ga_tab166");
extern const signed char ga_tab227[49][4][2] __asm__("ga_tab227");
extern const signed char ga_tab277[61][4][2] __asm__("ga_tab277");
extern const signed char ga_tab338[61][4][2] __asm__("ga_tab338");
extern const signed char ga_tab402[58][4][2] __asm__("ga_tab402");
extern const unsigned char ga_lps[64][8] __asm__("ga_lps");
__asm__(".set ga_tab0, 0x08378304");
__asm__(".set ga_tab11, 0x0837831a");
__asm__(".set ga_tab24, 0x08378368");
__asm__(".set ga_tab40, 0x083783c8");
__asm__(".set ga_tab54, 0x0837841c");
__asm__(".set ga_tab399, 0x08378440");
__asm__(".set ga_tab60, 0x08378458");
__asm__(".set ga_tab70, 0x0837846c");
__asm__(".set ga_tab105, 0x08378584");
__asm__(".set ga_tab166, 0x0837876c");
__asm__(".set ga_tab227, 0x08378954");
__asm__(".set ga_tab277, 0x08378adc");
__asm__(".set ga_tab338, 0x08378cc4");
__asm__(".set ga_tab402, 0x08378eac");
__asm__(".set ga_lps, 0x082bad2c");

int ga_is_inter(int t) __asm__("FUN_0824da40");
void ga_renorm(ga_parser *p) __asm__("FUN_081db260");

int ga_chroma_pred_ctx(ga_parser *p) __asm__("FUN_081d9400");
int ga_t8x8_ctx(ga_parser *p) __asm__("FUN_081d94e0");
void ga_slice_init(ga_parser *p, int is_i, int qp, int idc) __asm__("FUN_081d9560");
void ga_init_ctx(ga_parser *p, int is_i, int qp, int idc) __asm__("FUN_081d9580");
void ga_init_one(ga_parser *p, int ctx, int m, int n, int qp) __asm__("FUN_081d98e0");
void ga_reset_ctx(ga_parser *p) __asm__("FUN_081d9960");
int ga_decision(ga_parser *p, int ctx) __asm__("FUN_081d99c0");
int ga_terminate(ga_parser *p) __asm__("FUN_081d9b00");
unsigned int ga_u8(ga_bits *b) __asm__("FUN_081daf60");

int ga_chroma_pred_ctx(ga_parser *p)
{
    ga_ctx *c = &p->c;
    int a = (c->nb.left >= 0 && !ga_is_inter(c->infos[c->nb.mbs[c->nb.left].blk].type) &&
             c->infos[c->nb.mbs[c->nb.left].blk].type != 25 && c->nb.mbs[c->nb.left].i16) ? 1 : 0;
    int b = (c->nb.up >= 0 && !ga_is_inter(c->infos[c->nb.mbs[c->nb.up].blk].type) &&
             c->infos[c->nb.mbs[c->nb.up].blk].type != 25 && c->nb.mbs[c->nb.up].i16) ? 1 : 0;
    return a + b;
}

int ga_t8x8_ctx(ga_parser *p)
{
    ga_ctx *c = &p->c;
    int a = (c->nb.left >= 0 && (c->blks[c->nb.mbs[c->nb.left].blk].flags & 16)) ? 1 : 0;
    int b = (c->nb.up >= 0 && (c->blks[c->nb.mbs[c->nb.up].blk].flags & 16)) ? 1 : 0;
    return a + b;
}

void ga_slice_init(ga_parser *p, int is_i, int qp, int idc)
{
    ga_init_ctx(p, is_i, qp, idc);
    ga_reset_ctx(p);
}

void ga_init_ctx(ga_parser *p, int is_i, int qp, int idc)
{
    int sel = is_i ? 0 : idc + 1;
    int i;
    for (i = 0; i <= 10; i++)
        ga_init_one(p, i, ga_tab0[0][i], ga_tab0[1][i], qp);
    for (i = 11; i <= 23; i++)
        ga_init_one(p, i, ga_tab11[idc][0][i - 11], ga_tab11[idc][1][i - 11], qp);
    for (i = 24; i <= 39; i++)
        ga_init_one(p, i, ga_tab24[idc][0][i - 24], ga_tab24[idc][1][i - 24], qp);
    for (i = 40; i <= 53; i++)
        ga_init_one(p, i, ga_tab40[idc][0][i - 40], ga_tab40[idc][1][i - 40], qp);
    for (i = 54; i <= 59; i++)
        ga_init_one(p, i, ga_tab54[idc][0][i - 54], ga_tab54[idc][1][i - 54], qp);
    for (i = 60; i <= 69; i++)
        ga_init_one(p, i, ga_tab60[0][i - 60], ga_tab60[1][i - 60], qp);
    for (i = 70; i <= 104; i++)
        ga_init_one(p, i, ga_tab70[i - 70][sel][0], ga_tab70[i - 70][sel][1], qp);
    for (i = 105; i <= 165; i++)
        ga_init_one(p, i, ga_tab105[i - 105][sel][0], ga_tab105[i - 105][sel][1], qp);
    for (i = 166; i <= 226; i++)
        ga_init_one(p, i, ga_tab166[i - 166][sel][0], ga_tab166[i - 166][sel][1], qp);
    for (i = 227; i <= 275; i++)
        ga_init_one(p, i, ga_tab227[i - 227][sel][0], ga_tab227[i - 227][sel][1], qp);
    for (i = 277; i <= 337; i++)
        ga_init_one(p, i, ga_tab277[i - 277][sel][0], ga_tab277[i - 277][sel][1], qp);
    for (i = 338; i <= 398; i++)
        ga_init_one(p, i, ga_tab338[i - 338][sel][0], ga_tab338[i - 338][sel][1], qp);
    for (i = 399; i <= 401; i++)
        ga_init_one(p, i, ga_tab399[sel][0][i - 399], ga_tab399[sel][1][i - 399], qp);
    for (i = 402; i <= 459; i++)
        ga_init_one(p, i, ga_tab402[i - 402][sel][0], ga_tab402[i - 402][sel][1], qp);
}
