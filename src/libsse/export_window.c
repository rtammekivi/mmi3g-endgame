typedef enum {
    MODE_OFF, MODE_ONE, MODE_TWO
} Mode;

typedef enum {
    KIND_NONE, KIND_ONE
} Kind;

extern double sqrt(double);
typedef struct {
    char p0[28];
    float f28;
} Q;

typedef struct {
    char p0[156];
    Mode f156;
    Kind f160;
    char p1[20];
    Q *f184, *f188;
    int f192, f196, f200, f204;
    float f208;
    int f212;
    unsigned short h216, h218, h220, h222, h224;
} S;

typedef struct {
    unsigned short h0, h2, h4, h6;
    int f8;
    float f12, f16;
    Kind f20;
    int f24;
    Q *f28;
    int f32;
    int f36, f40, f44, f48, f52, f56;
} O;

int export_window(const S *const s, O *const o)
{
    int ret = 0;
    int ch;

    if (s == 0 || o == 0)
        ret = 0x101;
    else {
        o->f36 = 1;
        ch = s->h220;
        o->f20 = s->f160;
        o->f44 = 1;
        o->f40 = 0x7fff;
        o->f48 = 100;
        o->f52 = 100;
        o->h0 = s->h218;
        o->h2 = s->h216;
        o->h6 = (s->h224 - 1) / ch + 1;
        o->h4 = s->h222 / (unsigned)ch;
        o->f28 = s->f184;
        o->f32 = s->f200;
        o->f8 = s->f204;
        o->f12 = s->f208;
        o->f24 = s->f156 == 2;
        if (s->f184 != 0 && s->f188 != 0) {
            const float a = s->f184->f28;
            const float b = s->f188->f28;
            float g = 1.0f;

            if (ch != 1)
                g = (float)sqrt((double)ch);
            o->f16 = (float)(2 * o->h0) / (a * b * g * (float)o->h4);
        } else
            ret = 0x116;
        o->f56 = 0;
    }
    return ret;
}
