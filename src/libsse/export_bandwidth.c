typedef enum {
    MODE_OFF, MODE_ONE, MODE_TWO
} Mode;

typedef struct {
    char p[20];
    unsigned short h20;
    char p1[10];
    Mode f32;
    char p2[172];
    float f208, f212;
    char p3[8];
    unsigned short h224, h226;
} S;

typedef struct {
    int f0;
    short h4;
    int f8, f12, f16, f20;
    short h24, h26, h28, h30, h32, h34, h36;
    float f40, f44, f48, f52, f56, f60, f64, f68;
} O;

int export_bandwidth(const S *s, O *o)
{
    int ret = 0;

    if (s == 0 || o == 0)
        ret = 0x101;
    else {
        const int r = s->h20;

        if (r == 11025 || r == 16000 || r == 22050) {
            o->f0 = r;
            o->h4 = (short)(s->f212 + 0.5f);
            o->f8 = (int)(s->f208 * 1000.0f);
            o->f12 = s->f32 == 1;
            o->f16 = s->h226;
            o->f20 = s->h224;
            o->h24 = 0xb54;
            o->h26 = 0xd48;
            o->h28 = r >> 1;
            o->h28 = o->h28 > 8000 ? 8000 : o->h28;
            o->h34 = 12;
            o->h36 = 6;
            if (r == 11025)
                o->h30 = 1000;
            else
                o->h30 = 3000;
            if (s->f32 == 2) {
                o->h24 = 3000;
                o->h26 = 0x1586;
                o->h28 = 8000;
                o->h34 = 100;
                o->h36 = 10;
                o->h30 = 3000;
            }
            o->h32 = 0;
            o->f40 = 1.0f;
            o->f44 = 0.1f;
            o->f56 = 14.0f;
            o->f52 = 0.092f;
            o->f48 = 1.85f;
            o->f64 = 3.7f;
            o->f68 = 0.19f;
            o->f60 = 1.67f;
        } else
            ret = 0x111;
    }
    return ret;
}
