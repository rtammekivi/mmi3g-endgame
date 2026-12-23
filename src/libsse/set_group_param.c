typedef struct {
    char p[32];
    int type, f36;
    short h40;
} PEntry;

extern const PEntry g_params[] __asm__("d_0003b2a0");
extern unsigned table_lookup(int i);
extern float level_log(float);
extern float level_exp(float);
extern short float_to_short(float);
extern int float_to_int(float);

typedef struct {
    float f0, f4, f8, f12;
    int f16;
    char p[24];
    float f44, f48, f52, f56, f60, f64, f68;
    char p1[12];
    float f84, f88;
} O;

int set_group_param(O *o, const int idx, int n, const void *buf)
{
    int ret = 0;
    const int size = g_params[idx].h40;

    if (o == 0)
        ret = 0x102;
    else if (buf == 0)
        ret = 0x101;
    else if (n != size * table_lookup(g_params[idx].f36))
        ret = 0x10e;
    else {
        const short *p = buf;

        switch (g_params[idx].type) {
        case 0x1001: {
            const float x = level_log((float)*(const int *)buf * 0.01f) * 0.02f;

            if (x < o->f68 || x > o->f56)
                ret = 0x10f;
            else
                o->f60 = x;
            break;
        }
        case 0x4800: {
            const float x = (float)*p * 0.01f;

            if (x < o->f68 || x > o->f56)
                ret = 0x10f;
            else
                o->f60 = x;
            break;
        }
        case 0x4801:
            if (p[0] <= p[1] && p[1] <= p[2] && p[0] >= -2000 && p[2] <= 4000) {
                o->f68 = (float)p[0] * 0.01f;
                o->f64 = (float)p[1] * 0.01f;
                o->f56 = (float)p[2] * 0.01f;
                if (o->f16 == 1)
                    o->f60 = o->f64;
                if (o->f60 < o->f68)
                    o->f60 = o->f68;
                if (o->f60 > o->f56)
                    o->f60 = o->f56;
            } else
                ret = 0x10f;
            break;
        case 0x4802:
            if (p[0] <= p[1] && p[0] >= -4000 && p[1] <= 2000) {
                o->f0 = level_exp((float)p[1]) * 32767.0f;
                o->f4 = level_exp((float)p[0]) * 32767.0f;
                o->f8 = o->f0;
                o->f12 = o->f4;
            } else
                ret = 0x10f;
            break;
        case 0x4803:
            if (p[0] >= 10 && p[1] >= 10 && p[0] <= 10000 && p[1] <= 10000) {
                o->f84 = o->f48 / (float)p[0] * 100000.0f;
                o->f88 = o->f52 / (float)p[1] * 100000.0f;
            } else
                ret = 0x10f;
            break;
        case 0x4804: {
            const float x = (float)*p;

            if (x >= -2000.0f && x <= 2000.0f)
                o->f44 = x * 0.01f;
            else
                ret = 0x10f;
            break;
        }
        default:
            ret = 0x10b;
        }
    }
    return ret;
}
