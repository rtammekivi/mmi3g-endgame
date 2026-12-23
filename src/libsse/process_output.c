#include "sse.h"

typedef struct {
    void *f0;
    char pad4[0x24 - 4];
    int f24;
    char pad28[0x60 - 0x28];
} SseFrame;

typedef struct {
    char pad0[0x16];
    unsigned short f16;
    char pad18[0x1a - 0x18];
    unsigned short f1a;
    char pad1c[0x20 - 0x1c];
    int f20;
    char pad24[0x3c - 0x24];
    int f3c;
    char pad40[0x48 - 0x40];
    int f48;
    char pad4c[0x88 - 0x4c];
    int f88;
    int f8c;
    int f90;
    int f94;
    int f98;
    char pad9c[0xb4 - 0x9c];
    int fb4;
    char padb8[0xda - 0xb8];
    unsigned short fda;
    char paddc[0xe6 - 0xdc];
    unsigned short fe6;
    unsigned short fe8;
    char padea[0x10c - 0xea];
} SseConfig;

typedef struct {
    int (*fn)(unsigned short id, unsigned short channels, unsigned short n, int size, short **data, void *user);
    void *user;
    unsigned short id;
} Tap;

typedef struct {
    int f0;
    int f4;
    int f8;
    Tap *fc;
    Tap *f10;
} Taps;

typedef struct {
    short *f0;
    short *f4;
    char *f8;
    char *fc;
} Prompt;

typedef struct Resampler Resampler;

typedef struct {
    int magic;
    SseConfig cfg;
    char pad110[0x12c - 0x110];
    int f12c;
    int f130;
    char f134[0x210 - 0x134];
    int f210;
    char pad214[0x22c - 0x214];
    void *f22c;
    void **f230;
    char pad234[0x284 - 0x234];
    void *f284;
    void **f288;
    char pad28c[0x2a4 - 0x28c];
    short **f2a4;
    Resampler **f2a8;
    void *f2ac;
    Prompt *f2b0;
    char pad2b4[0x2bc - 0x2b4];
    Taps *f2bc;
} SseHandle;

extern const char g_empty[] __attribute__((visibility("hidden")));

SseFrame *history_frame(SseHandle *h, int k);
int check_pointers(void **p, unsigned short n);
unsigned int StarRec_PAL_strlen(const char *s);
void set_error(SseHandle *h, int code);
void resample(const Resampler *s, const short *in, int n, short *out);
int mode_update(SseFrame *f, void *in, short **out, void *o, Prompt *p);
void postfilter(void *spec, void *in, int once, int f3c, int f48, SseFrame *prev, void *o, void **w) __asm__("FUN_00021e04");
int synthesize(void *spec, int f98, int f90, int active, SseFrame *prev, void *o, void **w) __asm__("FUN_00012388");

int process_output(SseHandle *h, int *level, short **out0, short **out1)
{
    int ret;

    if (h == 0)
        ret = 0x101;
    else if (h->magic != 0xe6702f)
        ret = 0x105;
    else {
        const SseConfig *c = &h->cfg;
        SseFrame *cur = history_frame(h, 0);
        SseFrame *prev = history_frame(h, c->f1a);
        void *spec = prev->f0;
        int i;

        StarRec_PAL_strncpy(h->f134, g_empty, 200);
        ret = check_pointers((void **)out0, c->fe6);
        if (ret == 0 && c->fe8 != 0)
            ret = check_pointers((void **)out1, c->fe8);
        if (ret == 0) {
            if (h->f210 == 0)
                ret = 2;
            else if (c->f20 == 4)
                ret = 0x10d;
        }
        if (ret == 0) {
            const int size = c->fda * sizeof(short);
            const int tonal = c->f3c == 2;
            const int noise = c->f48 == 2;

            if (tonal || noise) {
                postfilter(c->f1a != 0 ? cur->f0 : 0, spec, c->f88 == 2 && c->f8c != 2, tonal, noise,
                           prev, h->f284, h->f288);
                spec = *h->f288;
            }
            synthesize(spec, c->f98 == 2, c->f90 == 2, c->f20 != 5 && c->f20 != 6, prev, h->f22c, h->f230);
            if (c->fb4 == 2)
                mode_update(prev, *h->f230, h->f2a4, h->f2ac, h->f2b0);
            if (h->f12c == 1) {
                if (c->fb4 == 2 && *h->f2b0->fc != 0)
                    StarRec_PAL_memcpy(out0[0], h->f2b0->f4, size);
                else
                    StarRec_PAL_memcpy(out0[0], *h->f230, size);
            } else
                StarRec_PAL_memset(out0[0], 0, size);
            for (i = 0; i < c->fe8; i++) {
                if (h->f130 == 1) {
                    if (c->fb4 == 2 && *h->f2b0->f8 != 0)
                        StarRec_PAL_memcpy(out1[i], h->f2b0->f0, size);
                    else if (h->f2a8 != 0)
                        resample(h->f2a8[i], h->f2a4[i], c->f16, out1[i]);
                    else
                        StarRec_PAL_memcpy(out1[i], h->f2a4[i], size);
                } else
                    StarRec_PAL_memset(out1[i], 0, size);
            }
            if (h->f2bc != 0 && h->f2bc->fc != 0)
                h->f2bc->fc->fn(h->f2bc->fc->id, c->fe6, c->fda, 2, out0, h->f2bc->fc->user);
            if (c->fe8 != 0 && h->f2bc != 0 && h->f2bc->f10 != 0)
                h->f2bc->f10->fn(h->f2bc->f10->id, c->fe8, c->fda, 2, out1, h->f2bc->f10->user);
            if (level != 0)
                *level = cur->f24;
            h->f210 = 0;
        }
        if (StarRec_PAL_strlen(h->f134) == 0)
            set_error(h, ret);
    }
    return ret;
}
