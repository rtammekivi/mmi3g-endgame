typedef struct {
    char p[32];
    int type, f36;
    short h40;
} PEntry;

extern const PEntry g_params[] __asm__("d_0003b2a0");
extern unsigned table_lookup(int i);
extern float level_log(float);
extern short float_to_short(const float);
extern short level_db(float, float);
extern int get_mode_param(const void *, int, unsigned *, short *);
typedef struct {
    int f0;
    unsigned f4;
    char p[8];
    float f16, f20, f24;
    int f28;
    float f32, f36, f40, f44, f48, f52, f56;
    int f60, f64;
    float f68, f72, f76, f80, f84, f88, f92, f96;
    unsigned f100;
    float f104, f108, f112;
    int f116;
    float f120, f124, f128, f132, f136, f140, f144;
    char p2[20];
    float *f168;
    char p3[36];
    signed char b208;
    char p4[7];
    void *f216;
} Reduction;

int get_reduction_param(const Reduction *const o, int idx, unsigned *const size, short *buf)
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
    if (ret == 0) {
        if ((type & 0xfc00) == 0x4000)
            ret = get_mode_param(((const Reduction *)o)->f216, idx, size, buf);
        else {
            const Reduction *reduction = o;

            switch (type) {
            case 0x3200:
                *buf = reduction->f28;
                break;
            case 0x3000:
                *buf = float_to_short(2.0f * level_log(reduction->f48));
                break;
            case 0x300b:
                {
                    float x = 100.0f;

                    if (reduction->f16 != 0.0f) {
                        x = reduction->f48 / reduction->f16;
                        x = x * 100.0f + 0.5f;
                    }
                    *(signed char *)buf = x;
                    break;
                }
            case 0x3003:
                buf[0] = float_to_short(2.0f * level_log(reduction->f48));
                buf[1] = float_to_short(reduction->f52 * 131072.0f);
                buf[2] = float_to_short(2.0f * level_log(reduction->f56));
                break;
            case 0x3004:
                buf[0] = float_to_short(2.0f * level_log(reduction->f84));
                buf[1] = float_to_short(reduction->f88 * 131072.0f);
                buf[2] = float_to_short(2.0f * level_log(reduction->f92));
                break;
            case 0x3005:
                *buf = float_to_short(2.0f * level_log(reduction->f104));
                break;
            case 0x3006:
                buf[0] = float_to_short(reduction->f96 * 1048576.0f / reduction->f20);
                buf[1] = float_to_short((float)reduction->f100 * reduction->f20);
                break;
            case 0x3007:
                *buf = float_to_short(2.0f * level_log(reduction->f80));
                break;
            case 0x3008:
                buf[0] = reduction->f28;
                buf[1] = level_db(reduction->f32, reduction->f20);
                buf[2] = level_db(reduction->f36, reduction->f20);
                buf[3] = level_db(reduction->f40, reduction->f24);
                buf[4] = level_db(reduction->f44, reduction->f24);
                break;
            case 0x3009:
                buf[0] = reduction->b208;
                buf[1] = float_to_short(2.0f * level_log(reduction->f108 / reduction->f112));
                break;
            case 0x300a:
                *buf = float_to_short(level_log(reduction->f68));
                break;
            case 0x3001:
                *buf = reduction->f132;
                break;
            case 0x3002:
                buf[0] = float_to_short(reduction->f136);
                buf[1] = float_to_short(reduction->f140);
                buf[2] = float_to_short(reduction->f144);
                break;
            default:
                ret = 0x10b;
            }
            reduction = 0;
        }
    }
    return ret;
}
