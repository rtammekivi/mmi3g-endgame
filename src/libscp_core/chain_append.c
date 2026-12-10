#include "scp.h"

typedef struct ChainNode {
    void *data;
    int a;
    struct ChainNode *next;
} ChainNode;

typedef struct Chain {
    int a;
    ChainNode *head;
} Chain;

int sChain_Append(Chain *c, void *data, ChainNode **out) __asm__("FUN_0000e320");

int sChain_Append(Chain *c, void *data, ChainNode **out)
{
    int ret = 0;
    ChainNode *n;
    ChainNode *p;
    ChainNode *head;

    if (c == NULL) {
        ret = 1;
    } else if (out == NULL || *out != NULL) {
        ret = 2;
    } else {
        n = internStarRec_PAL_calloc(1, 12);
        *out = n;
        if (n == NULL) {
            ret = 4;
        } else {
            n->data = data;
            head = c->head;
            if (head == NULL) {
                c->head = n;
            } else {
                p = head;
                while (p->next != NULL) {
                    p = p->next;
                }
                p->next = *out;
            }
        }
    }
    return ret;
}
