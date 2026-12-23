#include "config.h"

typedef struct {
    char pad0[32];
    int id;
    int type;
    short count;
    char pad42[2];
} ParamEntry;

typedef struct {
    int magic;
    Config cfg;
    char pad272[12];
    short f284;
    int savedMode;
    int f292;
    int f296;
    int f300;
    int f304;
    char msg[200];
    char pad508[16];
    int changed;
    char pad528[28];
    void *channel;
    char pad560[84];
    void *gains;
    char pad648[4];
    void *core;
    char pad656[8];
    void *pitch;
    void **recvFilters;
    char pad672[12];
    void *diag;
    char pad688[4];
    void *hfe;
} Handle;

extern int g_pcount __asm__("d_0003b29c");
extern const ParamEntry g_params[] __asm__("d_0003b2a0");
extern const char g_no_aec[] __attribute__((visibility("hidden")));
extern const char g_unknown_id[] __attribute__((visibility("hidden")));

extern char *StarRec_PAL_strncpy(char *d, const char *s, unsigned n);
extern char *StarRec_PAL_strcpy(char *d, const char *s);
extern unsigned StarRec_PAL_strlen(const char *s);
extern void *StarRec_PAL_memcpy(void *d, const void *s, unsigned n);
extern int in_range3(int x);
extern int table_lookup(int i);
extern int index_get(unsigned char idx, int *out);
extern int byte_order(void);
extern int sseSetData(Handle *h, int id, int channel, int size, const void *buf);
extern int sseReset(Handle *h);
extern int set_param(Handle *h, int idx, int channel, int size, const void *buf);
extern int set_phone(Handle *h, const char *id, unsigned size);
extern int set_channel_param(void *o, int idx, int n, const void *buf);
extern int reset_gains(void *o);
extern int reset_core(void *o);
extern int noise_reset(void *o);
extern int clear_buf60(void *o);
extern int clear_bufs(void *o);
extern int reset_filter(void *o);

#define FAIL(code, text) \
    do { \
        ret = code; \
        StarRec_PAL_strncpy(h->msg, text, 200); \
    } while (0)

#define RESET_RECEIVE() \
    do { \
        int i; \
        for (i = 0; i < c->recvCount; i++) { \
            const int r = reset_filter(h->recvFilters[i]); \
            if (r != 0) \
                ret = r; \
        } \
    } while (0)

#define SWAP(a, b) \
    do { \
        const char t = a; \
        a = b; \
        b = t; \
    } while (0)

static inline int set_block(Handle *h, const char *p, unsigned size)
{
    char name[12];
    char buf[256];
    int id;
    int err = 0x10e;
    int first = 0;
    int swap = 0;
    int named = 0;
    int i;
    unsigned len;

    if (size > 1) {
        const int order = byte_order();
        const char b = *p;

        if (order == 2 || (unsigned char)b > 1) {
            size = 0;
            err = 0x11a;
        } else {
            swap = order != b;
            p++;
            size--;
            err = 0;
        }
    }
    while (size != 0) {
        if (index_get(*p, &id) == 0) {
            err = 0x10b;
            size = 0;
        } else {
            len = 0;
            err = 0x10b;
            for (i = 0; i < g_pcount; i++) {
                if (g_params[i].id == id) {
                    const int n = g_params[i].count;
                    int width;

                    err = 0;
                    size--;
                    width = table_lookup(g_params[i].type);
                    len = width * n;
                    p++;
                    if (id == 51) {
                        const unsigned l = StarRec_PAL_strlen(p);

                        if (l > 10 || l > size)
                            err = 0x10e;
                        else {
                            StarRec_PAL_strcpy(name, p);
                            named = 1;
                            len = l + 1;
                        }
                    } else if (len <= 256) {
                        StarRec_PAL_memcpy(buf, p, len);
                        if (swap != 0) {
                            switch (width) {
                            case 4: {
                                char *q = buf;
                                int k;

                                for (k = 0; k < n; k++) {
                                    SWAP(q[0], q[3]);
                                    SWAP(q[1], q[2]);
                                    q += 4;
                                }
                                break;
                            }
                            case 2: {
                                short *q = (short *)buf;
                                int k;

                                for (k = 0; k < n; k++) {
                                    const short x = *q;

                                    *q = ((unsigned short)x >> 8) | (x << 8);
                                    q++;
                                }
                                break;
                            }
                            }
                        }
                        if (size >= len) {
                            const int r = set_param(h, i, 0, len, buf);

                            if (r != 0)
                                first = r;
                        } else
                            err = 0x10e;
                    } else
                        first = 0x10e;
                    i = g_pcount;
                }
            }
            if (err != 0)
                size = 0;
            else {
                p += len;
                size -= len;
            }
        }
    }
    if (err == 0 && named != 0)
        err = set_phone(h, name, StarRec_PAL_strlen(name));
    if (err == 0)
        err = first;
    return err;
}

