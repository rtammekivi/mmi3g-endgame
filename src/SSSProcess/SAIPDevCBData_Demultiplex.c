/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPDevCBData_Demultiplex(short *in, unsigned int n, struct SAIPDevCBData *d) __asm__("FUN_080f8874");

int SAIPDevCBData_Demultiplex(short *in, unsigned int n, struct SAIPDevCBData *d)
{
    int ret = 1;
    unsigned int j = 0;
    unsigned int i = 0;
    unsigned int c;

    if (in == 0)
        ret = 4;
    else if (d == 0)
        ret = 4;
    else if (n == 0)
        ret = 4;
    else if (d->demuxBuf == 0)
        ret = 3;
    else
        for (; i < n; j++)
            for (c = 0; c < d->channelCnt; c++) {
                d->demuxBuf[c * d->frameSize + j] = in[i];
                i++;
            }
    return ret;
}
