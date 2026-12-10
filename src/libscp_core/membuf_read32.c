#include "scp.h"

typedef struct MemBuf {
    int a0;
    const unsigned char *p;
    int a8[2];
    int left;
} MemBuf;

int sMemBuf_ReadI32(MemBuf *b) __asm__("FUN_00022d7c");

int sMemBuf_ReadI32(MemBuf *b)
{
    int ret;
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;

    if (b == NULL || b->p == NULL || b->left <= 3) {
        ret = -1;
    } else {
        b->left -= 4;
        b0 = *b->p++;
        b1 = *b->p++;
        b2 = *b->p++;
        b3 = *b->p++;
        ret = (b0 << 24) | (b1 << 16) | (b2 << 8) | b3;
    }
    return ret;
}
