#include "scp.h"

typedef struct MemBuf {
    int a0;
    const unsigned char *p;
    int a8[2];
    int left;
} MemBuf;

int sMemBuf_ReadI16(MemBuf *b) __asm__("FUN_00022f06");
int sMemBuf_ReadStr16(MemBuf *b, unsigned short *out) __asm__("FUN_00022fec");

int sMemBuf_ReadStr16(MemBuf *b, unsigned short *out)
{
    int ret;
    int n;

    if (b == NULL) {
        ret = 7;
    } else if (out == NULL) {
        ret = 4;
    } else if (b->p == NULL) {
        ret = 8;
    } else if (b->left <= 1) {
        ret = 9;
    } else if ((n = sMemBuf_ReadI16(b)) <= 0) {
        ret = 9;
    } else {
        n--;
        while (n != -1) {
            *out++ = sMemBuf_ReadI16(b);
            n--;
        }
        *out = 0;
        ret = 0;
    }
    return ret;
}
