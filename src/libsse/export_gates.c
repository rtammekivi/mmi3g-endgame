typedef enum {
    MODE_OFF, MODE_ONE, MODE_TWO
} Mode;

typedef struct {
    char p[32];
    Mode f32;
    char p1[172];
    float f208, f212;
    char p2[10];
    unsigned short h226;
} S;

typedef struct {
    int f0;
    float f4, f8;
    int f12, f16, f20, f24, f28;
    short h32, h34, h36, h38;
    int f40, f44;
    short h48, h50;
    int f52, f56, f60, f64, f68, f72;
    short h76, h78, h80, h82, h84, h86, h88;
} O;

int export_gates(const S *const s, O *o)
{
    int ret = 0;

    if (s == 0 || o == 0)
        ret = 0x101;
    else {
        o->f0 = s->h226;
        o->f4 = s->f212;
        o->f8 = s->f208;
        o->f24 = 300;
        o->f16 = 519;
        o->f28 = 150;
        o->f20 = 116;
        o->h32 = -39;
        o->h34 = 121;
        if (s->f32 == 2)
            o->h36 = 1;
        else
            o->h36 = 0;
        o->f40 = 0x800;
        o->f44 = 0x1800;
        o->h48 = -152;
        o->f52 = 0x1800;
        o->f56 = 0x3cc8;
        if (s->f32 == 2) {
            o->f60 = 0xb71b0;
            o->f64 = 50000;
        } else {
            o->f60 = 0x61a80;
            o->f64 = 0x3d090;
        }
        o->f68 = 1500;
        o->f72 = 500;
        o->h76 = -233;
        o->h78 = -196;
        if (s->f32 == 2)
            o->h80 = 0;
        else
            o->h80 = 0;
        o->h82 = 640;
        o->h84 = 1200;
        o->h86 = 128;
        o->h88 = 900;
    }
    return ret;
}
