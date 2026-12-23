/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

void *internStarRec_PAL_realloc(void *p, int size);
int StarRecTree_Finish(struct StarRecTree *tree) __asm__("FUN_081014a0");

int StarRecTree_Finish(struct StarRecTree *tree)
{
    struct StarRecNode *nodes;
    struct StarRecLink *links;
    struct StarRecCand *cands;
    int *words;
    int i, n, node, max, count, used;

    if (tree->used == 2)
        return 0;
    if (tree->used == 0)
        return 0xcc82;
    if (tree->maxSyms > tree->nsyms) {
        tree->maxSyms = tree->nsyms;
        tree->syms = internStarRec_PAL_realloc(tree->syms, tree->nsyms * sizeof(short));
    }
    if (tree->maxNodes > tree->nnodes) {
        tree->maxNodes = tree->nnodes;
        tree->nodes = internStarRec_PAL_realloc(tree->nodes, tree->nnodes * sizeof(struct StarRecNode));
        tree->words = internStarRec_PAL_realloc(tree->words, tree->nnodes * sizeof(int));
    }
    tree->marks = internStarRec_PAL_calloc(tree->maxNodes, 1);
    nodes = tree->nodes;
    n = 0;
    if (tree->maxNodes > 0) {
        for (node = tree->root; node >= 0; node = nodes[node].next)
            n++;
    }
    tree->f28 = n;
    used = tree->f64 + 1;
    max = tree->maxLinks;
    if (max < used + tree->ncands) {
        max = used + tree->ncands;
        tree->maxLinks = max;
    }
    tree->nlinks = 0;
    if (max > 0) {
        links = internStarRec_PAL_calloc(max, sizeof(struct StarRecLink));
        if (links == 0)
            return 0xcc10;
        for (i = 0; i < max; i++) {
            links[i].next = -1;
            links[i].word = -1;
        }
        count = tree->maxNodes;
        words = tree->words;
        cands = tree->cands;
        for (i = 0; i < count; i++) {
            int k;

            if (words[i] != -1) {
                k = words[i];
                do {
                    int link = cands[k].rule;

                    if (links[link].word != -1) {
                        while (links[link].next != -1)
                            link = links[link].next;
                        links[link].next = used++;
                        link = links[link].next;
                    }
                    links[link].word = i;
                    k = cands[k].end;
                } while (k != -1);
            }
            for (node = nodes[i].child; node != -1; node = nodes[node].next)
                nodes[node].prev = i;
        }
    } else {
        links = 0;
    }
    tree->links = links;
    tree->nlinks = used;
    if (tree->maxLinks > used) {
        tree->maxLinks = used;
        tree->links = internStarRec_PAL_realloc(links, used * sizeof(struct StarRecLink));
    }
    tree->ncands = 0;
    tree->maxCands = 0;
    internStarRec_PAL_free(tree->cands);
    tree->cands = 0;
    tree->used = 2;
    return 0;
}
