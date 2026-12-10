typedef struct {
    short s0, s2, s4, s6, s8;
    char pad10[2];
    int f12, f16, f20;
    float f24, f28;
    int f32, f36;
    short s40;
    short s42;
    short s44;
    short s46;
    short s48;
    short s50;
    short s52;
    short s54;
    short s56;
    short s58;
    short s60;
    short s62;
    short s64;
    short s66;
    short s68;
    short s70;
    short s72;
    short s74;
    short s76;
    short s78;
    short s80;
    short s82;
    short s84;
    short s86;
    short s88;
    short s90;
    short s92;
    short s94;
    int f96;
} RateOut;

typedef struct {
    char pad0[20];
    short s20, s22;
    char pad24[2];
    short s26;
    char pad28[4];
    int f32;
    char pad36[24];
    int f60;
    char pad64[8];
    int f72;
    char pad76[0xb8 - 76];
    int fb8;
    int fbc;
    char padc0[0xd0 - 0xc0];
    float fd0, fd4;
    char padd8[2];
    short sda;
    char paddc[4];
    short se0, se2;
} RateIn;

int export_rate_pair(RateIn *h, RateOut *o)
{
    int ret = 0;

    if (h == 0 || o == 0)
        ret = 0x101;
    else {
        int t, a, b;

        o->s0 = h->se2;
        o->s2 = h->se0;
        o->s4 = h->s22;
        o->s6 = h->sda;
        o->s8 = h->s26;
        t = h->f32 == 1;
        o->f20 = t;
        a = h->f72 != 1;
        b = h->f60 != 1;
        o->f16 = a;
        o->f12 = b;
        o->f24 = h->fd0;
        o->f28 = h->fd4;
        o->f36 = h->fbc;
        o->f32 = h->fb8;
        o->s40 = t == 0;
        o->s42 = -58;
        o->s44 = -58;
        o->s46 = -68;
        o->s48 = -99;
        o->s50 = -1046;
        o->s52 = 0;
        o->s54 = -1398;
        o->s56 = -75;
        o->s62 = 0x1af;
        o->s64 = 0x6bb;
        o->s58 = 0xfa0;
        o->s60 = 0xa2a;
        o->s66 = -141;
        o->s80 = 0;
        if (t) {
            o->s68 = -1046;
            o->s70 = 0;
            o->s72 = -1398;
            o->s74 = 0;
            o->s76 = h->s20;
        } else {
            o->s68 = -602;
            o->s70 = 0;
            o->s72 = -1398;
            o->s74 = 122;
            o->s76 = 0xbc7;
        }
        o->s78 = -1398;
        o->s82 = 1;
        o->s84 = 0;
        o->s86 = 0x12c;
        o->s88 = 0x384;
        o->s90 = 0x960;
        o->s92 = 0xbb8;
        o->s94 = 0x2710;
        o->f96 = 0;
    }
    return ret;
}
