typedef struct {
    float f0, f4;
    int f8;
} E;

typedef struct {
    char p[12];
    float f12, f16, f20, f24, f28, f32;
    char p1[4];
    float f40, f44, f48;
    char p2[28];
    float f80;
    short h84;
    short h86;
    char p3[84];
    E e[15];
    short n, h354;
    int f356;
} O;

int reset_table(O *o, const void *cfg)
{
    int ret = 0;
    short i, n;

    if (o == 0 || cfg == 0)
        ret = 0x102;
    else {
        for (n = o->n, i = 0; i < n; i++) {
            o->e[i].f0 = 0.0f;
            o->e[i].f8 = 0;
            o->e[i].f4 = -1.0f;
        }
        o->h354 = 0;
        o->f356 = 0;
        o->h84 = 0;
        o->f80 = 3000.0f;
        o->f32 = 0.0f;
        o->f16 = 0.0f;
        o->f24 = 0.0f;
        o->f28 = -1.0f;
        o->f12 = -1.0f;
        o->f20 = -1.0f;
    }
    return ret;
}
