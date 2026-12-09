#include "scp.h"

typedef struct Ring {
    int a[3];
    unsigned int count;
} Ring;

int sRing_Next(Ring *r, unsigned int *index) __asm__("FUN_00024ad0");

int sRing_Next(Ring *r, unsigned int *index)
{
    int ret = 0;

    if (r == NULL || index == NULL) {
        ret = 2;
    } else if (*index < r->count - 1) {
        *index = *index + 1;
    } else {
        *index = 0;
    }
    return ret;
}
