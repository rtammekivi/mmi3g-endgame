#include "sse.h"

extern int create_ctx(SSE **ph, int a, int b, int c, int d);

int sseCreate(SSE **ph, char *errbuf)
{
    int ret = create_ctx(ph, 0, 0, 0, 0);
    if (ph != 0 && *ph != 0 && ret != 0x104)
        sseGetErrorMessage(*ph, errbuf);
    return ret;
}
