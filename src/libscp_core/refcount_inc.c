#include "scp.h"

typedef struct Counted {
    int a[5];
    int count;
} Counted;

int sCounted_Inc(Counted *c) __asm__("FUN_00034e04");

int sCounted_Inc(Counted *c)
{
    int ret = 1;
    int next;

    if (c != NULL) {
        ret = c->count;
        next = ret + 1;
        c->count = next;
        if (next <= 0) {
            c->count = 1;
        }
    }
    return ret;
}
