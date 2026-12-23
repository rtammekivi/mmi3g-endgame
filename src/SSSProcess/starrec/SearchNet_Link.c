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

struct SearchState {
    unsigned short arc;
    unsigned short code;
    unsigned short begin;
    unsigned short end;
};

struct SearchSpan {
    unsigned short state;
    unsigned short begin;
    unsigned short refs;
};

struct StarRecSpanSet {
    int f0;
    struct SearchSpan *spans;
    int f8[3];
    struct SearchState *states;
    int f24;
    struct SearchArc *pairs;
    int f32;
    struct SearchArc *arcs;
};

struct SearchModels {
    int f0[63];
    struct SearchArc *words;
};

extern int d_0817fe14;

void SearchNet_Link(struct SearchModels *models, struct StarRecNet *net, struct StarRecTree *tree,
                    struct StarRecSpanSet *set, struct SearchNet *search, int node, short base) __asm__("FUN_08102870");

void SearchNet_Link(struct SearchModels *models, struct StarRecNet *net, struct StarRecTree *tree,
                    struct StarRecSpanSet *set, struct SearchNet *search, int node, short base)
{
    struct StarRecNode *nodes = tree->nodes;
    char *marks = tree->marks;
    short *syms = tree->syms;
    int *words = tree->words;
    struct SearchNode *snodes = search->nodes;
    struct SearchArc *sarcs = search->arcs;
    struct SearchSpan *spans = set->spans;
    struct SearchState *states = set->states;
    struct SearchArc *pairs = set->pairs;
    struct SearchArc *links = set->arcs;
    short *p = &syms[nodes[node].sym];
    int next;
    int begin;
    int i;
    int count;
    int n;
    int from;
    int to;
    int nwords;
    int start;
    int tail;
    int refs;
    int narcs;
    int sym;
    int len;
    int nlen;
    int nchild;
    int j;
    int k;
    int a;
    int b;
    int m;
    int w;

