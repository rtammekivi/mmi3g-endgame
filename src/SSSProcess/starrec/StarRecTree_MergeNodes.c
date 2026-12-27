/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

struct StarRecRoot {
    int node;
    int f4;
};

void StarRecCodes_Rotate(short *codes, int lo, int mid, int hi) __asm__("FUN_0810180c");
int StarRecTree_MergeNodes(struct StarRecTree *tree, int to, int from, int *freeNode) __asm__("FUN_08101940");

static inline void StarRecCodes_Join(struct StarRecTree *tree, int a, int b)
{
    short *codes = tree->syms;
    int i;
    int shift;
    int first;
    int lenB;
    struct StarRecNode *nodes;
    int second;
    int lenA;
    int ordered;
    int gap;
    int end;

    ordered = 1;
    nodes = tree->nodes;
    first = nodes[a].sym;
    second = nodes[b].sym;
    if (second < first) {
        first = second;
        ordered = 0;
        second = nodes[a].sym;
    }
    lenA = StarRecCodes_Length(codes + first);
    lenB = StarRecCodes_Length(codes + second);
    if (first + lenA != second) {
        end = first + lenA;
        gap = second - end;
        if (ordered) {
            if (lenA < lenB) {
                StarRecCodes_Rotate(codes, first, end, second);
                shift = -lenA;
                first += gap;
            } else {
                StarRecCodes_Rotate(codes, end, second, second + lenB);
                shift = lenB;
            }
        } else {
            StarRecCodes_Rotate(codes, first, second, second + lenB);
            shift = lenB;
        }
        for (i = 0; i < tree->nnodes; i++) {
            if (end <= nodes[i].sym && nodes[i].sym < second)
                nodes[i].sym += shift;
        }
    } else if (!ordered) {
        StarRecCodes_Rotate(codes, first, second, second + lenB);
    }
    if (ordered)
        second = first + lenA - 1;
    else
        second = first + lenB - 1;
    codes[second] = ~codes[second];
    nodes[a].sym = first;
}

int StarRecTree_MergeNodes(struct StarRecTree *tree, int to, int from, int *freeNode)
{
    int i;
    struct StarRecNode *nodes;
    int node;
    struct StarRecRoot *roots;

    if (tree->words[to] <= 0) {
        nodes = tree->nodes;
        roots = (struct StarRecRoot *)tree->links;
        StarRecCodes_Join(tree, to, from);
        i = nodes[from].child;
        nodes[to].child = i;
        for (; i != -1; i = nodes[i].next)
            nodes[i].prev = to;
        for (i = 0; i < tree->nlinks; i++)
            if (roots[i].node == from)
                roots[i].node = to;
        tree->words[to] = tree->words[from];
        nodes[from].next = *freeNode;
        *freeNode = from;
    }
    return 0;
}
