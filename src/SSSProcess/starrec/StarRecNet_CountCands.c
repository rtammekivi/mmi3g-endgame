/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int StarRecNet_CountCands(struct StarRecNet *net, int rule) __asm__("FUN_081021c4");

int StarRecNet_CountCands(struct StarRecNet *net, int rule)
{
    struct StarRecTree *tree;
    struct StarRecLink *links;
    int n = 0;
    int i;
    int end;
    int first;
    int link;
    int index;
    int node;

    if (rule >= net->nplain) {
        rule -= net->nplain;
        node = net->cands[rule].node;
        end = net->cands[rule].end;
        index = net->cands[rule].rule;
        if (end == -1)
            end = net->ranges[index].count;
        first = net->ranges[index].first;
        tree = net->rules[index].tree;
        if (tree != 0) {
            links = tree->links;
            for (i = node; i < end; i++) {
                if (net->flags[first + i] == 3) {
                    link = i;
                    if (link < tree->nlinks) {
                        for (; link != -1; link = links[link].next)
                            n++;
                    }
                }
            }
        }
    }
    return n;
}
