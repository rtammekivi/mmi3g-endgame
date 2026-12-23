#include "sse.h"
#include "config.h"

typedef struct {
    unsigned short version;
    unsigned short mics;
    short refs;
    unsigned short rate;
    unsigned short shift;
    char pad10[10];
    int nr;
    int lec;
    int aecPos;
    int aec;
    int res;
    int mode;
    int bf0;
    int bf0Mode;
    int cal0;
    int cal0Mode;
    int bf1;
    int bf1Mode;
    int cal1;
    int cal1Mode;
    int mixer;
    int pitch;
    int wind;
    int agc;
    int inFilter;
    int outFilter;
    void *bsd;
    void *bsdSize;
    void **moreBsd;
    void **moreSize;
    char pad116[4];
    int recvMask;
    int recvLimiter;
    int recvFilter;
    int recvAgc;
    int mixerMode;
    int windMode;
    int limiterMode;
    int micNorm;
} InitConfig;

typedef struct {
    int magic;
    Config cfg;
    char pad272[12];
    unsigned short version;
    char pad286[22];
    char msg[200];
    char pad508[12];
    int ready;
} Handle;

typedef struct {
    short n;
    void *bsd;
    void *more[2];
    void *size;
    void *moreSize[2];
} Buffers;

extern int sseInitialize(Buffers *b, Handle *h, void **mem, int flags);

#define SET(field) \
    if (c->field != 0) \
        t->field = c->field

static __inline__ void copy_v1(InitConfig *c, Config *const t)
{
    SET(shift);
    SET(rate);
    SET(mics);
    SET(nr);
    SET(lec);
    SET(aecPos);
    SET(aec);
    SET(res);
    SET(pitch);
    SET(mode);
    SET(bf0);
    SET(bf0Mode);
    SET(cal0);
    SET(cal0Mode);
    SET(bf1);
    SET(bf1Mode);
    SET(cal1);
    SET(cal1Mode);
    SET(mixer);
    SET(wind);
    SET(agc);
    SET(inFilter);
    SET(outFilter);
    if (t->f12 == 0 || t->recvMask == 0)
        t->recvMask = c->refs == 1 ? 2 : 1;
}

static __inline__ int apply(InitConfig *c, Config *const t, char *msg)
{
    int r = 0;

    switch (c->version) {
    case 2:
        SET(shift);
        SET(rate);
        SET(mics);
        SET(recvMask);
        SET(recvLimiter);
        SET(recvFilter);
        SET(recvAgc);
        SET(nr);
        SET(lec);
        SET(aecPos);
        SET(aec);
        SET(res);
        SET(pitch);
        SET(mode);
        SET(bf0);
        SET(bf0Mode);
        SET(cal0);
        SET(cal0Mode);
        SET(bf1);
        SET(bf1Mode);
        SET(cal1);
        SET(cal1Mode);
        SET(mixer);
        SET(mixerMode);
        SET(wind);
        SET(windMode);
        SET(agc);
        SET(inFilter);
        SET(outFilter);
        SET(limiterMode);
        SET(micNorm);
        break;
    case 1:
        copy_v1(c, t);
        break;
    default:
        StarRec_PAL_strncpy(msg, "Invalid SSE IOVersion: config ignored", 200);
        r = 1;
    }
    return r;
}

int sseInit(InitConfig *config, Handle **ph, void **mem)
{
    int ret;
    int status = 0;
    Handle *h;
    Config *cfg;
    Buffers *bufs;
    Buffers local;

    if (ph == 0 || mem == 0)
        ret = 0x101;
    else if (*ph != 0 && *mem != 0)
        ret = 0x104;
    else if ((*ph != 0 && *mem == 0) || (*ph == 0 && *mem != 0))
        ret = 0x105;
    else {
        ret = sseCreate((SSE **)ph, 0);
        if (ret == 0) {
            h = *ph;
            cfg = &h->cfg;
            bufs = 0;
            StarRec_PAL_memset(&local, 0, sizeof local);
            if (config != 0) {
                h->version = config->version;
                switch (h->version) {
                case 2:
                    if (config->bsd != 0) {
                        int n = 0;

                        local.bsd = config->bsd;
                        bufs = &local;
                        local.size = config->bsdSize;
                        if (config->moreBsd != 0) {
                            while (config->moreBsd[n] != 0) {
                                if (n + 1 <= 2) {
                                    local.more[n] = config->moreBsd[n];
                                    local.moreSize[n] = config->moreSize[n];
                                    n++;
                                } else {
                                    StarRec_PAL_strncpy(h->msg, "Too many BSD buffers: ignoring extra", 200);
                                    status = 0x306;
                                }
                            }
                        }
                        local.n = n + 1;
                    }
                    break;
                case 1:
                    if (config->bsd != 0) {
                        local.bsd = config->bsd;
                        bufs = &local;
                        local.n = 1;
                        local.size = config->bsdSize;
                    }
                    break;
                default:
                    StarRec_PAL_strncpy(h->msg, "Invalid SSE IOVersion: config ignored", 200);
                    h->version = 2;
                    status = 1;
                }
                if (status == 0 || status == 0x306)
                    ret = apply(config, cfg, h->msg);
                if (ret == 1) {
                    status = 1;
                    ret = 0;
                }
            }
            if (ret == 0) {
                h->ready = 1;
                ret = sseInitialize(bufs, h, mem, 0);
            }
        }
    }
    if (ret == 0)
        ret = status;
    return ret;
}
