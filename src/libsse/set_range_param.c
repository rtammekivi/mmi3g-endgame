typedef struct {
    char p[32];
    int type, f36;
    short h40;
} PEntry;

extern PEntry g_params[] __asm__("d_0003b2a0");
extern unsigned table_lookup(int i);

typedef struct {
    char p[444];

    struct {
        int n, f4, f8, f12, f16, f20;
    } b;

    unsigned short h468;
    char p1[30];
    float f500, f504, f508, f512;
    short h516;
} H0;

typedef union {
    H0 h;

    struct {
        char p[52];
        float f52;
    } l;
} H;

extern int float_to_short(float);
extern float level_exp(float);

int set_range_param(H *o, const int idx, const int n, const short *const buf)
{
    int ret = 0;
    const PEntry *const e = &g_params[idx];
    const int size = e->h40;

    if (o == 0)
        ret = 0x102;
    else if (buf == 0)
        ret = 0x101;
    else if (n != size * table_lookup(e->f36))
        ret = 0x10e;
    else
        switch (e->type) {
        case 0x1801:
            if (buf[0] >= 0 && buf[0] <= buf[1] && (float)buf[1] <= (float)(o->h.b.n - 1) * o->h.f512) {
                o->h.b.f16 = float_to_short((float)buf[0] / o->h.f512);
                o->h.b.f20 = float_to_short((float)buf[1] / o->h.f512);
                if (o->h.b.f16 >= o->h.b.n)
                    o->h.b.f16 = o->h.b.n - 1;
                if (o->h.b.f20 >= o->h.b.n)
                    o->h.b.f20 = o->h.b.n - 1;
            } else
                ret = 0x10f;
            break;
        case 0x1802: {
            const short v = *buf;

            if (v >= -4000 && v <= 6000)
                o->l.f52 = level_exp((float)v);
            else
                ret = 0x10f;
            break;
        }
        default:
            ret = 0x10b;
        }
    return ret;
}
