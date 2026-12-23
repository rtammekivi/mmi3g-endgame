/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

struct SearchNode {
    int f0;
    int code;
    int f8;
    int begin;
    int end;
};

struct SearchArc {
    int from;
    int to;
};

struct SearchNet {
    int count;
    struct SearchNode *nodes;
    int narcs;
    struct SearchArc *arcs;
    int f16;
    int f20;
    int f24;
};

struct StarRecSpanSet {
    int f0;
    struct StarRecSpan *spans;
    int f8[3];
    unsigned short *header;
    int f24[3];
    struct SearchArc *arcs;
};

extern int d_0817fe14;

void StarRecNet_FreeNames(void **names) __asm__("FUN_081026a8");
void Phones_AddLength(struct StarRecTree *tree, struct StarRecSpanSet *spans, int *nodes, int *arcs)
    __asm__("FUN_081026ec");
void SearchNet_Link(void *models, struct StarRecNet *net, struct StarRecTree *tree, struct StarRecSpanSet *spans,
                    struct SearchNet *search, int node, int base) __asm__("FUN_08102870");
int StarRecNet_Build(void *models, struct StarRecNet *net, struct StarRecSpanSet *spans) __asm__("FUN_08102fdc");
void *internStarRec_PAL_realloc(void *p, int size);

int StarRecNet_Build(void *models, struct StarRecNet *net, struct StarRecSpanSet *set)
{
    struct StarRecTree *tree = net->tree;
    int err = 0;
    struct SearchNet *search;
    struct SearchNode *node;
    unsigned short *header;
    int count;
    int narcs;
    struct StarRecNode *nodes;
    short *syms;
    char *marks;
    int nrules;
    struct StarRecRule *rules;
    short *starts;
    struct StarRecSpan *spans;
    struct SearchArc *arcs;
    struct SearchArc *links;
    int k;
    int i;
    int n;
    int end;
    short pos;

    StarRecNet_FreeNames(&net->f4);
    net->f4 = internStarRec_PAL_calloc(1, sizeof(struct SearchNet));
    search = net->f4;
    if (net->f4 == 0)
        return 0xcc10;
    nodes = tree->nodes;
    syms = tree->syms;
    marks = tree->marks;
    spans = set->spans;
    header = set->header;
    links = set->arcs;
    starts = net->f48;
    nrules = net->nlocal + net->nglobal + net->nshared;
    rules = net->rules;
    count = 1;
    narcs = 0;
    Phones_AddLength(tree, set, &count, &narcs);
    for (i = 0; i < nrules; i++) {
        if (rules[i].tree != 0)
            Phones_AddLength(rules[i].tree, set, &count, &narcs);
    }
    node = search->nodes = internStarRec_PAL_calloc(count + 1, sizeof(struct SearchNode));
    arcs = search->arcs = internStarRec_PAL_calloc(narcs, sizeof(struct SearchArc));
    if (node == 0 || arcs == 0)
        return 0xcc10;
    search->f20 = 0;
    search->narcs = StarRecNodes_GetLength(tree->root, nodes, marks, syms, (struct StarRecSpans *)set) - 1;
    for (i = 0; i < nrules; i++) {
        struct StarRecTree *sub = rules[i].tree;

        if (sub != 0)
            search->narcs += StarRecNodes_GetLength(sub->root, sub->nodes, sub->marks, sub->syms, (struct StarRecSpans *)set);
    }
    node->f8 = 0;
    node->f0 = 0;
    header++;
    node->code = *header++;
    do {
        node->begin = header[0];
        end = header[1];
        node->end = end;
    } while (d_0817fe14 != 0);
    search->count = 1;
    n = tree->root;
    narcs = 0;
    pos = 0;
    k = 0;
    while (n >= 0) {
        if (k == 0)
            *starts++ = pos;
        if (marks == 0 || marks[n] != 0) {
            int sym = syms[nodes[n].sym];
            struct StarRecSpan *span;
            int a;
            int b;

            if (sym < 0)
                sym = ~sym;
            span = &spans[sym];
            b = span[1].begin;
            a = span->begin;
            if (a == b) {
                pos++;
                if (search->count > 1) {
                    arcs[narcs].from = search->count;
                    arcs[narcs].to = end;
                    narcs++;
                }
            } else {
                pos += b - a;
                if (search->count == 1)
                    a++;
                for (; a < b; a++) {
                    arcs[narcs].from = links[a].from + search->count;
                    arcs[narcs].to = end;
                    narcs++;
                }
            }
            SearchNet_Link(models, net, tree, set, search, n, pos);
        }
        n = nodes[n].next;
        if (n < 0) {
            int found = 0;

            tree = 0;
            while (!found && k < nrules) {
                *starts++ = pos;
                tree = rules[k++].tree;
                if (tree != 0 && tree->root >= 0)
                    found = 1;
            }
            if (tree != 0) {
                nodes = tree->nodes;
                syms = tree->syms;
                marks = tree->marks;
                n = tree->root;
            }
        }
    }
    *starts = pos;
    if (search->narcs > 0) {
        arcs = internStarRec_PAL_realloc(arcs, search->narcs * sizeof(struct SearchArc));
        if (arcs == 0)
            return 0xcc10;
        search->arcs = arcs;
    } else {
        internStarRec_PAL_free(search->arcs);
        search->arcs = 0;
    }
    return err;
}
