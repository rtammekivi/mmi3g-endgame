/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

extern int trace_steps __asm__("d_08180bd0");
extern int trace_paths __asm__("d_0817fe28");
extern char s_0817a3d4[], s_0817a408[], s_0817a414[], s_0817a418[];

int PNet_GetPhoneticWord(struct PNet *net, char **out) __asm__("FUN_081084b4");
int PNet_NextPath(struct PNet *net, int first, int *more) __asm__("FUN_081086b0");

static __inline__ int checkNode(struct PNet *net, struct PNetNode *node, int *ok)
{
    unsigned short masks[10];
    int counts[10];
    int run;
    int i;
    unsigned short langs;
    char *word;

    if (trace_steps) {
        PNet_GetPhoneticWord(net, &word);
        Lex_Trace(s_0817a3d4, word);
    }
    if (node->parent < 0) {
        for (i = 0; i < net->nlangs; i++) {
            masks[i] = net->masks[i];
            counts[i] = 0;
        }
        langs = 0xffff;
        run = 0;
    } else {
        struct PNetNode *parent = &net->nodes[node->parent];

        for (i = 0; i < net->nlangs; i++) {
            masks[i] = parent->masks[i];
            counts[i] = parent->counts[i];
        }
        langs = parent->langs;
        run = parent->run;
    }
    langs &= node->f24;
    node->langs = langs;
    *ok = langs != 0;
    if (trace_paths) {
        Lex_Trace(s_0817a408);
        PNet_GetPhoneticWord(net, 0);
        Lex_Trace(s_0817a414);
    }
    if (*ok) {
        if (node->f16 != 0) {
            for (i = 0; i < net->nlangs; i++) {
                if (masks[i] != 0) {
                    if ((masks[i] & node->f16) == 0) {
                        if (run > 3 || run == 0) {
                            if (masks[i] & net->masks[i]) {
                                if (counts[i] == 0) {
                                    int found = 0;

                                    if (node->scores != 0) {
                                        int j;

                                        for (j = 0; j < net->nlangs; j++) {
                                            if ((net->masks[j] & node->f16) && !(node->scores->scores[j] < -0.3))
                                                found = 1;
                                        }
                                    } else {
                                        found = 1;
                                    }
                                    if (found) {
                                        masks[i] = node->f16;
                                        counts[i]++;
                                    } else {
                                        masks[i] = 0;
                                    }
                                } else {
                                    masks[i] = 0;
                                }
                            } else {
                                masks[i] = net->masks[i] & node->f16;
                            }
                        } else {
                            masks[i] = 0;
                        }
                        run = node->f12;
                    } else {
                        masks[i] &= node->f16;
                        run += node->f12;
                    }
                }
            }
        }
        *ok = 0;
        for (i = 0; i < net->nlangs; i++) {
            node->masks[i] = masks[i];
            node->counts[i] = counts[i];
            node->run = run;
            if (trace_steps)
                Lex_Trace(s_0817a418, i, masks[i]);
            *ok = *ok || masks[i];
        }
    }
    return 0;
}

int PNet_NextPath(struct PNet *net, int first, int *more)
{
    int ret = 0;
    struct PNetNode *node;
    int ok;

    if (first) {
        net->current = 0;
        node = net->nodes;
        node->parent = -1;
        node->first = -1;
        *more = 1;
    } else {
        ret = PNet_NextSibling(net);
        if (ret != 0)
            goto out;
        *more = net->current >= 0;
    }
    if (*more == 0)
        goto out;
    node = &net->nodes[net->current];
    while (*more) {
        ret = checkNode(net, node, &ok);
        if (ret != 0)
            break;
        if (ok) {
            int current = net->current;

            node->first = node->child;
            if (node->first < 0)
                break;
            net->current = node->first;
            node = &net->nodes[net->current];
            node->parent = current;
            node->first = -1;
        } else {
            ret = PNet_NextSibling(net);
            if (ret != 0)
                break;
            *more = net->current >= 0;
            node = &net->nodes[net->current];
        }
    }
out:
    return ret;
}
