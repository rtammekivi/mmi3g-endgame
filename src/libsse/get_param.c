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
    char p1[212];
    unsigned short he4;
    char p2[2];
    unsigned short he8;
} Cfg;

typedef struct {
    int magic;
    Cfg cfg;
    char p0[70];
    char msg[0x21c - 0x134];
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

extern char *StarRec_PAL_strncpy(char *, const char *, unsigned);

const char g_no_aec[] __attribute__((visibility("hidden"))) = "Acoustic echo cancellation module is not initialized";

extern int get_global_param(O *, int, int, void *, void *);
extern int get_range_param(void *, int, void *, void *),
    get_reduction_param(void *, int, void *, void *),
    get_delay_param(void *, int, void *, void *), get_coupling_param(void *, int, void *, void *),
    get_channel_param(void *, int, void *, void *), get_gain_param(void *, int, void *, void *),
    get_level_param(void *, int, void *, void *), get_rate_param(void *, int, void *, void *);

int get_param(O *ctx, const int idx, int channel, void *size, void *buf)
{
    int ret = 0;
    Cfg *cfg = &ctx->cfg;
    const int type = g_params[idx].type;
    const int group = type & 0xfc00;

    if (g_params[idx].b43 == 4)
        ret = 0x10b;
    else if (ctx->magic == 0xa96709 && (group != 0x400 && group != 0) && type != 0xc03 && type != 0xc02)
        ret = 0x102;
    else
        switch (group) {
        case 0:
        case 0x400:
            ret = get_global_param(ctx, idx, channel, size, buf);
            break;
        case 0x1800:
            if (ctx->f28c != 0)
                ret = get_range_param(ctx->f28c, idx, size, buf);
            else {
                ret = 0x102;
                StarRec_PAL_strncpy(ctx->msg, g_no_aec, 200);
            }
            break;
        case 0x3000:
        case 0x4000:
            ret = 0x102;
            if (ctx->f284 != 0)
                ret = get_reduction_param(ctx->f284, idx, size, buf);
            break;
        case 0x800:
            if (channel >= 0 && channel < cfg->h14)
                ret = get_delay_param(ctx->f21c[channel], idx, size, buf);
            else
                ret = 0x10c;
            break;
        case 0xc00:
            if ((type == 0xc02 || type == 0xc03) && ctx->f220 == 0)
                ret = get_global_param(ctx, idx, channel, size, buf);
            else {
                ret = 0x102;
                if (cfg->he4 != 0) {
                    if (channel >= 0 && channel < cfg->he4)
                        ret = get_delay_param(ctx->f220[channel], idx, size, buf);
                    else
                        ret = 0x10c;
                }
            }
            break;
        case 0x5c00:
            ret = get_coupling_param(ctx->f244, idx, size, buf);
            break;
        case 0x1000:
        case 0x4800:
            ret = get_channel_param(ctx->f22c, idx, size, buf);
            break;
        case 0x1400:
            ret = 0x102;
            if (ctx->f29c != 0) {
                if (channel >= 0 && channel < cfg->he8)
                    ret = get_gain_param(ctx->f29c[channel], idx, size, buf);
                else
                    ret = 0x10c;
            }
            break;
        case 0x6000:
            ret = 0x102;
            if (ctx->f2b4 != 0)
                ret = get_level_param(ctx->f2b4, idx, size, buf);
            break;
        case 0x6c00:
            ret = 0x102;
            StarRec_PAL_strncpy(ctx->msg, "Complex mixer is not initialized", 200);
            break;
        case 0x6800:
            ret = 0x102;
            if (ctx->f2ac != 0)
                ret = get_rate_param(ctx->f2ac, idx, size, buf);
            break;
        default:
            ret = 0x10b;
        }
    return ret;
}
