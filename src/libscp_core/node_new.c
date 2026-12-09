#include "scp.h"

typedef struct NNode {
    void *a;
    int b[2];
} NNode;

int sNode_New(NNode **out, void *a) __asm__("FUN_0000c08c");

int sNode_New(NNode **out, void *a)
{
    int ret = 0;

    if (out == NULL) {
        ret = 2;
    } else if (a == NULL) {
        ret = 2;
    } else {
        *out = internStarRec_PAL_calloc(1, 12);
        if (*out == NULL) {
            ret = 5;
        } else {
            (*out)->a = a;
        }
    }
    return ret;
}
