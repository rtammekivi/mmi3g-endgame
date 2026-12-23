typedef struct {
    char p[32];
    int type, f36;
    short h40;
    char p1;
    signed char b43;
} PEntry;

extern const PEntry g_params[] __asm__("d_0003b2a0");

typedef struct {
    char p[14];
    unsigned short h14;
    char p1[164];
    int f180;
    char p3[44];
    unsigned short he4;
    char p2[2];
    unsigned short he8;
} Cfg;

typedef struct {
    int magic;
    Cfg cfg;
    char p0[0x210 - 0xf0];
    int f528;
    char p6[8];
    void **f21c, **f220;
    char p1[8];
    void *f22c;
    char p2[20];
    void *f244;
    char p3[60];
    void *f284;
    int f288;
    void *f28c;
    char p4[12];
    void **f29c;
    char p5[12];
    void *f2ac;
    int f2b0;
    void *f2b4;
} O;

extern int set_global_param(O *, int, int, int, const void *) __asm__("FUN_00005eb4");
extern int set_range_param(void *, int, int, const void *), set_reduction_param(void *, int, int, const void *),
    set_delay_param(void *, int, int, const void *),
    set_level_pair(void *, int, int, const void *),
    set_channel_param(void *, int, int, const void *) __asm__("FUN_00012998"),
    set_gain_param(void *, int, int, const void *), set_level_param(void *, int, int, const void *),
    set_rate_param(void *, int, int, const void *);

int set_param(O *const ctx, const int idx, int channel, const int size, const void *buf)
{
    int ret = 0;
    const Cfg *const cfg = &ctx->cfg;
    const int type = g_params[idx].type;
    const int group = type & 0xfc00;
    int i;

    if (ctx->magic == 0xa96709 && (group != 0x400 && group != 0) && type != 0xc03 && type != 0xc02)
        ret = 0x102;
    else if (ctx->f528 == 1)
        ret = 0x10d;
    else
        switch (group) {
        case 0:
        case 0x400:
            ret = set_global_param(ctx, idx, channel, size, buf);
            break;
        case 0x1800:
            ret = 0x102;
            if (ctx->f28c != 0)
                ret = set_range_param(ctx->f28c, idx, size, buf);
            break;
        case 0x3000:
        case 0x4000:
            ret = 0x102;
            if (ctx->f284 != 0)
                ret = set_reduction_param(ctx->f284, idx, size, buf);
            break;
        case 0x800:
            if (channel == -1) {
                for (i = 0; i < cfg->h14; i++) {
                    ret = set_delay_param(ctx->f21c[i], idx, size, buf);
                    if (ret != 0)
                        i = cfg->h14;
                }
            } else if (channel < 0 || channel >= cfg->h14)
                ret = 0x10c;
            else
                ret = set_delay_param(ctx->f21c[channel], idx, size, buf);
            break;
        case 0xc00:
            if (type == 0xc03 || (type == 0xc02 && ctx->f220 == 0))
                ret = set_global_param(ctx, idx, channel, size, buf);
            else if (cfg->he4 != 0) {
                if (channel == -1) {
                    for (i = 0; i < cfg->he4; i++) {
                        ret = set_delay_param(ctx->f220[i], idx, size, buf);
                        if (ret != 0)
                            i = cfg->he4;
                    }
                } else if (channel >= 0 && channel < cfg->he4)
                    ret = set_delay_param(ctx->f220[channel], idx, size, buf);
                else
                    ret = 0x10c;
            } else
                ret = 0x102;
            break;
        case 0x5c00:
            ret = set_level_pair(ctx->f244, idx, size, buf);
            break;
        case 0x1000:
        case 0x4800:
            ret = set_channel_param(ctx->f22c, idx, size, buf);
            break;
        case 0x1400:
            if (ctx->f29c != 0) {
                if (channel == -1) {
                    for (i = 0; i < cfg->he8; i++) {
                        ret = set_gain_param(ctx->f29c[i], idx, size, buf);
                        if (ret != 0)
                            i = cfg->he8;
                    }
                } else if (channel >= 0 && channel < cfg->he8)
                    ret = set_gain_param(ctx->f29c[channel], idx, size, buf);
                else
                    ret = 0x10c;
            } else
                ret = 0x102;
            break;
        case 0x6000:
            ret = 0x102;
            if (ctx->f2b4 != 0)
                ret = set_level_param(ctx->f2b4, idx, size, buf);
            break;
        case 0x6800:
            ret = 0x102;
            if (ctx->f2ac != 0) {
                ret = 0x701;
                if (cfg->f180 == 2)
                    ret = set_rate_param(ctx->f2ac, idx, size, buf);
            }
            break;
        case 0x6c00:
            ret = 0x102;
            break;
        default:
            ret = 0x10b;
        }
    return ret;
}
