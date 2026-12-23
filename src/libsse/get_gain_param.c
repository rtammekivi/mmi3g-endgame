typedef struct {
    char p[28];
    float f28, f32, f36;
    char p1[68];
    short h108;
} Gain;

typedef struct {
    char p[116];
    float f116, f120;
    char p1[88];
    float f212;
} Offset;

typedef struct {
    float f0, f4, f8, f12;
    char p[12];
    Gain *f28;
    Offset *f32;
    char p1[4];
    short h40, h42;
} State;

typedef struct {
    char p[32];
    int type, f36;
    short h40;
} PEntry;

extern const PEntry g_params[] __asm__("d_0003b2a0");
extern unsigned table_lookup(int i);
extern float level_log(float);

#define ROUND(x) ((int)((x) >= 0.0f ? (x) + 0.5f : (x) - 0.5f))

int get_gain_param(const State *state, const int idx, unsigned *size, void *buf)
{
    int ret = 0;
    const int type = g_params[idx].type;
    const int count = g_params[idx].h40;
    float x;
    const Gain *a;
    const Offset *b;

    if (state == 0)
        ret = 0x102;
    else if (size == 0)
        ret = 0x101;
    else {
        const unsigned have = *size;
        const int unit = g_params[idx].f36;
        const unsigned need = count * table_lookup(unit);

        *size = need;
        if (buf == 0)
            ret = 0x119a;
        else if (need > have)
            ret = 0x10e;
    }
    if (ret == 0) {
        a = state->f28;
        b = state->f32;
        if (a == 0 && (type == 0x1600 || type == 0x1601 || type == 0x1602))
            ret = 0x102;
        else if (b == 0 && (type == 0x1604 || type == 0x1605 || type == 0x1606))
            ret = 0x102;
        else
            switch (type) {
#define V x =
            case 0x1600:
                *(short *)buf = a->h108;
                break;
            case 0x1601: {
                V level_log(a->f36) * -0.02f;
                *(short *)buf = ROUND(x);
                break;
            }
            case 0x1602: {
                V level_log(a->f32) * 0.02f;
                *(short *)buf = ROUND(x);
                break;
            }
            case 0x1603: {
                V state->f12;
                *(short *)buf = ROUND(x);
                break;
            }
            case 0x1401: {
                V state->f4 * 100.0f;
                *(int *)buf = ROUND(x);
                break;
            }
            case 0x1402: {
                x = 1.0f;
                if (state->f8 != 0.0f)
                    x = state->f4 / state->f8;
                x = level_log(x) * 0.02f;
                *(signed char *)buf = ROUND(x);
                break;
            }
            case 0x1604: {
                V level_log(b->f116) * 2.0f;
                *(short *)buf = ROUND(x);
                break;
            }
            case 0x1605: {
                V level_log(b->f120) * 2.0f;
                *(short *)buf = ROUND(x);
                break;
            }
            case 0x1606: {
                V level_log(b->f212) * 2.0f;
                *(short *)buf = ROUND(x);
                break;
            }
            case 0x1403:
                *(short *)buf = state->h40;
                break;
            case 0x1404:
                *(short *)buf = state->h42;
                break;
            default:
                ret = 0x10b;
            }
    }
    return ret;
}
