/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

void StarRecNet_FreeNames(void **names) __asm__("FUN_081026a8");
void StarRecRules_FreeSlots(struct StarRecRule *rules, int index) __asm__("FUN_08100e50");
void StarRecNet_Free(struct StarRecNet **handle) __asm__("FUN_08103778");

void StarRecNet_Free(struct StarRecNet **handle)
{
    struct StarRecNet *net = *handle;
    struct StarRecTree *tree;
    struct StarRecRule *rules;
    int n;
    int i;

    if (net != 0) {
        StarRecNet_FreeNames(&net->f4);
        STARREC_FREE(net->f48);
        STARREC_FREE(net->flags);
        tree = net->tree;
        if (tree != 0) {
            STARREC_FREE(tree->words);
            STARREC_FREE(tree->cands);
            STARREC_FREE(tree->marks);
        }
        STARREC_FREE(net->tree);
        StarRecNet_FreeHistory(net);
        n = net->nlocal + net->nglobal + net->nshared;
        rules = net->rules;
        if (rules != 0) {
            for (i = 0; i < n; i++) {
                StarRecTree_Free(&rules[i].tree);
                StarRecRules_FreeSlots(rules, i);
                STARREC_FREE(rules[i].scores);
                STARREC_FREE(rules[i].order);
                STARREC_FREE(net->hist[i]);
            }
        }
        STARREC_FREE(net->rules);
        STARREC_FREE(net->hist);
        STARREC_FREE(net->cands);
        STARREC_FREE(net->ranges);
        STARREC_FREE(net->f100);
        STARREC_FREE(*handle);
    }
}
