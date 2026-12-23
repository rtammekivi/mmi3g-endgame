typedef struct {
    char p[32];
    int type, f36;
    short h40;
} PEntry;

extern PEntry g_params[] __asm__("d_0003b2a0");
extern unsigned table_lookup(int i);

typedef struct {
    int rate;
    char p[44];
    int f48[3];
    int length, max;
    short h68, h70;
    int f72;
    char f76, active;
} Delay;

extern void init_limits(void *);
extern int delay_apply(void *) __asm__("FUN_00011344");

int set_delay_param(Delay *delay, const int idx, int count, const void *buf)
{
    int ret = 0;
    const PEntry *const entry = &g_params[idx];
    const int size = entry->h40;
    int value;

    if (delay == 0)
        ret = 0x102;
    else if (buf == 0)
        ret = 0x101;
    else if (count != size * table_lookup(entry->f36))
        ret = 0x10e;
    else
        switch (entry->type) {
        case 0x800:
        case 0xc00:
            init_limits(delay->f48);
            break;
        case 0x803:
        case 0xc05:
            delay->active = *(const short *)buf != 0;
            break;
        case 0x801:
        case 0xc01:
            value = *(const short *)buf;
            if (value > 0)
                delay->h68 = value;
            else
                ret = 0x10f;
            break;
        case 0xc02:
            value = *(const int *)buf;
            value = value * delay->rate / 1000;
            if (value >= 0 && value <= delay->max) {
                delay->length = value;
                ret = delay_apply(delay);
            } else
                ret = 0x10f;
            break;
        default:
            ret = 0x10b;
        }
    return ret;
}
