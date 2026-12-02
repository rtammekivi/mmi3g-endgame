#include "sse.h"

extern int sse_create(SSE **ph, int a, int b, int c, int d) __asm__("FUN_000018b8");

int sseCreate(SSE **ph, char *errbuf)
{
    int ret = sse_create(ph, 0, 0, 0, 0);
    if (ph != 0 && *ph != 0 && ret != 0x104)
        sseGetErrorMessage(*ph, errbuf);
    return ret;
}
