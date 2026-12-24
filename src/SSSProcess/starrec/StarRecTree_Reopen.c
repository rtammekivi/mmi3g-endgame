/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

void *internStarRec_PAL_realloc(void *p, int size);
int StarRecTree_Reopen(struct StarRecTree *tree) __asm__("FUN_08101650");

int StarRecTree_Reopen(struct StarRecTree *const tree)
{
    int ret = 0;
    struct StarRecCand *cands;
    struct StarRecLink *links;
    int *words;
    int i, k, count, n, word;

    if (tree->used == 0) {
        ret = 0xcc82;
    } else if (tree->used == 2) {
        if (tree->maxLinks > 0) {
            tree->cands = internStarRec_PAL_calloc(tree->maxLinks, sizeof(struct StarRecCand));
            cands = tree->cands;
            if (cands == 0) {
                ret = 0xcc10;
            } else {
                count = 0;
                tree->maxCands = tree->maxLinks;
                links = tree->links;
                words = tree->words;
                for (i = 0; i < tree->maxNodes; i++)
                    words[i] = -1;
                for (i = 0; i < tree->maxLinks; i++) {
                    cands[i].rule = -1;
                    cands[i].end = -1;
                }
                for (word = 0; word <= tree->f64; word++) {
                    i = word;
                    k = links[word].word;
                    while (k != -1) {
                        n = count++;
                        cands[n].rule = word;
                        cands[n].end = words[k];
                        words[k] = n;
                        i = links[i].next;
                        k = i == -1 ? -1 : links[i].word;
                    }
                }
                tree->ncands = count;
                if (count < tree->maxCands) {
                    if (count == 0) {
                        internStarRec_PAL_free(tree->cands);
                        tree->cands = 0;
                    } else {
                        void *p = internStarRec_PAL_realloc(cands, count * sizeof(struct StarRecCand));

                        if (p != 0)
                            tree->cands = p;
                        else
                            ret = 0xcc10;
                    }
                    tree->maxCands = count;
                }
            }
            tree->maxLinks = 0;
            internStarRec_PAL_free(tree->links);
            tree->links = 0;
            internStarRec_PAL_free(tree->marks);
            tree->marks = 0;
        }
        tree->used = 1;
    }
    return ret;
}