int set_global_param(Handle *h, int idx, int channel, unsigned size, const void *data)
{
    Config *c = &h->cfg;
    int ret = 0;
    int v;
    const int id = g_params[idx].id;
    int count = g_params[idx].count;

    if ((id == 51 || id == 59) && size != 0)
        count = size;
    if (size != count * table_lookup(g_params[idx].type))
        ret = 0x10e;
    else
        switch (id) {
        case 0:
            ret = sseSetData(h, 0x4800, channel, size, data);
            break;
        case 49: {
            v = *(const int *)data;

            if (!in_range3(v))
                ret = 0x10f;
            else
                h->f292 = v == 2 ? 2 : 1;
            break;
        }
        case 50: {
            v = *(const int *)data;

            if (!in_range3(v))
                ret = 0x10f;
            else
                h->f296 = v == 2 ? 2 : 1;
            break;
        }
        case 52: {
            v = *(const int *)data;

            if (!in_range3(v))
                ret = 0x10f;
            else
                h->f300 = v == 2 ? 2 : 1;
            break;
        }
        case 53: {
            v = *(const int *)data;

            if (!in_range3(v))
                ret = 0x10f;
            else
                h->f304 = v == 2 ? 2 : 1;
            break;
        }
        case 8: {
            const int mode = *(const int *)data;

            if (h->magic == 0xa96709)
                c->mode = mode;
            else {
                const int cur = c->mode;

                if (mode != cur) {
                    ret = 0x10d;
                    switch (mode) {
                    case 4:
                        if (cur == 5)
                            h->savedMode = 1;
                        else if (cur == 6)
                            h->savedMode = 2;
                        else
                            h->savedMode = cur;
                        c->mode = mode;
                        ret = 0;
                        break;
                    case 5:
                        if (cur == 4 && h->savedMode == 1) {
                            c->mode = mode;
                            ret = sseReset(h);
                        } else if (cur == 1) {
                            h->savedMode = cur;
                            c->mode = mode;
                            ret = 0;
                        }
                        break;
                    case 6:
                        if (cur == 4 && h->savedMode == 2) {
                            c->mode = mode;
                            ret = sseReset(h);
                        } else if (cur == 2) {
                            h->savedMode = cur;
                            c->mode = mode;
                            ret = 0;
                        }
                        break;
                    case 1:
                    case 2:
                        if (h->savedMode == mode) {
                            c->mode = mode;
                            ret = sseReset(h);
                        }
                        break;
                    default:
                        ret = 0x10f;
                        break;
                    }
                }
            }
            break;
        }
        case 65: {
            v = *(const int *)data;

            if (!in_range3(v))
                ret = 0x10f;
            else if (v == 2) {
                if (c->mode == 1)
                    c->mode = 5;
                else if (c->mode == 2)
                    c->mode = 6;
            } else {
                if (c->mode == 5)
                    c->mode = 1;
                else if (c->mode == 6)
                    c->mode = 2;
                else if (c->mode == 4) {
                    const int saved = h->savedMode;

                    if (saved < 1 || saved > 2)
                        ret = 0x10d;
                    else {
                        c->mode = saved;
                        ret = sseReset(h);
                    }
                }
            }
            break;
        }
        case 28: {
            v = *(const int *)data;

            if (h->magic == 0xa96709)
                c->inFilter = v;
            else if (!in_range3(v))
                ret = 0x10f;
            else if (v != 2) {
                if (c->inFilter == 2)
                    c->inFilter = 3;
            } else if (c->inFilterData == 0)
                FAIL(0x102, "Input filter is not initialized");
            else
                c->inFilter = v;
            break;
        }
        case 29: {
            v = *(const int *)data;

            if (h->magic == 0xa96709)
                c->outFilter = v;
            else if (!in_range3(v))
                ret = 0x10f;
            else if (v != 2) {
                if (c->outFilter == 2)
                    c->outFilter = 3;
            } else if (c->outFilterData == 0)
                FAIL(0x102, "Output filter is not initialized");
            else
                c->outFilter = v;
            break;
        }
        case 9: {
            v = *(const int *)data;

            if (h->magic == 0xa96709)
                c->nr = v;
            else if (!in_range3(v))
                ret = 0x10f;
            else {
                const int cur = c->nr;

                if (cur == 2 && v != 2) {
                    if (c->wind == 2)
                        FAIL(0x108, "Windbuffet removal requires active noise reduction");
                    else {
                        c->nr = 3;
                        ret = reset_gains(h->gains);
                    }
                } else if (cur != 2 && v == 2) {
                    if (cur == 1)
                        FAIL(0x102, "Noise reduction module is not initialized");
                    else {
                        c->nr = 2;
                        ret = reset_gains(h->gains);
                    }
                }
            }
            break;
        }
        case 12: {
            v = *(const int *)data;

            if (h->magic == 0xa96709)
                c->res = v;
            else if (!in_range3(v))
                ret = 0x10f;
            else {
                const int cur = c->res;

                if (cur == 2 && v != 2) {
                    c->res = 3;
                    ret = reset_gains(h->gains);
                } else if (cur != 2 && v == 2) {
                    if (cur == 1)
                        FAIL(0x102, "Residual acoustic echo suppression module is not initialized");
                    else if (c->aec != 2)
                        FAIL(0x108, "Residual acoustic echo suppression requires active acoustic echo canceller");
                    else {
                        c->res = 2;
                        ret = reset_gains(h->gains);
                    }
                }
            }
            break;
        }
        case 10: {
            v = *(const int *)data;

            if (h->magic == 0xa96709)
                c->aec = v;
            else if (!in_range3(v))
                ret = 0x10f;
            else {
                const int cur = c->aec;

                if (cur == 2 && v != 2) {
                    if (c->res == 2)
                        FAIL(0x108, "Residual acoustic echo suppression requires active acoustic echo canceller");
                    else if (c->recvLimiter == 2)
                        FAIL(0x108, "Receive limiter requires active acoustic echo canceller");
                    else
                        c->aec = 3;
                } else if (cur != 2 && v == 2) {
                    if (h->core == 0)
                        FAIL(0x102, g_no_aec);
                    else {
                        c->aec = 2;
                        ret = reset_core(h->core);
                    }
                }
            }
            break;
        }
        case 23: {
            v = *(const int *)data;

            if (h->magic == 0xa96709)
                c->pitch = v;
            else if (!in_range3(v))
                ret = 0x10f;
            else {
                const int cur = c->pitch;

                if (cur == 2 && v != 2)
                    c->pitch = 3;
                else if (cur != 2 && v == 2) {
                    if (h->pitch == 0)
                        FAIL(0x102, "Pitch estimation module is not initialized");
                    else {
                        c->pitch = 2;
                        ret = noise_reset(h->pitch);
                    }
                }
            }
            break;
        }
        case 24: {
            v = *(const int *)data;

            if (h->magic == 0xa96709)
                c->wind = v;
            else if (!in_range3(v))
                ret = 0x10f;
            else {
                const int cur = c->wind;

                if (cur == 2 && v != 2)
                    c->wind = 3;
                else if (cur != 2 && v == 2) {
                    if (cur == 1)
                        FAIL(0x102, "Windbuffet removal is not initialized");
                    else if (c->nr != 2)
                        FAIL(0x108, "Windbuffet removal requires active noise reduction");
                    else
                        c->wind = 2;
                }
            }
            break;
        }
        case 25: {
            v = *(const int *)data;

            if (h->magic == 0xa96709)
                c->agc = v;
            else if (!in_range3(v))
                ret = 0x10f;
            else {
                const int cur = c->agc;

                if (cur == 2 && v != 2) {
                    c->agc = 3;
                    set_channel_param(h->channel, idx, size, data);
                } else if (cur != 2 && v == 2) {
                    if (cur == 1)
                        FAIL(0x102, "Agc module is not initialized");
                    else {
                        c->agc = 2;
                        set_channel_param(h->channel, idx, size, data);
                    }
                }
            }
            break;
        }
        case 57: {
            v = *(const int *)data;

            if (h->magic == 0xa96709)
                c->hfe = v;
            else if (!in_range3(v))
                ret = 0x10f;
            else {
                const int cur = c->hfe;

                if (cur == 2 && v != 2)
                    c->hfe = 3;
                else if (cur != 2 && v == 2) {
                    if (h->hfe == 0)
                        FAIL(0x102, "Frequency-domain hfe module is not initialized");
                    else {
                        c->hfe = 2;
                        ret = clear_buf60(h->hfe);
                    }
                }
            }
            break;
        }
        case 37: {
            v = *(const int *)data;

            if (h->magic == 0xa96709)
                c->recvLimiter = v;
            else if (!in_range3(v))
                ret = 0x10f;
            else {
                const int cur = c->recvLimiter;

                if (cur == 2 && v != 2)
                    c->recvLimiter = 3;
                else if (cur != 2 && v == 2) {
                    if (h->recvFilters == 0 || c->recvLimiter == 1)
                        FAIL(0x102, "Receive limiter is not initialized");
                    else if (c->aec != 2)
                        FAIL(0x108, "Receive limiter requires active acoustic echo canceller");
                    else {
                        c->recvLimiter = 2;
                        RESET_RECEIVE();
                    }
                }
            }
            break;
        }
        case 38: {
            v = *(const int *)data;

            if (h->magic == 0xa96709)
                c->recvFilter = v;
            else if (!in_range3(v))
                ret = 0x10f;
            else {
                const int cur = c->recvFilter;

                if (cur == 2 && v != 2)
                    c->recvFilter = 3;
                else if (cur != 2 && v == 2) {
                    if (h->recvFilters == 0 || c->recvFilter == 1)
                        FAIL(0x102, "Receive filter module is not initialized");
                    else {
                        c->recvFilter = 2;
                        RESET_RECEIVE();
                    }
                }
            }
            break;
        }
        case 39: {
            v = *(const int *)data;

            if (h->magic == 0xa96709)
                c->recvAgc = v;
            else if (!in_range3(v))
                ret = 0x10f;
            else {
                const int cur = c->recvAgc;

                if (cur == 2 && v != 2)
                    c->recvAgc = 3;
                else if (cur != 2 && v == 2) {
                    if (h->recvFilters == 0 || c->recvAgc == 1)
                        FAIL(0x102, "Receive agc module is not initialized");
                    else {
                        c->recvAgc = 2;
                        RESET_RECEIVE();
                    }
                }
            }
            break;
        }
        case 60: {
            v = *(const int *)data;

            if (h->magic == 0xa96709)
                c->recvBwe = v;
            else if (!in_range3(v))
                ret = 0x10f;
            else {
                const int cur = c->recvBwe;

                if (cur == 2 && v != 2)
                    c->recvBwe = 3;
                else if (cur != 2 && v == 2) {
                    if (h->recvFilters == 0 || c->recvBwe == 1)
                        FAIL(0x102, "Receive bwe module is not initialized");
                    else {
                        c->recvBwe = 2;
                        RESET_RECEIVE();
                    }
                }
            }
            break;
        }
        case 75:
            c->recvEq = *(const int *)data;
            break;
        case 67: {
            v = *(const int *)data;

            if (!in_range3(v))
                ret = 0x10f;
            else {
                c->f156 = v == 2 ? 2 : 1;
                set_channel_param(h->channel, idx, size, data);
            }
            break;
        }
        case 74: {
            v = *(const int *)data;

            if (h->magic == 0xa96709)
                c->diag = v;
            else if (!in_range3(v))
                ret = 0x10f;
            else {
                const int cur = c->diag;

                if (cur == 2 && v != 2) {
                    c->diag = 3;
                    ret = clear_bufs(h->diag);
                } else if (cur != 2 && v == 2) {
                    if (h->diag == 0 || c->diag == 1)
                        FAIL(0x102, "Diagnostics module is not initialized");
                    else {
                        c->diag = 2;
                        ret = clear_bufs(h->diag);
                    }
                }
            }
            break;
        }
        case 77: {
            v = *(const int *)data;

            if (h->magic == 0xa96709)
                c->mixFilter = v;
            else
                ret = 0x119;
            break;
        }
        case 34:
            ret = 0x118;
            break;
        case 51:
            ret = set_phone(h, data, size);
            break;
        case 59:
            ret = set_block(h, data, size);
            break;
        case 46:
            h->f284 = *(const short *)data;
            break;
        case 31:
            c->rate = *(const short *)data;
            break;
        case 70:
            c->refRate = *(const short *)data;
            break;
        case 71:
            c->recvRate = *(const short *)data;
            break;
        case 3:
            c->mics = *(const short *)data;
            break;
        case 30:
            c->shift = *(const short *)data;
            break;
        case 11:
            c->aecPos = *(const int *)data;
            break;
        case 515:
            c->highBand = *(const short *)data;
            break;
        case 66:
            c->f2 = *(const short *)data;
            break;
        case 61:
            c->f0 = *(const short *)data;
            break;
        case 3074:
            c->f4 = *(const int *)data;
            break;
        case 3075:
            c->f8 = *(const int *)data;
            break;
        case 62:
            c->f28 = *(const short *)data;
            break;
        case 41:
            c->windMode = *(const int *)data;
            break;
        case 42:
            c->limiterMode = *(const int *)data;
            break;
        case 22:
            c->mixer = *(const int *)data;
            break;
        case 40:
            c->mixerMode = *(const int *)data;
            break;
        case 14:
            c->bf0 = *(const int *)data;
            break;
        case 18:
            c->bf1 = *(const int *)data;
            break;
        case 15:
            c->bf0Mode = *(const int *)data;
            break;
        case 19:
            c->bf1Mode = *(const int *)data;
            break;
        case 16:
            c->cal0 = *(const int *)data;
            break;
        case 20:
            c->cal1 = *(const int *)data;
            break;
        case 17:
            c->cal0Mode = *(const int *)data;
            break;
        case 21:
            c->cal1Mode = *(const int *)data;
            break;
        case 44:
            c->bf0Mask = *(const int *)data;
            break;
        case 45:
            c->bf1Mask = *(const int *)data;
            break;
        case 48:
            c->recvMask = *(const int *)data;
            break;
        case 58:
            c->hfeMode = *(const int *)data;
            break;
        case 76:
            c->recvEqMode = *(const int *)data;
            break;
        case 4:
            c->recvCount = *(const short *)data;
            break;
        default:
            FAIL(0x10b, g_unknown_id);
            break;
        }
    h->changed = 1;
    return ret;
}
