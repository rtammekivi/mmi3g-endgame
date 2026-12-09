#include "scp.h"

typedef struct MemBuf {
    int a0;
    const unsigned char *p;
    int a8[2];
    int left;
} MemBuf;

int sMemBuf_PeekU16(MemBuf *b) __asm__("FUN_00022ed4");
int sMemBuf_ReadI16(MemBuf *b) __asm__("FUN_00022f06");
unsigned int sMemBuf_ReadByte(MemBuf *b) __asm__("FUN_00022f42");

int sMemBuf_PeekU16(MemBuf *b)
{
    int ret;

    if (b == NULL || b->p == NULL || b->left <= 1) {
        ret = -1;
    } else {
        ret = (b->p[0] << 8) | b->p[1];
    }
    return ret;
}

int sMemBuf_ReadI16(MemBuf *b)
{
    int ret;
    unsigned char hi;
    unsigned char lo;

    if (b == NULL || b->p == NULL || b->left <= 1) {
        ret = -1;
    } else {
        b->left -= 2;
        hi = *b->p++;
        lo = *b->p++;
        ret = (short)((hi << 8) | lo);
    }
    return ret;
}

unsigned int sMemBuf_ReadByte(MemBuf *b)
{
    unsigned int ret;
    unsigned char c;

    if (b == NULL || b->p == NULL || b->left <= 0) {
        ret = 0;
    } else {
        b->left--;
        c = *b->p++;
        ret = c;
    }
    return ret;
}
