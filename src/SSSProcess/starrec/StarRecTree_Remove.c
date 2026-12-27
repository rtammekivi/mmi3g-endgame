/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

void *internStarRec_PAL_realloc(void *p, int size);
void internStarRec_PAL_free(void *p);
void *StarRec_PAL_memmove(void *dst, const void *src, int size);
int StarRecTree_Finish(struct StarRecTree *tree) __asm__("FUN_081014a0");
int StarRecTree_Reopen(struct StarRecTree *tree) __asm__("FUN_08101650");
int StarRecTree_MergeNodes(struct StarRecTree *tree, int node, int child, int *freed) __asm__("FUN_08101940");
int StarRecTree_Remove(struct StarRecTree *tree, int rule) __asm__("FUN_08101af4");

int StarRecTree_Remove(struct StarRecTree *tree, int rule)
{
    int freed;
    int reopen = 0;
    int err = 0;
    int cur, used;
    struct StarRecLink *links;
    int *counts;
    void *p;
    int extra;
    int limit;
    int next;
    int k;
    int j;
    int link;
    int i;
    int successor;

    if (rule < 0 || rule > tree->f64)
        err = 0xcc84;
    switch ((unsigned int)tree->used) {
    case 0:
        err = 0xcc82;
        break;
    case 1:
        err = StarRecTree_Finish(tree);
        reopen = 1;
        break;
    case 2:
        break;
    default:
        err = 0xcc85;
        break;
    }
    if (err == 0 && tree->links[rule].word == -1)
        err = 0xcc84;
    if (err == 0) {
        cur = rule;
        links = tree->links;
        used = 0;
        counts = tree->words;
        for (i = 0; i < tree->nnodes; i++)
            counts[i] = 0;
        for (i = 0; i < tree->nlinks; i++) {
            if (links[i].word != -1)
                counts[links[i].word]++;
        }
        link = links[cur].word;
        while (link != -1 && err == 0) {
            int id = link;
            int *refs = tree->words;
            int ret;

            freed = -1;
            ret = 0;
            if (--refs[id] == 0) {
                struct StarRecNode *nodes = tree->nodes;
                int child = nodes[id].child;

                if (child != -1) {
                    if (nodes[child].next == -1)
                        ret = StarRecTree_MergeNodes(tree, id, child, &freed);
                } else {
                    int first = nodes[id].sym;
                    short *syms = tree->syms + first;
                    int count = StarRecCodes_Length(syms);
                    int i, parent, next, prev;

                    StarRec_PAL_memmove(syms, syms + count, (tree->nsyms - (first + count)) * sizeof(short));
                    for (i = 0; i < tree->nnodes; i++) {
                        if (nodes[i].sym > first)
                            nodes[i].sym -= count;
                    }
                    tree->nsyms -= count;
                    ret = 0;
                    freed = id;
                    if (tree->root == id) {
                        tree->root = nodes[id].next;
                        nodes[id].next = -1;
                    } else if ((parent = nodes[id].prev) != -1 && id == nodes[parent].child) {
                        next = nodes[id].next;
                        nodes[parent].child = next;
                        if (next != -1 && nodes[next].next == -1)
                            ret = StarRecTree_MergeNodes(tree, parent, next, &freed);
                        nodes[id].next = -1;
                    } else {
                        if (nodes[id].prev == -1)
                            prev = tree->root;
                        else
                            prev = nodes[nodes[id].prev].child;
                        while (id != nodes[prev].next)
                            prev = nodes[prev].next;
                        nodes[prev].next = nodes[id].next;
                        if (nodes[id].prev != -1 && prev == nodes[nodes[id].prev].child && nodes[id].next == -1)
                            ret = StarRecTree_MergeNodes(tree, nodes[id].prev, prev, &freed);
                        else
                            nodes[id].next = -1;
                    }
                }
            }
            if (ret == 0 && freed != -1) {
                int first = freed;
                struct StarRecNode *nodes = tree->nodes;
                struct StarRecLink *links;
                int count = 0;
                int i, next, last, prev;

                links = tree->links;
                for (i = first; i != -1; i = nodes[i].next) {
                    nodes[i].child = -2;
                    count++;
                }
                last = tree->nnodes - 1;
                for (i = first; i != -1; i = next) {
                    next = nodes[i].next;
                    if (i < tree->nnodes - count) {
                        prev = -1;
                        while (nodes[last].child == -2)
                            last--;
                        memcpy(&nodes[i], &nodes[last], sizeof(struct StarRecNode));
                        tree->words[i] = tree->words[last];
                        if (nodes[last].prev == -1) {
                            if (tree->root == last)
                                tree->root = i;
                            else
                                prev = tree->root;
                        } else {
                            if (last == nodes[nodes[last].prev].child)
                                nodes[nodes[last].prev].child = i;
                            else
                                prev = nodes[nodes[last].prev].child;
                        }
                        if (prev != -1) {
                            while (last != nodes[prev].next)
                                prev = nodes[prev].next;
                            nodes[prev].next = i;
                        }
                        for (prev = nodes[last].child; prev != -1; prev = nodes[prev].next)
                            nodes[prev].prev = i;
                        for (prev = 0; prev < tree->nlinks; prev++) {
                            if (last == links[prev].word)
                                links[prev].word = i;
                        }
                        last--;
                    }
                }
                if (count > 0) {
                    for (i = tree->nnodes - count; i < tree->nnodes; i++) {
                        nodes[i].next = i + 1;
                        nodes[i].prev = -1;
                        nodes[i].child = -1;
                        tree->words[i] = -1;
                    }
                    nodes[tree->nnodes - 1].next = tree->f20;
                    tree->nnodes -= count;
                    tree->f20 = tree->nnodes;
                }
                ret = 0;
            }
            err = ret;
            used++;
            cur = links[cur].next;
            if (cur == -1)
                link = -1;
            else
                link = links[cur].word;
        }
        if (err == 0) {
            if (tree->nnodes < tree->maxNodes) {
                if (tree->nnodes == 0) {
                    internStarRec_PAL_free(tree->nodes);
                    tree->nodes = 0;
                    internStarRec_PAL_free(tree->words);
                    tree->words = 0;
                    internStarRec_PAL_free(tree->marks);
                    tree->marks = 0;
                } else {
                    p = internStarRec_PAL_realloc(tree->nodes, tree->nnodes * sizeof(struct StarRecNode));
                    if (p != 0)
                        tree->nodes = p;
                    else
                        err = 0xcc10;
                    p = internStarRec_PAL_realloc(tree->words, tree->nnodes * sizeof(int));
                    if (p != 0)
                        tree->words = p;
                    else
                        err = 0xcc10;
                    p = internStarRec_PAL_realloc(tree->marks, tree->nnodes);
                    if (p != 0)
                        tree->marks = p;
                    else
                        err = 0xcc10;
                }
                tree->maxNodes = tree->nnodes;
            }
            for (i = 0; i < tree->maxNodes; i++)
                tree->words[i] = -1;
            if (tree->nsyms < tree->maxSyms) {
                if (tree->nsyms == 0) {
                    internStarRec_PAL_free(tree->syms);
                    tree->syms = 0;
                } else {
                    p = internStarRec_PAL_realloc(tree->syms, tree->nsyms * sizeof(short));
                    if (p != 0)
                        tree->syms = p;
                    else
                        err = 0xcc10;
                }
                tree->maxSyms = tree->nsyms;
            }
            i = tree->f64;
            if (rule == i) {
                k = rule - 1;
                tree->f64 = -1;
                for (; k >= 0; k--) {
                    if (tree->links[k].word != -1) {
                        tree->f64 = k;
                        k = -1;
                    }
                }
            }
            if (tree->f64 == -1) {
                internStarRec_PAL_free(tree->links);
                tree->links = 0;
                tree->nlinks = 0;
                tree->maxLinks = 0;
            } else if (reopen) {
                for (link = rule; link != -1; link = links[link].next)
                    links[link].word = -1;
            } else {
                extra = used - 1;
                if (i == tree->f64) {
                    link = links[rule].next;
                    links[rule].word = -1;
                    links[rule].next = -1;
                } else {
                    i -= tree->f64;
                    extra += i;
                    for (i = tree->f64 + 1; i < rule; i = successor) {
                        successor = i + 1;
                        links[i].next = successor;
                    }
                    link = tree->f64 + 1;
                }
                if (extra > 0) {
                    limit = tree->maxLinks - extra;
                    for (rule = 0; rule <= tree->f64; rule++) {
                        for (j = rule; j != -1; j = links[j].next) {
                            next = links[j].next;
                            if (next >= limit) {
                                while (link >= limit)
                                    link = links[link].next;
                                links[j].next = link;
                                link = links[link].next;
                                links[links[j].next] = links[next];
                            }
                        }
                    }
                    tree->nlinks = tree->maxLinks - extra;
                    if (tree->nlinks == 0) {
                        internStarRec_PAL_free(tree->links);
                        tree->links = 0;
                    } else {
                        p = internStarRec_PAL_realloc(tree->links, tree->nlinks * sizeof(struct StarRecLink));
                        if (p != 0)
                            tree->links = p;
                        else
                            err = 0xcc10;
                    }
                    tree->maxLinks = tree->nlinks;
                }
            }
            tree->f0 = -1;
            tree->f4 = -1;
        }
    }
    if (reopen == 1) {
        if (err == 0)
            err = StarRecTree_Reopen(tree);
        else if (err == 0xcc84)
            StarRecTree_Reopen(tree);
    }
    return err;
}
