/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

struct StarRecHistItem {
    int f0;
    struct StarRecHistItem *next;
};

void StarRecNet_FreeHistory(struct StarRecNet *net)
{
    int n = net->nlocal + net->nglobal + net->nshared;
    struct StarRecHist *hist;
    struct StarRecHist *h;
    struct StarRecHistItem *item;
    int i;
    int j;

    if (net->rules != 0 && net->hist != 0) {
        for (i = 0; i < n; i++) {
            if (net->hist[i] != 0) {
                hist = net->hist[i];
                for (j = 0; j < net->ranges[i].count; j++) {
                    h = hist++;
                    h->count = 0;
                    while (h->list != 0) {
                        item = h->list;
                        h->list = item->next;
                        internStarRec_PAL_free(item);
                    }
                }
            }
        }
    }
}
