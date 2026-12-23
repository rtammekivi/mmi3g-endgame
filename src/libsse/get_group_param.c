typedef struct {
    char values[32];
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
    char values[24];
    float f44, f48, f52, f56, f60, f64, f68;
    char p1[12];
    float f84, f88;
} O;

int get_group_param(const O *o, const int idx, unsigned *const size, void *buf)
{
    int ret = 0;
    const int type = g_params[idx].type;
    const int count = g_params[idx].h40;

    if (o == 0)
        ret = 0x102;
    else if (size == 0)
        ret = 0x101;
    else {
        const unsigned have = *size;
        const unsigned need = count * table_lookup(g_params[idx].f36);

        *size = need;
        if (buf == 0)
            ret = 0x119a;
        else if (need > have)
            ret = 0x10e;
    }
    if (ret == 0) {
        short *values = buf;

        switch (type) {
        case 0x1001:
            *(int *)buf = float_to_int(level_exp(o->f60 * 100.0f) * 100.0f);
            break;
        case 0x4800:
            *values = float_to_short(o->f60 * 100.0f);
            break;
        case 0x4801:
            values[0] = float_to_short(o->f68 * 100.0f);
            values[1] = float_to_short(o->f64 * 100.0f);
            values[2] = float_to_short(o->f56 * 100.0f);
            break;
        case 0x4802:
            values[0] = float_to_short(2.0f * level_log(o->f4 / 32767.0f));
            values[1] = float_to_short(2.0f * level_log(o->f0 / 32767.0f));
            break;
        case 0x4803:
            values[0] = float_to_short(o->f48 * 100000.0f / o->f84);
            values[1] = float_to_short(o->f52 * 100000.0f / o->f88);
            break;
        case 0x4804:
            *values = float_to_short(o->f44 * 100.0f);
            break;
        default:
            ret = 0x10b;
        }
    }
    return ret;
}
