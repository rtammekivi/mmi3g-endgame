#include "scp.h"

typedef struct MemBuf {
    const unsigned char *base;
    const unsigned char *p;
    const unsigned char *mark;
    const unsigned char *end;
    int left;
} MemBuf;

int sMemBuf_ReadI32(MemBuf *b) __asm__("FUN_00022d7c");
int sPtr_Free(void **p) __asm__("FUN_00022dd0");
int sMemBuf_Open(MemBuf **out, int tag1, int tag2, const unsigned char *data) __asm__("FUN_00022e10");

int sMemBuf_Open(MemBuf **out, int tag1, int tag2, const unsigned char *data)
{
    MemBuf *b;

    if (out == NULL) {
        return 4;
    }
    b = internStarRec_PAL_calloc(1, 20);
    if (b == NULL) {
        return 6;
    }
    b->left = 12;
    b->mark = NULL;
    b->end = NULL;
    *out = b;
    b->base = data;
    b->p = data;
    if (sMemBuf_ReadI32(b) != 0x42535452) {
        sPtr_Free((void **)out);
        return 1;
    }
    if (sMemBuf_ReadI32(b) != tag1) {
        sPtr_Free((void **)out);
        return 2;
    }
    if (sMemBuf_ReadI32(b) != tag2) {
        sPtr_Free((void **)out);
        return 3;
    }
    b->mark = b->p;
    b->end = b->p;
    return 0;
}
