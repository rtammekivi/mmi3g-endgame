typedef struct {
    char p[32];
    int type, f36;
    short h40;
} PEntry;

extern const PEntry g_params[] __asm__("d_0003b2a0");
extern unsigned table_lookup(int i);

typedef struct {
    int f0;
    char p0[32];
    int f36;
    char p[64];
    int f104, f108, f112;
    char f116;
} O;

#define CLAMP16(v) ((v) < -32768 ? -32768 : (v) > 32767 ? 32767 : (v))

int get_rate_param(const O *const o, const int idx, unsigned *size, short *buf)
{
    int ret = 0;
    const int type = g_params[idx].type;
    int count = g_params[idx].h40;

    if (o == 0)
        ret = 0x102;
    else if (size == 0)
        ret = 0x101;
    else {
        int need;
        const unsigned have = *size;

        need = count * table_lookup(g_params[idx].f36);
        *size = need;
        if (buf == 0)
            ret = 0x119a;
        else if (need > have)
            ret = 0x10e;
    }
    if (ret == 0)
        switch (type) {
        case 0x6804:
            if (o->f116) {
                *buf++ = (o->f104 * 1000 + (o->f0 >> 1)) / o->f0;
                count = o->f112 * 1000;
                *buf = (count + (o->f0 >> 1)) / o->f0;
                buf[1] = CLAMP16(o->f108);
            } else
                ret = 0x701;
            break;
        case 0x6800:
            *buf = o->f36 != 0;
            break;
        default:
            ret = 0x10b;
        }
    return ret;
}
