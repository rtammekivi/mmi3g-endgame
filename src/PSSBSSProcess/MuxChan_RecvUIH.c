/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "muxchan.h"

void MuxChan_DrainRx(struct MuxChan *c) __asm__("FUN_0815d5c0");

void MuxChan_RecvUIH(struct MuxChan *c, unsigned char *f, int len) __asm__("FUN_0815d63c");

void MuxChan_RecvUIH(struct MuxChan *c, unsigned char *f, int len)
{
    unsigned char *p;
    unsigned int n;

    f[1] &= 0xef;
    if ((f[1] & 0xef) != 0xef)
        return;
    n = f[2] >> 1;
    p = f + 3;
    if ((f[2] & 1) != 1)
        n += (*p++ >> 1) << 7;
    if (n == 0)
        return;
    if (p + n == f + len - 1) {
        MuxRing_Write(&c->rx, p, n);
        MuxChan_CheckFlowCtrl(c);
    }
    MuxChan_DrainRx(c);
}
