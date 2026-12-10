#include "hg.h"
#include <string.h>

typedef struct HGNameScaler {
    char pad[80];
    const unsigned char *nameA;
    const unsigned short *nameW;
} HGNameScaler;

typedef struct HGNameFace {
    struct {
        void *ctx;
    } *manager;
    char pad[1068 - 4];
    HGNameScaler *scaler;
} HGNameFace;

extern void T2K_SetNameString(void *t, int a, int id, int *err);

int hgFontNameGet(HGNameFace *f, int id, unsigned short **out, int *outLen)
{
    int len = 0;
    int err = 0;
    HGNameScaler *s = f->scaler;
    void *ctx = f->manager->ctx;
    unsigned short *buf;
    int i;

    T2K_SetNameString(s, 0x409, (unsigned short)id, &err);
    if (s->nameA != 0) {
        i = 0;
        len = strlen((const char *)s->nameA);
        buf = hgAlloc(ctx, len * 2 + 2, 0, 0, 0);
        if (buf == 0)
            return 0;
        for (; i < len; i++)
            buf[i] = s->nameA[i];
        buf[len] = 0;
    } else {
        if (s->nameW == 0)
            return 0;
        while (s->nameW[len] != 0)
            len++;
        buf = hgAlloc(ctx, len * 2 + 2, 0, 0, 0);
        if (buf == 0)
            return 0;
        memcpy(buf, s->nameW, len * 2);
        buf[len] = 0;
    }
    *out = buf;
    *outLen = len;
    return 1;
}
