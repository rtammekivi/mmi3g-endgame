/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int StarRec_Pdb_GetPartOfPDBlock(char *block, int part, char **data, unsigned int *size) __asm__("FUN_080a4d40");

void AudioMatrix_TraceMsg(struct AmxMatrix *m, const char *name, AmxTraceFn cb, char *body) __asm__("FUN_080f3528");

void AudioMatrix_TraceMsg(struct AmxMatrix *m, const char *name, AmxTraceFn cb, char *body)
{
    int err = 0;
    char *data = 0;
    unsigned int size = 0;
    unsigned int n = 0;
    struct AmxMsg *h;

    if (m == 0)
        return;
    if (name == 0)
        return;
    if (*name == 0)
        return;
    if (cb == 0)
        return;
    if (body == 0)
        return;
    h = (struct AmxMsg *)(body - sizeof(struct AmxMsg));
    switch (h->type) {
    case 1:
        if (StarRec_Pdb_GetPartOfPDBlock(body, 1, &data, &size) != 0)
            err = 2;
        else
            n = size * 2;
        break;
    case 8:
        data = body + 16;
        n = h->len - 16;
        break;
    default:
        data = body;
        n = h->len;
        break;
    }
    if (err == 0)
        cb(str_AMX, n, 0, 0, str_CH, name, data);
}
