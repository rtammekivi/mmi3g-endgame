#include "scp.h"

typedef struct TraceNode {
    int a[7];
    struct TraceNode *next;
} TraceNode;

typedef struct Tracer {
    void *cfg;
    int count;
    void *buf;
    TraceNode *head;
    int a10;
    char text[1];
} Tracer;

int ConfigMgr_DeInit(void **c);
int dynstring_deInit(void *ds);
int sHolder_Free(TraceNode **h) __asm__("FUN_000230f0");

int Tracer_DeInit(Tracer **pt)
{
    int ret = 0;
    TraceNode *node = NULL;

    if (pt == NULL || *pt == NULL) {
        ret = 3;
    } else {
        if (ConfigMgr_DeInit((void **)*pt) != 0) {
            ret = 1;
        }
        if (dynstring_deInit((*pt)->text) != 0) {
            ret = 1;
        }
        if ((*pt)->buf != NULL) {
            internStarRec_PAL_free((*pt)->buf);
            (*pt)->buf = NULL;
        }
        while ((*pt)->head != NULL && ret == 0) {
            node = (*pt)->head;
            (*pt)->head = node->next;
            ret = sHolder_Free(&node);
            (*pt)->count--;
        }
        internStarRec_PAL_free(*pt);
        *pt = NULL;
    }
    return ret;
}
