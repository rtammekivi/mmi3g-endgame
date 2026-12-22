/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int StarRecNet_SetMaxCands(struct StarRecNet *net, int count)
{
    struct StarRecTree *tree = net->tree;
    struct StarRecRule *rule;
    int n;
    int i;

    internStarRec_PAL_free(tree->cands);
    tree->maxCands = count;
    tree->cands = 0;
    tree->ncands = 0;
    tree->cands = internStarRec_PAL_calloc(count, sizeof(struct StarRecCand));
    if (tree->cands == 0)
        return 0xcc10;
    for (i = 0; i < count; i++)
        tree->cands[i].end = -1;
    StarRecTree_Reset(tree);
    n = net->nlocal + net->nglobal + net->nshared;
    rule = net->rules;
    for (i = 0; i < n; i++) {
        if (rule[i].tree != 0)
            StarRecTree_Reset(rule[i].tree);
    }
    net->f88 = 0;
    return 0;
}
