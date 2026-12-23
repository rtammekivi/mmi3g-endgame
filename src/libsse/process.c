#include "sse.h"

typedef struct Resampler Resampler;
typedef struct SseInfoSrc SseInfoSrc;
typedef struct SseInfo SseInfo;

typedef struct {
    char pad0[0x16];
    unsigned short f16;
    char pad18[0x1a - 0x18];
    unsigned short f1a;
    char pad1c[0x20 - 0x1c];
    int f20;
    char pad24[0xda - 0x24];
    unsigned short fda;
    unsigned short fdc;
    char padde[0xe6 - 0xde];
    unsigned short fe6;
    unsigned short fe8;
    char padea[0x10c - 0xea];
} SseConfig;

typedef struct {
    int magic;
    SseConfig cfg;
    char pad110[0x11c - 0x110];
    unsigned short f11c;
    char pad11e[0x12c - 0x11e];
    int f12c;
    int f130;
    char pad134[0x210 - 0x134];
    int f210;
    char pad214[0x218 - 0x214];
    SseMem *mem;
    char pad21c[0x2a8 - 0x21c];
    Resampler **f2a8;
} SseHandle;

typedef struct {
    int f0;
    int f4;
    short **f8;
    short **fc;
    SseInfo *f10;
} SseOutput;

int process_input(SseHandle *h, int k, short **in0, short **in1, void *opt) __asm__("FUN_0000ae54");
int process_output(SseHandle *h, int k, short **out0, short **out1) __asm__("FUN_00002474");
void resample(const Resampler *s, const short *in, int n, short *out);
SseInfoSrc *history_frame(SseHandle *h, int k);
void fill_info(unsigned short n, SseInfoSrc *c, SseInfo *o);

int sseProcess(SseHandle *h, SseOutput *io, short **in0, short **in1, void *opt)
{
    int ret;

    if (io == 0 && h == 0)
        ret = 0x102;
    else if (io == 0 || h == 0)
        ret = 0x101;
    else {
        const int mode = h->cfg.f20;

        ret = process_input(h, 0, in0, in1, opt);
        if (ret == 0) {
            ret = process_output(h, 0, io->f8, io->fc);
            if (mode == 4) {
                if (ret == 0x10d) {
                    const SseConfig *c = &h->cfg;
                    const int size = c->fda * sizeof(short);
                    int i;

                    ret = 0;
                    if (c->fe6 <= io->f0 && io->f8 != 0)
                        for (i = 0; i < c->fe6; i++) {
                            if (h->f12c == 1) {
                                if (c->fdc > 1) {
                                    int j;
                                    int k = 0;

                                    for (j = 0; j < c->fda; j++) {
                                        io->f8[i][j] = in0[i][k];
                                        k += c->fdc;
                                    }
                                } else
                                    StarRec_PAL_memcpy(io->f8[i], in0[i], size);
                            } else
                                StarRec_PAL_memset(io->f8[i], 0, size);
                        }
                    if (c->fe8 <= io->f4 && io->fc != 0)
                        for (i = 0; i < c->fe8; i++) {
                            if (h->f130 == 1) {
                                if (h->f2a8 != 0)
                                    resample(h->f2a8[i], in1[i], c->f16, io->fc[i]);
                                else
                                    StarRec_PAL_memcpy(io->fc[i], in1[i], size);
                            } else
                                StarRec_PAL_memset(io->fc[i], 0, size);
                        }
                    h->f210 = 0;
                }
            } else if (ret == 0) {
                SseInfo *info = io->f10;

                if (info != 0 && mode != 5 && mode != 6) {
                    SseInfoSrc *src = history_frame(h, h->cfg.f1a);

                    fill_info(h->f11c, src, info);
                }
            }
        }
    }
    return ret;
}

SseMem *get_mem(const SseHandle *h)
{
    SseMem *mem = 0;

    if (h != 0) {
        const int magic = h->magic;

        if (magic == 0xe6702f || magic == 0xa96709 || magic == 0x14fe042)
            mem = h->mem;
    }
    return mem;
}

SseConfig *get_config(SseHandle *h)
{
    SseConfig *c = 0;

    if (h != 0 && h->magic == 0xe6702f)
        c = &h->cfg;
    return c;
}
