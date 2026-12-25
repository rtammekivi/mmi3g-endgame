/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

void StarRecNet_ResetFlags(struct StarRecNet *net, int shared)
{
    int flag = 3;
    int start;
    int end;
    int i;
    unsigned char *flags = net->flags;

    if (!shared) {
        end = net->nlocal;
        start = 0;
    } else {
        start = net->nlocal;
        end = net->nglobal + start + net->nshared;
    }
    StarRec_PAL_memset(flags, flag, net->nplain);
    flag = 1;
    for (i = start; i < end; i++) {
        if (net->ranges[i].count > 0)
            StarRec_PAL_memset(flags + net->ranges[i].first, flag, net->ranges[i].count);
    }
}
