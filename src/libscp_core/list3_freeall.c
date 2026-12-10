#include "scp.h"

typedef struct L3Node {
    void *data;
    struct L3Node *next;
} L3Node;

typedef struct L3 {
    L3Node *first;
} L3;

int sL3_Free(L3 **l) __asm__("FUN_0000df2c");

int sL3_Free(L3 **l)
{
    int ret = 0;

    if (l == NULL) {
        ret = 2;
    } else if (*l == NULL) {
        ret = 2;
    } else {
        while ((*l)->first != NULL) {
            L3Node *n = (*l)->first;

            (*l)->first = n->next;
            internStarRec_PAL_free(n);
        }
        internStarRec_PAL_free(*l);
        *l = NULL;
    }
    return ret;
}
