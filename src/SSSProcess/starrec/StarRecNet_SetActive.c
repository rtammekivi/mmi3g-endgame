/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

void StarRecNet_SetActive(struct StarRecNet *net, int active)
{
    int n = net->nwords;
    unsigned char *flags = net->flags;
    char *states;
    int i;

    if (active) {
        for (i = 0; i < n; i++)
            flags[i] |= 1;
    } else {
        states = net->states;
        for (i = 0; i < n && states[i] == 1; i++)
            flags[i] |= 1;
        for (; i < n; i++)
            flags[i] &= ~1;
    }
}