    next = 0;
    i = 0;
    n = 0;
    from = 0;
    refs = 0;
    count = search->count;
    start = count;
    narcs = search->narcs;
    do {
        sym = *p++;
        if (sym >= 0) {
            next = *p;
            if (next < 0)
                next = ~next;
            begin = spans[next].begin;
            nlen = spans[next + 1].begin - begin;
            if (nlen == 0)
                nlen = 1;
            nwords = 0;
        } else {
            sym = ~sym;
            refs = spans[sym].refs;
            nwords = words[node] + 1;
            nchild = 0;
            nlen = 0;
            from = nodes[node].child;
            begin = -1;
            for (; from >= 0; from = nodes[from].next) {
                if (marks == 0 || marks[from] != 0) {
                    nchild++;
                    i = from;
                    p = &syms[nodes[from].sym];
                    next = *p;
                    if (next < 0)
                        next = ~next;
                    begin = spans[next].begin;
                    len = spans[next + 1].begin - begin;
                    if (len == 0)
                        len = 1;
                    nlen += len;
                }
            }
            if (nchild == 1)
                node = i;
            else
                next = -1;
            if (nwords > 0 && nchild > 0)
                start = count;
        }
        a = spans[sym].state;
        len = spans[sym + 1].state - a;
        if (marks[node] == 2) {
            if (sym == 0) {
                search->f16 = count + len;
            } else {
                if (search->f20 == 0)
                    search->f20 = count;
                search->f24 = count + len;
            }
        }
        tail = 0;
        for (i = 0; i < len; i++) {
            snodes[count + i].f0 = narcs;
            snodes[count + i].code = states[a + i].code;
            do {
                snodes[count + i].begin = states[a + i].begin;
                to = states[a + i].end;
                snodes[count + i].end = to;
            } while (d_0817fe14 != 0);
            b = states[a + i].arc;
            n = states[a + i + 1].arc - b;
            j = 0;
            if (n > 0) {
                for (; j < n; j++) {
                    sarcs[narcs + j].from = (from = pairs[b + j].from) + count;
                    to = pairs[b + j].to;
                    sarcs[narcs + j].to = to;
                }
            } else {
                from = i + 1;
            }
            if (from == len) {
                snodes[count + i].f8 = nwords;
                if (nwords > 1) {
                    for (w = nwords - 1; w >= 0; w = net->tree->cands[w].end) {
                        int id = net->tree->cands[w].rule;
                        int entry = net->tree->cands[w].node;
                        int rule = models->words[id].from;

                        if (rule >= net->nplain) {
                            int found = 0;
                            int range = net->cands[rule - net->nplain].rule;

                            if (net->hist != 0 && net->hist[range] != 0) {
                                struct StarRecHist *hist = &net->hist[range][entry];

                                while (!found && hist != 0) {
                                    if (hist->count == 0) {
                                        hist->count = base;
                                        found = 1;
                                    } else if (hist->count == base) {
                                        found = 1;
                                    } else {
                                        if (hist->list == 0)
                                            hist->list = internStarRec_PAL_calloc(1, sizeof(struct StarRecHist));
                                        hist = hist->list;
                                    }
                                }
                            }
                        }
                    }
                }
                if (nlen == 0) {
                    if (n > 0)
                        n--;
                    else
                        snodes[count + i].end = 0xfff;
                } else if (nlen > 1) {
                    if (next >= 0) {
                        if (i == len - 1) {
                            k = 1;
                        } else {
                            j--;
                            k = 0;
                        }
                        from += count;
                        n += nlen - 1;
                        for (; j < n; j++, k++) {
                            sarcs[narcs + j].from = links[begin + k].from + from;
                            sarcs[narcs + j].to = to;
                        }
                    } else {
                        from = tail;
                        if (n > 0) {
                            j--;
                            tail = narcs + j;
                        } else {
                            from++;
                        }
                        n += nlen - 1;
                        for (; j < n; j++) {
                            sarcs[narcs + j].from = from++;
                            sarcs[narcs + j].to = to;
                        }
                    }
                }
            }
            narcs += n;
        }
        count += i;
    } while (next >= 0);
    search->count = count;
    search->narcs = narcs;
    if (nlen == 0) {
        if (nwords > 0 && snodes[start].f8 == 0)
            snodes[start].f8 = -nwords;
        return;
    }
    node = nodes[node].child;
    narcs -= n;
    if (refs == 1) {
        int arc = narcs;

        for (; node >= 0; node = nodes[node].next) {
            if (marks == 0 || marks[node] != 0) {
                next = syms[nodes[node].sym];
                if (next < 0)
                    next = ~next;
                nlen = spans[next + 1].begin;
                i = search->count;
                k = spans[next].begin;
                if (k == nlen) {
                    if (i > count)
                        sarcs[arc++].from = i;
                } else {
                    if (i == count)
                        k++;
                    for (; k < nlen; k++)
                        sarcs[arc++].from = links[k].from + i;
                }
                SearchNet_Link(models, net, tree, set, search, node, base);
            }
        }
    } else {
        for (; node >= 0; node = nodes[node].next) {
            if (marks == 0 || marks[node] != 0) {
                next = syms[nodes[node].sym];
                if (next < 0)
                    next = ~next;
                nlen = spans[next + 1].begin;
                i = search->count;
                k = spans[next].begin;
                if (k == nlen) {
                    m = 0;
                    if (i == count)
                        m = 1;
                    else
                        tail = narcs++;
                    for (; m < refs; m++) {
                        j = sarcs[tail].from;
                        sarcs[tail].from = i;
                        tail = j;
                    }
                } else {
                    for (; k < nlen; k++) {
                        from = links[k].from + i;
                        m = 0;
                        if (i == count) {
                            count--;
                            m = 1;
                        } else {
                            tail = narcs++;
                        }
                        for (; m < refs; m++) {
                            j = sarcs[tail].from;
                            sarcs[tail].from = from;
                            tail = j;
                        }
                    }
                }
                SearchNet_Link(models, net, tree, set, search, node, base);
            }
        }
    }
}
