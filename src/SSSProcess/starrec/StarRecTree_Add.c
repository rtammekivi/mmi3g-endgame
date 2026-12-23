/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

void *internStarRec_PAL_realloc(void *p, int size);
int StarRecTree_Add(struct StarRecTree *tree, int count, int *codes, int rule) __asm__("FUN_08100f74");

int StarRecTree_Add(struct StarRecTree *tree, int count, int *codes, int rule)
{
    char name[] = "lex_AddWord";
    short *syms = tree->syms;
    struct StarRecNode *nodes = tree->nodes;
    struct StarRecCand *cands = tree->cands;
    int *words = tree->words;
    int id;
    int pos = 0;
    int code = 0;
    int node, parent, head, i;

    if (tree->used != 1)
        return -3;
    id = -1;
    if (tree->f64 < rule)
        tree->f64 = rule;
    if (count == 0)
        return -1;
    if (tree->ncands >= tree->maxCands) {
        int i;
        int size = tree->ncands + 10;
        cands = internStarRec_PAL_realloc(tree->cands, size * sizeof(struct StarRecCand));
        if (cands == 0)
            return -2;
        for (i = tree->maxCands; i < size; i++)
            cands[i].end = -1;
        tree->maxLinks = size;
        tree->maxCands = size;
        tree->cands = cands;
    }
    if (tree->nnodes + 2 >= tree->maxNodes) {
        int i;
        int size = tree->nnodes + (tree->maxCands - tree->ncands) * 2 + 2;
        nodes = internStarRec_PAL_realloc(tree->nodes, size * sizeof(struct StarRecNode));
        if (nodes == 0)
            return -2;
        tree->nodes = nodes;
        words = internStarRec_PAL_realloc(tree->words, size * sizeof(int));
        if (words == 0)
            return -2;
        tree->words = words;
        i = tree->maxNodes;
        goto check;
        do {
            nodes[i].child = -1;
            nodes[i].prev = -1;
            nodes[i].next = i + 1;
            words[i] = 0;
            i++;
        check:;
        } while (i < size);
        tree->maxNodes = size;
    }
    if (tree->nsyms + count >= tree->maxSyms) {
        int i;
        int size = tree->nsyms + count * (tree->maxCands - tree->ncands + 1);
        syms = internStarRec_PAL_realloc(tree->syms, size * sizeof(short));
        if (syms == 0)
            return -2;
        for (i = tree->maxSyms; i < size; i++)
            syms[i] = 0;
        tree->maxSyms = size;
        tree->syms = syms;
    }
    if (tree->nnodes == 0) {
        head = tree->root = tree->f20;
        tree->f20 = nodes[head].next;
        tree->nnodes = 1;
        nodes[head].sym = pos;
        nodes[head].next = -1;
        for (i = 0; i < count - 1; i++)
            syms[pos++] = codes[i];
        syms[pos++] = ~codes[i];
        tree->nsyms = pos;
        words[head] = id = tree->ncands++;
        cands[id].rule = rule;
        tree->f0 = codes[0];
        tree->f4 = head;
        return id;
    }
    if (tree->f0 <= codes[0] && tree->f0 >= 0)
        node = tree->f4;
    else
        node = tree->root;
    tree->f0 = codes[0];
    parent = -1;
    while (count > 0) {
        int found = 0;
        int prev = -1;
        short first = codes[0];
        int last = 0;

        while (node >= 0) {
            pos = nodes[node].sym;
            code = syms[pos];
            last = (unsigned int)code >> 31;
            if (last)
                code = ~code;
            if (code == first) {
                found = 1;
                break;
            }
            if (code > first)
                break;
            prev = node;
            node = nodes[node].next;
        }
        if (found) {
            if (parent == -1)
                tree->f4 = node;
            parent = node;
            i = 1;
            pos++;
            while (!last && i < count) {
                code = syms[pos];
                last = (unsigned int)code >> 31;
                if (last)
                    code = ~code;
                if (code != codes[i]) {
                    last = 0;
                    break;
                }
                i++;
                pos++;
            }
            if (last) {
                if (i >= count) {
                    int k = words[node];

                    if (k == -1) {
                        id = tree->ncands++;
                        words[node] = id;
                        cands[id].rule = rule;
                        return id;
                    } else {
                        while (cands[k].rule != rule) {
                            if (cands[k].end == -1) {
                                id = tree->ncands++;
                                cands[k].end = id;
                                cands[id].rule = rule;
                                break;
                            }
                            k = cands[k].end;
                        }
                    }
                    return id;
                }
            } else if (i != count) {
                int leaf;

                head = tree->f20;
                node = nodes[head].next;
                tree->f20 = nodes[node].next;
                tree->nnodes += 2;
                nodes[node].next = -1;
                if (code < codes[i]) {
                    prev = node;
                    node = head;
                } else {
                    prev = head;
                }
                nodes[node].child = nodes[parent].child;
                nodes[parent].child = head;
                words[node] = words[parent];
                words[parent] = -1;
                nodes[node].sym = pos;
                pos--;
                syms[pos] = ~syms[pos];
                pos = nodes[prev].sym = tree->nsyms;
                for (; i < count - 1; i++)
                    syms[pos++] = codes[i];
                syms[pos++] = ~codes[i];
                tree->nsyms = pos;
                id = tree->ncands++;
                words[prev] = id;
                cands[id].rule = rule;
                break;
        } else {
            head = tree->f20;
            tree->f20 = nodes[head].next;
            tree->nnodes++;
            nodes[head].next = -1;
            nodes[head].child = nodes[parent].child;
            words[head] = words[parent];
            nodes[parent].child = head;
            nodes[head].sym = pos;
            pos--;
            syms[pos] = ~syms[pos];
            id = tree->ncands++;
            words[parent] = id;
            cands[id].rule = rule;
            break;
        }
        } else {
            head = tree->f20;
            tree->f20 = nodes[head].next;
            tree->nnodes++;
            if (parent == -1)
                tree->f4 = head;
            if (prev == -1) {
                if (parent == -1) {
                    node = tree->root;
                    tree->root = head;
                } else {
                    node = nodes[parent].child;
                    nodes[parent].child = head;
                }
            } else {
                node = nodes[prev].next;
                nodes[prev].next = head;
            }
            nodes[head].next = node;
            pos = nodes[head].sym = tree->nsyms;
            for (i = 0; i < count - 1; i++)
                syms[pos++] = codes[i];
            syms[pos++] = ~codes[i];
            tree->nsyms = pos;
            id = tree->ncands++;
            words[head] = id;
            cands[id].rule = rule;
            return id;
        }
        codes += i;
        count -= i;
        node = nodes[node].child;
    }
    return id;
}
