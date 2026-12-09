typedef struct {
    char pad[20];
    short f20;
    short f22;
    char pad2[164];
    int f188;
    int f192;
    int f196;
    char pad3[4];
    int f204;
    char pad4[14];
    short f222;
    short f224;
} Src;

typedef struct {
    short s0;
    short s2;
    short s4;
    short s6;
    int f8;
    int f12;
    int f16;
    short f20;
    int f24;
    int f28;
} Dst;

int export_state(Src *a, Dst *b, int mode)
{
    int ret = 0;

    if (a == 0 || b == 0)
        ret = 0x101;
    else {
        b->s2 = a->f22;
        b->s0 = a->f20;
        b->s4 = a->f222;
        b->s6 = a->f224;
        b->f12 = mode == 1 ? a->f188 : a->f192;
        b->f16 = a->f196;
        b->f20 = 32000;
        b->f24 = 0;
        b->f28 = 0;
        b->f8 = a->f204;
    }
    return ret;
}
