/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

void *StarRec_PAL_memcpy(void *dst, const void *src, int size);
int StarRecNet_GrowRule(struct StarRecNet *net, int rule, int count) __asm__("FUN_081034c0");

int StarRecNet_GrowRule(struct StarRecNet *net, int rule, int count)
{
    int err = 0;
    int n;
    int old;
    int extra;
    int i;
    int pos;
    int size;
    int first;
    int oldSlots;
    int newSize;
    unsigned char *flags;
    void *scores;
    struct StarRecHist *hist;

    if (net->ranges[rule].f4 != 0 && net->ranges[rule].count <= count) {
        old = net->ranges[rule].count;
        n = net->nlocal + net->nglobal + net->nshared;
        extra = count - old;
        net->ntotal += extra;
        net->ranges[rule].count += extra;
        flags = internStarRec_PAL_malloc(net->ntotal);
        if (flags == 0) {
            STARREC_FREE(flags);
            err = -1;
        } else {
            StarRec_PAL_memcpy(flags, net->flags, net->nplain);
        }
        pos = net->nplain;
        for (i = 0; i < n; i++) {
            if (i < rule) {
                size = net->ranges[i].count;
                first = net->ranges[i].first;
                if (size > 0) {
                    if (flags != 0) {
                        StarRec_PAL_memcpy(flags + pos, net->flags + first, size);
                        pos += size;
                    }
                }
            } else if (i == rule) {
                net->ranges[rule].first = pos;
                if (flags != 0) {
                    if (old > 0) {
                        StarRec_PAL_memcpy(flags + pos, net->flags + pos, old);
                        pos += old;
                    }
                    size = extra;
                    StarRec_PAL_memset(flags + pos, 1, size);
                    pos += size;
                }
            } else if (i > rule) {
                size = net->ranges[i].count;
                if (size > 0) {
                    first = net->ranges[i].first;
                    net->ranges[i].first = pos;
                    if (flags != 0) {
                        StarRec_PAL_memcpy(flags + pos, net->flags + first, size);
                        pos += size;
                    }
                }
            }
        }
        internStarRec_PAL_free(net->flags);
        net->flags = flags;
        if (old < net->ranges[rule].count) {
            newSize = net->ranges[rule].count;
            oldSlots = net->rules[rule].nslots;
            scores = internStarRec_PAL_calloc(newSize, 4);
            if (scores == 0) {
                err = -1;
            } else {
                if (net->rules[rule].scores != 0) {
                    StarRec_PAL_memcpy(scores, net->rules[rule].scores, oldSlots * 4);
                    STARREC_FREE(net->rules[rule].scores);
                }
                net->rules[rule].scores = scores;
                net->rules[rule].nslots = newSize;
            }
            hist = internStarRec_PAL_calloc(newSize, 8);
            if (hist == 0) {
                err = -1;
            } else {
                if (net->hist[rule] != 0) {
                    StarRec_PAL_memcpy(hist, net->hist[rule], old * 4);
                    STARREC_FREE(net->hist[rule]);
                }
                net->hist[rule] = hist;
            }
        }
        size = net->f24 - net->nplain;
        net->f12 = net->ntotal + size;
    }
    return err;
}
