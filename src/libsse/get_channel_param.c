typedef struct {
    char p[32];
    int type, f36;
    short h40;
} PEntry;

extern const PEntry g_params[] __asm__("d_0003b2a0");
extern unsigned table_lookup(int i);
extern float level_log(float);
extern short float_to_short(float);
extern int float_to_int(float);
extern int get_group_param(void *, int, unsigned *, void *) __asm__("FUN_0002ab50");

typedef struct {
    char p[12];
    int f12;
    char p1[48];
    float *f64;
    int f68;
    void *f72;
    int f76;
    float f80, f84, f88, f92;
    short h96;
} O;

#define ROUND(x) ((int)((x) >= 0.0f ? (x) + 0.5f : (x) - 0.5f))

int get_channel_param(const O *o, const int index, unsigned *const size, void *const buf)
{
    int ret = 0;
    const int type = g_params[index].type;
    int count = g_params[index].h40;
    float x;
    int i;

    if (o == 0)
        ret = 0x102;
    else if (size == 0)
        ret = 0x101;
    else {
        const unsigned have = *size;
        unsigned need;

        if (type == 0x1008)
            count = o->f12;
        need = count * table_lookup(g_params[index].f36);
        *size = need;
        if (buf == 0)
            ret = 0x119a;
        else if (need > have)
            ret = 0x10e;
    }
    if (ret == 0) {
        if ((type & 0xfc00) == 0x4800)
            ret = get_group_param(o->f72, index, size, buf);
        else
            switch (type) {
            case 0x1000:
                *(int *)buf = float_to_int(o->f80 * 100.0f);
                break;
            case 0x1009:
                *(short *)buf = float_to_short(2.0f * level_log(o->f80));
                break;
            case 0x1004: {
                x = 1.0f;
                if (o->f84 != 0.0f)
                    x = o->f80 / o->f84;
                x = level_log(x) * 0.02f;
                *(signed char *)buf = ROUND(x);
                break;
            }
            case 0x1003:
                *(short *)buf = (int)o->f92;
                break;
            case 0x1001:
                *(int *)buf = 100;
                if (o->f72 != 0)
                    ret = get_group_param(o->f72, index, size, buf);
                break;
            case 0x1006:
                *(short *)buf = o->h96;
                break;
            case 0x43:
                *(int *)buf = o->f68 != 0 ? 2 : 1;
                break;
            case 0x1008:
                for (i = 0; i < o->f12; i++)
                    ((short *)buf)[i] = (int)(2.0f * level_log(o->f64[i]) + 0.5f);
                break;
            default:
                ret = 0x10b;
            }
    }
    return ret;
}
