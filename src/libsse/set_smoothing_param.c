typedef struct {
    char p[32];
    int type, f36;
    short h40;
} PEntry;

extern const PEntry g_params[] __asm__("d_0003b2a0");
extern unsigned table_lookup(int i);

typedef struct {
    char p[8];
    short h8, h10;
    char p1[44];
    float f56, f60, f64, f68, f72, f76;
    char p2[14];
    short h94, h96;
} O;

#define CLAMP(v, h) ((v) < 0 ? 0 : (v) > (h) ? (h) : (v))

int set_smoothing_param(O *o, const int idx, int size, const short *const buf)
{
    int ret = 0;
    const int count = g_params[idx].h40;

    if (o == 0)
        ret = 0x102;
    else if (buf == 0)
        ret = 0x101;
    else if (size != count * table_lookup(g_params[idx].f36))
        ret = 0x10e;
    else
        switch (g_params[idx].type) {
        case 0x4000: {
            const short *p = buf;
            int percent = *p;

            percent = CLAMP(percent, 100);
            if (percent == *p) {
                const short stored = percent;
                const float ratio = (float)percent / 50.0f;
                const float gain = (ratio + ratio) / (ratio + 1.0f);

                o->f56 = o->f68 * gain;
                o->f60 = o->f72 * gain;
                o->f64 = o->f76 * ratio;
                o->h94 = (short)((float)o->h96 * ratio);
                o->h8 = percent;
            } else
                ret = 0x10f;
            break;
        }
        default:
            ret = 0x10b;
        }
    return ret;
}
