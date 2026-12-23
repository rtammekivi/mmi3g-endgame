typedef struct {
    char p[32];
    int type, f36;
    short h40;
} PEntry;

extern const PEntry g_params[] __asm__("d_0003b2a0");
extern const float g_cos[] __asm__("d_0003d530");
extern unsigned table_lookup(int i);
extern float level_exp(float);
extern void fill_one(float *, int, float);
extern void vec_log(const float *, float *, int);
extern void vec_exp(const float *, float *, int);
extern int set_group_param(void *, int, int, const void *);
extern void init_obj_b(void *);
extern int abs(int);

typedef struct {
    float f0;
    int f4, f8, f12;
    char p1[32];
    float *f48;
    char p2[12];
    float *f64;
    int f68;
    void *f72;
    int f76;
    float f80, f84, f88, f92;
    short h96;
} Channel;

#define CLAMP(x, h) ((x) < 0 ? 0 : (x) > (h) ? (h) : (x))
#define BYTE(i) ((float)((const signed char *)buf)[i] * 100.0f)
#define NEXT(f) \
    k = to; \
    to = (int)(f * scale); \
    if (to > o->f12) \
        to = o->f12;
#define EACH for (i = k; i < to; i++)

int set_channel_param(Channel *o, int idx, int n, const void *buf)
{
    int ret = 0;
    const int size = g_params[idx].h40;

    if (o == 0)
        ret = 0x102;
    else if (buf == 0)
        ret = 0x101;
    else if (n != size * table_lookup(g_params[idx].f36))
        ret = 0x10e;
    else if ((g_params[idx].type & 0xfc00) == 0x4800)
        ret = set_group_param(o->f72, idx, n, buf);
    else
        switch (g_params[idx].type) {
        case 0x1000: {
            const float x = (float)*(const int *)buf * 0.01f;

            if (x >= 0.1f && x <= 100.0f)
                o->f80 = x;
            else
                ret = 0x10f;
            break;
        }
        case 0x1009: {
            const float x = (float)*(const short *)buf;

            if (x >= -2000.0f && x <= 4000.0f)
                o->f80 = level_exp(x);
            else
                ret = 0x10f;
            break;
        }
        case 0x1004: {
            const float x = (float)*(const signed char *)buf * 100.0f;

            o->f80 *= level_exp(x);
            break;
        }
        case 0x1003: {
            const int v = *(const unsigned short *)buf;

            if (v < 1 || v > 32767)
                ret = 0x10f;
            else
                o->f92 = (float)v;
            break;
        }
        case 0x43:
            o->f68 = *(const int *)buf == 2;
            break;
        case 0x1007: {
            const short width = (int)(o->f0 * (float)o->f8 * 0.5f + 0.5f);
            const short *const p = buf;
            float *const gain = o->f48;
            int i, zeros = 0;

            fill_one(gain, o->f12, 0.0f);
            for (i = 0; i < 5 && ret == 0; i++) {
                const short freq = p[i * 3], bw = p[i * 3 + 1], level = p[i * 3 + 2];

                if (bw > 0 && level != 0) {
                    if (freq > -bw && freq < width + bw && bw > 149 && (level >= -1200 && level <= 1200)) {
                        int k;
                        const int last = o->f12 - 1;
                        const short half = width / 2;
                        int lo = ((freq - bw) * last + half) / width - 1;
                        int hi = ((freq + bw) * last + half) / width + 1;

                        lo = CLAMP(lo, last);
                        hi = CLAMP(hi, last);
                        for (k = lo; k <= hi; k++) {
                            const int d = (k * width + last / 2) / last - freq;
                            const unsigned at = (abs(d) * 256 + (short)(bw / 2)) / bw;

                            if (at <= 256)
                                gain[k] += (float)level * (g_cos[at] + 1.0f) * 0.5f;
                        }
                    } else {
                        ret = 0x10f;
                        i = 5;
                    }
                } else
                    zeros++;
            }
            if (ret == 0 && i > 0) {
                const int last = o->f12 - 1;
                int k;

                for (k = 0; k <= last; k++)
                    if (gain[k] < -1200.0f || gain[k] > 1200.0f) {
                        ret = 0x10f;
                        k = last + 1;
                    }
            }
            if (ret == 0 && i > 0) {
                if (zeros != i) {
                    vec_exp(gain, o->f64, o->f12);
                    o->f68 = 1;
                } else {
                    fill_one(o->f64, o->f12, 1.0f);
                    o->f68 = 0;
                }
            }
            break;
        }
        case 0x1005: {
            const float a = BYTE(0), b = BYTE(3), c = BYTE(6);

            if (a != 0.0f || b != 0.0f || c != 0.0f) {
                const float scale = 1.0f / o->f0;
                const float f1 = BYTE(1), f2 = BYTE(2), f3 = BYTE(4), f4 = BYTE(5);
                float *const g = o->f64;
                int k, to, i;
                float x, step;

                vec_log(g, g, o->f12);
                to = (int)(f1 * scale);
                if (to > o->f12)
                    to = o->f12;
                for (i = 0; i < to; i++)
                    g[i] = g[i] * 2.0f + a;
                NEXT(f2)
                if (k != to) {
                    step = (b - a) / (float)(to - k);
                    x = a;
                    EACH {
                        g[i] = g[i] * 2.0f + x;
                        x += step;
                    }
                }
                NEXT(f3)
                EACH
                    g[i] = g[i] * 2.0f + b;
                NEXT(f4)
                if (k != to) {
                    step = (c - b) / (float)(to - k);
                    x = b;
                    EACH {
                        g[i] = g[i] * 2.0f + x;
                        x += step;
                    }
                }
                k = to;
                to = o->f12;
                EACH
                    g[i] = g[i] * 2.0f + c;
                vec_exp(g, g, o->f12);
                o->f68 = 1;
            } else {
                fill_one(o->f64, o->f12, 1.0f);
                o->f68 = 0;
            }
            break;
        }
        case 0x19:
            if (*(const int *)buf == 2)
                init_obj_b(o->f72);
            break;
        case 0x1001:
            ret = 0x102;
            if (o->f72 != 0)
                ret = set_group_param(o->f72, idx, n, buf);
            break;
        default:
            ret = 0x10b;
        }
    return ret;
}
