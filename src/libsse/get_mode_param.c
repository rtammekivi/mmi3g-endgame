typedef struct {
    char p[32];
    int type, f36;
    short h40;
} PEntry;

extern const PEntry g_params[] __asm__("d_0003b2a0");
extern unsigned table_lookup(int i);

typedef struct {
    int f0, f4;
    short h8;
} O;

int get_mode_param(const O *o, int idx, unsigned *const size, short *buf)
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
        const int unit = g_params[idx].f36;
        const unsigned need = count * table_lookup(unit);

        *size = need;
        if (buf == 0)
            ret = 0x119a;
        else if (need > have)
            ret = 0x10e;
    }
    if (ret == 0)
        switch (type) {
        case 0x4000:
            *buf = o->h8;
            break;
        default:
            ret = 0x10b;
        }
    return ret;
}
