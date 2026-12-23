typedef struct {
    char p[32];
    int type, f36;
    short h40;
} PEntry;

extern const PEntry g_params[] __asm__("d_0003b2a0");
extern unsigned table_lookup(int i);

typedef struct {
    int f0;
    float f4;
    char p[28];
    float f36, f40;
    char p1[172];
    int f216, f220;
} O;

extern short level_db(float a, float values);

int get_coupling_param(const O *o, const int idx, unsigned *size, void *buf)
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
    if (ret == 0)
        switch (type) {
        case 0x5c00: {
            short *values = buf;

            values[0] = level_db(o->f36, o->f4);
            values[1] = level_db(o->f40, o->f4);
            break;
        }
        case 0x5c01:
            ((int *)buf)[0] = o->f220;
            ((int *)buf)[1] = o->f216;
            break;
        default:
            ret = 0x10b;
        }
    return ret;
}
