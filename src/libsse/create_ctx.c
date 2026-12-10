#include "sse.h"

typedef struct {
    int magic;
    char pad4[0x118];
    short f11c;
    short pad11e;
    int pad120;
    int f124;
    int f128;
    int f12c;
    int f130;
    char msg[200];
    char pad1fc[0x1c];
    SseMem *f218;
    char pad21c[0x30];
    char *f24c;
    int f250;
} SseCtx;

int mem_create(SseMem **out, char *buf, unsigned int size, char *buf2, unsigned int size2, unsigned int reserve);
int mem_bytes(SseMem *m, int n, void **out);
int mem_destroy(SseMem **pp);
int mem_getF10(SseMem *m, char **out);

int create_ctx(SSE **ph, int a, int b, int c, int d)
{
    SseCtx *h = 0;
    int sz = 0;
    SseMem *local = 0;
    int ret;

    if (ph == 0)
        ret = 0x101;
    else if (*ph != 0)
        ret = 0x104;
    else {
        sz = 0x1000;
        ret = mem_create(&local, (char *)a, b, (char *)c, d, sz);
        if (ret == 0) {
            ret = mem_bytes(local, 0x2d0, (void **)ph);
            h = (SseCtx *)*ph;
            if (ret != 0)
                mem_destroy(&local);
        }
    }
    if (ret == 0) {
        h->magic = 0xa96709;
        h->f11c = 2;
        h->f124 = 2;
        h->f128 = 1;
        h->f12c = 1;
        h->f130 = 1;
        h->f218 = local;
        h->f250 = sz;
        ret = mem_getF10(local, &h->f24c);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error allocating memory for scratch buffer", 200);
    }
    return ret;
}
