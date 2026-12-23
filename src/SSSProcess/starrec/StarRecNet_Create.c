/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

extern char s_08179f20[], s_08179f28[], s_08179f30[], s_08179f38[];

int StarRec_PAL_strncmp(const char *a, const char *b, int size);
void StarRecDict_ParseWord(struct StarRecDict *dict, int word, int *first, int *last, int *rule) __asm__("FUN_081032d4");
void StarRecNet_Free(struct StarRecNet **handle) __asm__("FUN_08103778");
struct StarRecNet *StarRecNet_Create(struct StarRecDict *dict) __asm__("FUN_08103894");

struct StarRecNet *StarRecNet_Create(struct StarRecDict *dict)
{
    struct StarRecNet *net;
    int rule;
    int first;
    int last;
    struct StarRecTree *tree;
    struct StarRecName *names;
    struct StarRecRule *rules;
    struct StarRecRange *ranges;
    int found = 0;
    int nrules;
    int offset;
    int i;
    int j;

    net = internStarRec_PAL_calloc(1, sizeof(*net));
    if (net == 0)
        return 0;
    if ((tree = net->tree = internStarRec_PAL_calloc(1, sizeof(*tree))) == 0) {
        StarRecNet_Free(&net);
        return 0;
    }
    tree->maxNodes = tree->nnodes = dict->f0;
    tree->marks = internStarRec_PAL_calloc(tree->maxNodes, 1);
    if (tree->marks == 0) {
        StarRecNet_Free(&net);
        return 0;
    }
    tree->words = internStarRec_PAL_calloc(tree->maxNodes, sizeof(int));
    if (tree->words == 0) {
        StarRecNet_Free(&net);
        return 0;
    }
    net->nwords = dict->f32;
    net->nlocal = dict->nlocal;
    net->text = dict->text;
    net->nglobal = dict->nglobal;
    net->nshared = dict->nshared;
    nrules = net->nglobal + net->nshared + net->nlocal;
    names = net->names = dict->names;
    net->f48 = internStarRec_PAL_calloc(dict->f12 + dict->nlocal + dict->nglobal + dict->nshared + 1, 2);
    if (net->f48 == 0) {
        StarRecNet_Free(&net);
        return 0;
    }
    net->nplain = net->ntotal = net->nwords;
    if (nrules > 0) {
        if ((rules = net->rules = internStarRec_PAL_calloc(nrules, sizeof(*rules))) == 0) {
            StarRecNet_Free(&net);
            return 0;
        }
        if ((ranges = net->ranges = internStarRec_PAL_calloc(nrules, sizeof(*ranges))) == 0) {
            StarRecNet_Free(&net);
            return 0;
        }
        net->hist = internStarRec_PAL_calloc(nrules, sizeof(*net->hist));
        if (net->hist == 0) {
            StarRecNet_Free(&net);
            return 0;
        }
        for (i = 0; i < dict->f32 && !found; i++) {
            if (StarRec_PAL_strncmp(dict->words + dict->wordOffsets[i], s_08179f20, 7) == 0
                || StarRec_PAL_strncmp(dict->words + dict->wordOffsets[i], s_08179f28, 6) == 0
                || StarRec_PAL_strncmp(dict->words + dict->wordOffsets[i], s_08179f30, 6) == 0) {
                net->nplain = i;
                found = 1;
            }
        }
        net->cands = internStarRec_PAL_calloc(dict->f32 - net->nplain, sizeof(*net->cands));
        if (net->cands == 0) {
            StarRecNet_Free(&net);
            return 0;
        }
        net->ntotal = net->nplain;
        for (i = net->nplain, j = 0; i < dict->f32; i++, j++) {
            StarRecDict_ParseWord(dict, i, &first, &last, &rule);
            if (first == 1 && last == 1) {
                first = 0;
                if (StarRec_PAL_strcmp(dict->words + dict->wordOffsets[i], s_08179f38) == 0) {
                    ranges[rule].f4 = 1;
                    last = -1;
                } else {
                    last = dict->names[rule].f4;
                }
            } else if (last == -1) {
                if (rule < net->nlocal)
                    return 0;
                ranges[rule].f4 = 1;
                last = -1;
            } else {
                ranges[rule].f4 = 0;
                if (ranges[rule].count < last)
                    ranges[rule].count = last;
            }
            net->cands[j].node = first;
            net->cands[j].end = last;
            net->cands[j].rule = rule;
        }
        offset = names->f12;
        for (rule = 0; rule < nrules; rule++) {
            ranges[rule].f8 = offset;
            ranges[rule].first = offset;
            net->ntotal += ranges[rule].count;
            offset += ranges[rule].count;
        }
        for (rule = 0; rule < nrules; rule++) {
            if (net->ranges[rule].count > 0) {
                struct StarRecSlot *slots;
                int count;

                rules[rule].scores = internStarRec_PAL_calloc(net->ranges[rule].count, sizeof(int));
                if (rules[rule].scores == 0) {
                    StarRecNet_Free(&net);
                    return 0;
                }
                slots = internStarRec_PAL_calloc(net->ranges[rule].count, sizeof(*slots));
                if (slots == 0) {
                    internStarRec_PAL_free(rules[rule].scores);
                    StarRecNet_Free(&net);
                    return 0;
                }
                count = ranges[rule].count;
                for (i = 0; i < count; i++)
                    slots[i].used = 0;
                rules[rule].nslots = count;
                rules[rule].slots = slots;
                net->hist[rule] = internStarRec_PAL_calloc(net->ranges[rule].count, sizeof(struct StarRecHist));
                if (net->hist[rule] == 0) {
                    StarRecNet_Free(&net);
                    return 0;
                }
            }
        }
    }
    net->states = dict->f52;
    net->flags = internStarRec_PAL_calloc(net->ntotal, 1);
    if (net->flags == 0) {
        StarRecNet_Free(&net);
        return 0;
    }
    StarRecNet_ResetFlags(net, 0);
    StarRecNet_ResetFlags(net, 1);
    tree->nodes = dict->f4;
    tree->root = dict->f8;
    tree->f28 = dict->f12;
    tree->maxSyms = tree->nsyms = dict->f16;
    tree->syms = dict->f20;
    tree->maxLinks = tree->nlinks = dict->f24;
    tree->links = dict->f28;
    tree->used = 0;
    net->nwords = dict->f32;
    net->f24 = dict->f36;
    net->f28 = (void *)dict->f40;
    net->words = dict->words;
    net->wordOffsets = dict->wordOffsets;
    net->nshared = dict->nshared;
    net->f84 = 1;
    net->f12 = net->ntotal + (net->f24 - net->nplain);
    if (nrules > 0) {
        net->nameSize = 300;
        net->name = internStarRec_PAL_calloc(net->nameSize, 1);
        if (net->name == 0) {
            StarRecNet_Free(&net);
            return 0;
        }
        StarRec_PAL_memset(net->name, 0, net->nameSize);
    }
    return net;
}
