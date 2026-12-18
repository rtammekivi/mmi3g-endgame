/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int PaCo_Init(void **paco, int size, unsigned int channels, int a, int b);

int SAIPDevCBData_InitPaCo(struct SAIPDevCBData *d) __asm__("FUN_080f90d0");

int SAIPDevCBData_InitPaCo(struct SAIPDevCBData *d)
{
    int ret = 1;
    void *paco = 0;

    if (d == 0)
        ret = 4;
    else if (PaCo_Init(&paco, d->bufferSize, d->channelCnt, 0, 0) != 0)
        ret = 3;
    else
        d->paco = paco;
    return ret;
}
