typedef struct {
    char p[32];
    int type, f36;
    short h40;
} PEntry;

extern const PEntry g_params[] __asm__("d_0003b2a0");
extern unsigned table_lookup(int i);
extern float level_exp(float);
extern void fill_one(float *, float, int);
extern float level_curve(short, float);
extern int set_smoothing_param(void *, int, int, const void *);

typedef struct {
    int f0;
    unsigned f4;
    char p[8];
    float f16, f20, f24;
    int f28;
    float f32, f36, f40, f44, f48, f52, f56;
    int f60, f64;
    float f68, f72, f76, f80, f84, f88, f92, f96;
    unsigned f100;
    float f104, f108, f112;
    int f116;
    float f120, f124, f128, f132, f136, f140, f144;
    char p2[20];
    float *f168;
    char p3[36];
    signed char b208;
    char p4[7];
    void *f216;
} O;

#define CLAMP(x, l, h) ((x) >= (l) ? ((x) > (h) ? (h) : (x)) : (l))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

int set_reduction_param(O *o, const int idx, const int size, const void *const buf)
{
    int ret = 0;
    const int count = g_params[idx].h40;

    if (o == 0)
        ret = 0x102;
    else if (buf == 0)
        ret = 0x101;
    else if (size != count * table_lookup(g_params[idx].f36))
        ret = 0x10e;
    else if ((g_params[idx].type & 0xfc00) == 0x4000)
        ret = set_smoothing_param(o->f216, idx, size, buf);
    else {
        O *reduction = (O *)(void *)o;

        switch (g_params[idx].type) {
        case 0x3200: {
            const unsigned short *const p = buf;

            if (*p)
                reduction->f28 = 1;
            else {
                fill_one(reduction->f168, 1.0f, reduction->f0);
                reduction->f28 = 0;
            }
            break;
        }
        case 0x3000: {
            short v = *(const short *)buf;

            v = CLAMP(v, -2500, 0);
            if (*(const short *)buf != v)
                ret = 0x10f;
            else {
                reduction->f48 = level_exp((float)v);
                reduction->f52 = 0.0f;
                reduction->f56 = reduction->f48;
                reduction->f104 = level_exp((float)(v - 300));
                if (v > -2000)
                    reduction->f84 = reduction->f48;
                else
                    reduction->f84 = level_exp(-2000.0f);
                reduction->f88 = 0.0f;
                reduction->f92 = reduction->f84;
            }
            break;
        }
        case 0x300b: {
            const unsigned char v = *(const unsigned char *)buf;

            if (v != 0) {
                const float x = (float)v * reduction->f48 * 0.01f;

                reduction->f48 = x < 0.05628885f ? 0.05628885f : x > 1.0f ? 1.0f : x;
                reduction->f56 = reduction->f48;
            } else
                ret = 0x10f;
            break;
        }
        case 0x3003: {
            const short *p = buf;
            short a = p[0], b = p[1], c = p[2];

            if (b == 0)
                a = CLAMP(a, -2500, 0);
            else
                a = CLAMP(a, -2500, 2000);
            b = CLAMP(b, 0, 10000);
            c = CLAMP(c, -2500, 0);
            if (p[0] == a && p[1] == b && p[2] == c) {
                reduction->f48 = level_exp((float)p[0]);
                reduction->f52 = (float)p[1] * 7.6293954e-06f;
                reduction->f56 = level_exp((float)p[2]);
            } else
                ret = 0x10f;
            break;
        }
        case 0x3004: {
            const short *p = buf;
            short a = p[0], b = p[1], c = p[2];

            if (b == 0)
                a = CLAMP(a, -2500, 0);
            else
                a = CLAMP(a, -2500, 2000);
            b = CLAMP(b, 0, 10000);
            c = CLAMP(c, -2500, 0);
            if (p[0] == a && p[1] == b && p[2] == c) {
                reduction->f84 = level_exp((float)p[0]);
                reduction->f88 = (float)p[1] * 7.6293954e-06f;
                reduction->f92 = level_exp((float)p[2]);
            } else
                ret = 0x10f;
            break;
        }
        case 0x3005: {
            short a = *(const short *)buf;

            a = CLAMP(a, -4000, 0);
            if (*(const short *)buf == a)
                reduction->f104 = level_exp((float)*(const short *)buf);
            else
                ret = 0x10f;
            break;
        }
        case 0x3006: {
            const short *p = buf;
            short a = p[0], b = p[1];

            a = CLAMP(a, 0, 1024);
            b = CLAMP(b, 2000, (int)(o->f20 * ((float)o->f4 - 1.0f)));
            if (p[0] == a && p[1] == b) {
                reduction->f96 = (float)p[0] * reduction->f20 * 9.5367431640625e-07f;
                reduction->f100 = (unsigned)((float)p[1] / reduction->f20);
                reduction->f100 = MIN(reduction->f100, reduction->f0 - 1);
            } else
                ret = 0x10f;
            break;
        }
        case 0x3007: {
            short a = *(const short *)buf;

            a = CLAMP(a, -600, 0);
            if (*(const short *)buf == a)
                reduction->f80 = level_exp((float)*(const short *)buf);
            else
                ret = 0x10f;
            break;
        }
        case 0x3008: {
            const short *p = buf;
            const short a = CLAMP(p[1], -250, 150);
            const short b = CLAMP(p[2], -250, 150);
            const short c = CLAMP(p[3], -250, 150);
            const short d = CLAMP(p[4], -250, 150);

            reduction->f28 = p[0] != 0;
            if (p[1] == a && p[2] == b && p[3] == c && p[4] == d) {
                reduction->f32 = level_curve(p[1], reduction->f20);
                reduction->f36 = level_curve(p[2], reduction->f20);
                reduction->f40 = level_curve(p[3], reduction->f24);
                reduction->f44 = level_curve(p[4], reduction->f24);
            } else
                ret = 0x10f;
            break;
        }
        case 0x3009: {
            const short *p = buf;
            short a = p[1];

            a = CLAMP(a, -600, 600);
            if (p[1] == a) {
                o->b208 = p[0] != 0;
                reduction->f108 = reduction->f112 * level_exp((float)p[1]);
            } else
                ret = 0x10f;
            break;
        }
        case 0x300a: {
            const short *p = buf;
            short a = p[0];

            a = CLAMP(a, 0, 4000);
            if (p[0] == a)
                reduction->f68 = level_exp((float)p[0] * 2.0f);
            else
                ret = 0x10f;
            break;
        }
        case 0x3001: {
            const short *p = buf;
            const int a = CLAMP(p[0], 0, 100);

            if (a == p[0]) {
                const float x = (float)a;
                const float r = x / 50.0f;

                reduction->f120 = level_exp(reduction->f136 * 2.0f * r);
                reduction->f120 = MIN(reduction->f120, 4096.0f);
                reduction->f124 = level_exp(reduction->f140 * 2.0f * r);
                reduction->f124 = MIN(reduction->f124, 4096.0f);
                reduction->f128 = level_exp(reduction->f144 * 2.0f * r);
                reduction->f128 = MIN(reduction->f128, 4096.0f);
                reduction->f132 = x;
            } else
                ret = 0x10f;
            break;
        }
        case 0x3002: {
            const short *p = buf;
            const short a = CLAMP(p[0], 0, 3600);
            const short b = CLAMP(p[1], 0, 3600);
            const short c = CLAMP(p[2], 0, 3600);

            if (p[0] == a && p[1] == b && p[2] == c) {
                reduction->f136 = (float)a;
                reduction->f140 = (float)b;
                reduction->f144 = (float)c;
                reduction->f120 = level_exp(reduction->f136 * 2.0f);
                reduction->f120 = MIN(reduction->f120, 4096.0f);
                reduction->f124 = level_exp(reduction->f140 * 2.0f);
                reduction->f124 = MIN(reduction->f124, 4096.0f);
                reduction->f128 = level_exp(reduction->f144 * 2.0f);
                reduction->f128 = MIN(reduction->f128, 4096.0f);
            } else
                ret = 0x10f;
            break;
        }
        default:
            ret = 0x10b;
        }
    }
    return ret;
}
