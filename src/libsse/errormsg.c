#include "sse.h"

typedef struct {
    int magic;
    char pad[0x130];
    char msg[200];
} SseHandle;

int sseGetErrorMessage(SSE *h, char *buf)
{
    SseHandle *p = (SseHandle *)h;
    int ret = 0;
    char *b = buf;

    if (buf == 0)
        ret = 0x101;
    else {
        *buf = ret;
        ret = 0x101;
        if (p != 0) {
            if (p->magic != 0xe6702f && p->magic != 0x14fe042 && p->magic != 0xa96709)
                ret += 4;
            else {
                StarRec_PAL_strncpy(b, p->msg, 200);
                b[199] = 0;
                ret = 0;
            }
        }
    }
    return ret;
}
