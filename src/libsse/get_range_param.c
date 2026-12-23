typedef struct {
    char p[32];
    int type, f36;
    short h40;
} PEntry;

extern const PEntry g_params[] __asm__("d_0003b2a0");
extern unsigned table_lookup(int i);

typedef struct {
    char p[444];

    struct {
        char pad444[16];
        int f16, f20;
    } b;

    unsigned short h468;
    char pad470[30];
    float f500, f504, f508, f512;
    short h516;
} Range;

typedef struct {
    char p[52];
    float f52;
} Level;

extern float level_log(float);
extern short float_to_short(float);

int get_range_param(const Range *o, const int idx, unsigned *const size, short *buf)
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

        *size = count * table_lookup(g_params[idx].f36);
        if (buf == 0)
            ret = 0x119a;
        else if (*size > have)
            ret = 0x10e;
    }
    if (ret == 0)
        switch (type) {
        case 0x1800: {
            const float span = o->f500 - 1.0f;

            *buf = float_to_short((float)o->h516 * span / (float)o->h468);
        } break;
        case 0x1801:
            buf[0] = float_to_short((float)o->b.f16 * o->f512);
            buf[1] = float_to_short((float)o->b.f20 * o->f512);
            break;
        case 0x1802:
            *buf = float_to_short(2.0f * level_log(((const Level *)o)->f52));
            break;
        default:
            ret = 0x10b;
        }
    return ret;
}
