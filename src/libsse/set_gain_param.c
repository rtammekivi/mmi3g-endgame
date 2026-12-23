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
} State;

typedef struct {
    char p[32];
    int type, f36;
    short h40;
} PEntry;

extern const PEntry g_params[] __asm__("d_0003b2a0");
extern unsigned table_lookup(int i);
extern float level_exp(float);

int set_gain_param(State *state, const int idx, const int size, const void *const buf)
{
    int ret = 0;
    const int type = g_params[idx].type;
    const int count = g_params[idx].h40;
    float x;

    if (state == 0)
        ret = 0x102;
    else if (buf == 0)
        ret = 0x101;
    else if (size != count * table_lookup(g_params[idx].f36))
        ret = 0x10e;
    else {
        Gain *const a = state->f28;
        Offset *const b = state->f32;

        if (a == 0 && (type == 0x1600 || type == 0x1601 || type == 0x1602))
            ret = 0x102;
        else if (b == 0 && (type == 0x1604 || type == 0x1605 || type == 0x1606))
            ret = 0x102;
        else
            switch (type) {
            case 0x1600:
                a->h108 = *(const short *)buf;
                if (a->h108 > 0)
                    a->h108 = 1;
                else
                    a->h108 = 0;
                break;
            case 0x1601:
                x = (float)*(const unsigned short *)buf;
                a->f36 = level_exp(x * -100.0f);
                break;
            case 0x1602:
                x = (float)*(const short *)buf;
                a->f32 = level_exp(x * 100.0f);
                a->f28 = state->f12 / a->f32;
                break;
            case 0x1603:
                x = (float)*(const unsigned short *)buf;
                state->f12 = x;
                if (a != 0)
                    a->f28 = x / a->f32;
                break;
            case 0x1401:
                x = (float)*(const int *)buf;
                state->f4 = x * 0.01f;
                break;
            case 0x1402:
                x = (float)*(const signed char *)buf;
                state->f4 *= level_exp(x * 100.0f);
                break;
            case 0x1604:
                x = (float)*(const short *)buf;
                b->f116 = level_exp(x);
                break;
            case 0x1605:
                x = (float)*(const short *)buf;
                b->f120 = level_exp(x);
                break;
            case 0x1606:
                x = (float)*(const short *)buf;
                b->f212 = level_exp(x);
                break;
            default:
                ret = 0x10b;
            }
    }
    return ret;
}
