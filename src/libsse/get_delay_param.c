typedef struct {
    char p[32];
    int type, f36;
    short h40;
} PEntry;

extern const PEntry g_params[] __asm__("d_0003b2a0");
extern unsigned table_lookup(int i);

typedef struct {
    int f0;
    int f4;
    short f8;
    short fa;
} Limits;

typedef struct {
    int rate;
    char p[44];
    Limits limits;
    int length, max;
    short h68, h70;
    int f72;
    char f76, active;
} Delay;

extern void init_limits(Limits *);

int get_delay_param(Delay *delay, const int index, int *size, void *const buf)
{
    int ret = 0;
    const int count = g_params[index].h40;
    const int type = g_params[index].type;

    if (delay == 0)
        ret = 0x102;
    else if (size == 0)
        ret = 0x101;
    else {
        const int have = *size;
        const int unit = g_params[index].f36;
        const unsigned need = count * table_lookup(unit);

        *size = need;
        if (buf == 0)
            ret = 0x119a;
        else if (need > have)
            ret = 0x10e;
    }
    if (ret == 0)
        switch (type) {
        case 0x801:
        case 0xc01:
            *(short *)buf = delay->h68;
            break;
        case 0x20:
        case 0x21:
            *(Limits *)buf = delay->limits;
            if (delay->active)
                init_limits(&delay->limits);
            break;
        case 0x803:
        case 0xc05:
            *(short *)buf = delay->active;
            break;
        case 0xc02: {
            const int value = delay->length;
            const int rate = delay->rate;

            *(int *)buf = (value * 1000 + (rate >> 1)) / rate;
        } break;
        case 0xc03: {
            const int value = delay->max;
            const int rate = delay->rate;

            *(int *)buf = (value * 1000 + (rate >> 1)) / rate;
        } break;
        case 0x802:
        case 0xc04:
            *(short *)buf = delay->h70;
            break;
        default:
            ret = 0x10b;
        }
    return ret;
}
