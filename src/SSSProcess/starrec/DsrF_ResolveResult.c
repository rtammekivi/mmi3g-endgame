/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrRules {
    int f0[6];
    int count;
};

struct DsrLexicon {
    int f0[10];
    struct DsrRules *rules;
};

struct DsrNames {
    int f0[10];
    int *offsets;
};

struct DsrSrec {
    int f0;
    struct DsrNames *names;
    int f8[60];
    struct DsrLexicon *lexicon;
};

struct DsrTiming {
    int f0[15];
    unsigned short step;
    int last;
    int first;
};

struct DsrNet {
    int f0[4];
    int nlocal;
    int nglobal;
};

struct DsrSearch {
    int f0[3];
    struct DsrNet *net;
};

struct DsrState {
    int f0[240];
    struct DsrTiming *timing;
};

struct ResultNode {
    struct ResultNode *next;
    struct ResultNode *child;
    const char *text;
    int *values;
    int f16;
    unsigned int type;
    unsigned short count;
    int f28;
    int index;
    int value;
};

extern char s_08160adc[];

const char *Srec_GetText(void *srec, int offset) __asm__("FUN_080bedf0");
int DsrF_ResolveResult(int handle, struct ResultNode *node, unsigned short last) __asm__("FUN_080b0728");

int DsrF_ResolveResult(int handle, struct ResultNode *node, unsigned short last)
{
    struct DsrSrec *srec = DSR_handles[handle]->srec;
    struct DsrRules *rules = srec->lexicon->rules;
    int *offsets = srec->names->offsets;
    int base = offsets[0];
    struct DsrNet *net = ((struct DsrSearch *)DSR_handles[handle]->search)->net;
    struct DsrTiming *timing = ((struct DsrState *)DSR_handles[handle])->timing;
    int skip = net->nlocal + net->nglobal + 1;
    int first = timing->first + 16;
    int i;
    int j;
    int k;
    int ret;

    for (;;) {
        if (node == 0 || node->text != 0)
            return 0;
        node->text = Srec_GetText(DSR_handles[handle]->srec, offsets[node->index + skip] + 1);
        node->index = 0;
        switch (node->type) {
        case 1:
        case 2:
        case 7:
            if (node->count > 1) {
                for (i = 0; i < node->count; i++) {
                    if (node->type == 7) {
                        node->values[i] = ((int *)node->value)[i];
                    } else {
                        k = ((int *)node->value)[i] - base;
                        if (k < rules->count - 1)
                            node->values[i] = (int)Srec_GetText(DSR_handles[handle]->srec, offsets[k] + 1);
                        else
                            node->values[i] = (int)Srec_GetText(DSR_handles[handle]->srec, k);
                    }
                }
                if (node->type == 7)
                    node->type = 1;
            } else {
                if (node->type == 7) {
                    node->type = 1;
                } else {
                    k = node->value - base;
                    if (k < rules->count)
                        node->value = (int)Srec_GetText(DSR_handles[handle]->srec, offsets[k] + 1);
                    else
                        node->value = (int)Srec_GetText(DSR_handles[handle]->srec, k);
                }
            }
            break;
        case 6:
            node->type = 2;
            node->values[0] = timing->first;
            node->count = 1;
            break;
        case 5:
            node->type = 2;
            if (node->count > 1) {
                for (j = 0; j < node->count; j++) {
                    if (last == 0)
                        node->values[j] = timing->step * ((int *)node->value)[j] + first;
                    else
                        node->values[j] = ((struct DsrState *)DSR_handles[handle])->timing->last;
                }
            } else {
                if (last == 0)
                    node->value = timing->step * node->value + first;
                else
                    node->value = ((struct DsrState *)DSR_handles[handle])->timing->last;
            }
            break;
        case 3:
            ret = DsrF_ResolveResult(handle, node->child, last);
            if (ret != 0)
                return ret;
            break;
        case 0:
            break;
        default:
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160adc);
            return 21;
        }
        node = node->next;
    }
    return 0;
}
