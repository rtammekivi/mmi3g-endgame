typedef struct {
    char p[32];
    int type, f36;
    short h40;
} PEntry;

extern const PEntry g_params[] __asm__("d_0003b2a0");
extern unsigned table_lookup(int i);
extern float level_exp(float);
extern void *StarRec_PAL_memset(void *, int, unsigned);
extern void fill_one(float *, int, float);
extern void clear_flags(void *);
extern void transform_copy();
extern void init_state(void *, short, short, short, int, int);

typedef struct {
    float f[11];
} Spec;

typedef struct {
    int f0, rate, scale, f12, f16;
    int f20, limit, f28, f32;
    int state;
    int f40, f44;
    void *f48;
    int f52;
    void *f56;
    int f60;
    void *f64;
    int f68;
    float *f72;
    int f76, f80, f84, f88, f92, f96, f100;
    int f104, f108, f112;
    char b116;
    char p1[91];
    char b208, b209;
} O;

#define CLAMP(x, l, h) ((x) < (l) ? (l) : (x) > (h) ? (h) : (x))

static inline int start_output(const short a, const short b, O *o)
{
    int ret = 0;

    if (o->state != 0)
        ret = 0x700;
    else {
        const int v = a * o->f0 / (o->scale * 1000);

        if (v < 0)
            ret = 0x10f;
        if (b < 0 || b >= o->limit)
            ret = 0x10f;
        if (ret == 0) {
            float *const spec = o->f72;

            o->f84 = v;
            o->f96 = 0;
            o->f88 = 0;
            o->f92 = 0;
            o->f100 = b;
            o->f44 = 0;
            o->f40 = o->f16 * 4;
            StarRec_PAL_memset(o->f56, 0, o->f16 * 8);
            StarRec_PAL_memset(o->f48, 0, o->f12 * 2);
            o->b116 = 0;
            o->b208 = 1;
            o->state = 1;
            o->f112 = 0;
            fill_one(spec, o->f16 + 1, 0.0f);
            spec[5] = 32000.0f;
            spec[10] = -32000.0f;
            transform_copy(o->f68, o->f16, spec, o->f64);
        }
    }
    return ret;
}

static inline int start_fade(
    const unsigned mode, const int shape, const int db, int len, const int freq, unsigned pct, O *const o)
{
    int ret = 0;
    int rise = o->rate;
    short level = 0x7fff;
    int fall = o->rate;
    const int state = o->state;

    if ((unsigned)mode > 1)
        ret = 0x10f;
    else if ((state != 0 && state != 2 && state != 3) || (state == 2 && mode != 1) || (state == 3 && mode != 0))
        ret = 0x700;
    else {
        if (db < -9031 || db > 0)
            ret = 0x10f;
        else {
            const float x = level_exp((float)db) * 32767.0f + 0.5f;
            const float y = CLAMP(x, 1.0f, 32767.0f);

            level = (int)y;
        }
        if (shape >= 3 && shape <= 6)
            if (len < 1 || len > 256)
                ret = 0x10f;
        if (freq < 1000 || freq > 300000)
            ret = 0x10f;
        else
            rise = (freq * o->rate + 500) / 1000;
        if (pct > 100)
            ret = 0x10f;
        else {
            if (pct == 0)
                pct = 100;
            fall = ((int)pct * o->rate + 50) / 100;
        }
        if (ret == 0) {
            switch (shape) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                break;
            case 7:
                len = (1075200 + (o->rate >> 1)) / o->rate;
                fall = (o->rate * 450 + 500) / 1000;
                break;
            default:
                ret = 0x10f;
            }
            if (ret == 0)
                switch (mode) {
                case 0:
                    init_state((char *)o + 164, shape, level, len, rise, fall);
                    if (o->state == 3)
                        o->state = 4;
                    else
                        o->state = 2;
                    o->b209 = 1;
                    break;
                case 1:
                    init_state((char *)o + 120, shape, level, len, rise, fall);
                    if (o->state == 2)
                        o->state = 4;
                    else
                        o->state = 3;
                    o->b208 = 1;
                    break;
                default:
                    ret = 0x10f;
                }
        }
    }
    return ret;
}

int set_rate_param(O *o, const int idx, int n, const void *const buf)
{
    int ret = 0;
    const int size = g_params[idx].h40;

    if (o == 0)
        ret = 0x102;
    else if (buf == 0)
        ret = 0x101;
    else if (n != size * table_lookup(g_params[idx].f36))
        ret = 0x10e;
    else
        switch (g_params[idx].type) {
        case 0x6801:
            clear_flags(o);
            break;
        case 0x6803: {
            const short *p = buf;

            ret = start_output(p[0], p[1], o);
            break;
        }
        case 0x6802: {
            const int *p = buf;

            ret = start_fade(p[0], p[1], p[2], p[3], p[4], p[5], o);
            break;
        }
        default:
            ret = 0x10b;
        }
    return ret;
}
