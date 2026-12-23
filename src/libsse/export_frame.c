typedef enum {
    MODE_OFF, MODE_ONE, MODE_TWO
} Mode;

typedef struct {
    char p[20];
    short h20, h22;
    char p1[8];
    Mode f32;
    char p2[148];
    int f184;
    char p3[16];
    int f204;
    float f208, f212;
    char p4[6];
    unsigned short h222, h224, h226;
    char p5[14];
    short h242;
} S;

typedef struct {
    int f0;
    short h4, h6, h8, h10, h12, h14, h16, h18, h20;
    int f24, f28;
    short h32, h34, h36, h38, h40, h42, h44, h46, h48;
    int f52, f56, f60;
} O;

int export_frame(const S *const s, O *o)
{
    int ret = 0;

    if (s == 0 || o == 0)
        ret = 0x101;
    else {
        o->h6 = s->h20;
        o->h12 = s->h22;
        o->h14 = s->h222;
        o->h8 = s->h226;
        o->h10 = s->h224;
        o->f24 = s->f204;
        o->h16 = 256;
        o->h18 = 2 * (unsigned short)o->h8 - 2;
        o->f28 = s->f184;
        o->f0 = (int)(s->f208 * 1000.0f);
        o->h4 = (int)(s->f212 + 0.5f);
        o->h20 = s->h242;
        if (s->f32 == 2) {
            o->h32 = 1230;
            o->h34 = 4450;
            o->h36 = 1230;
            o->h38 = 9200;
        } else {
            o->h32 = 3072;
            o->h34 = 5000;
            o->h36 = 3072;
            o->h38 = 9000;
        }
        o->h40 = 205;
        o->h42 = 102;
        o->h44 = 7;
        o->h46 = 3000;
        o->h48 = -82;
        o->f52 = 1506;
        o->f56 = 1620;
        o->f60 = 2007;
    }
    return ret;
}
