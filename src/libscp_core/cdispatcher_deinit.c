#include "scp.h"

typedef struct CDDeInitL {
    int (*fn)(void *);
    void *arg;
    struct CDDeInitL *next;
} CDDeInitL;

typedef struct CDDeInitN {
    void *ptr;
    int b;
    struct CDDeInitN *next;
} CDDeInitN;

typedef struct CDDeInit {
    void *chan;
    int a4[3];
    int svc;
    CDDeInitL *preDeInit;
    int a24;
    CDDeInitN *nodes;
} CDDeInit;

int CDChannel_SendError2Router(void *chan, const char *text);
int sCDispatcher_DeInitServices(CDDeInit *d) __asm__("FUN_00012868");

static const char errServices[] __attribute__((aligned(4))) = "CDispatcher_DeInit(): sCDispatcher_DeInitServices() failed.";
static const char errCallback[] __attribute__((aligned(4))) = "CDispatcher_DeInit(): calling pre-deinitialization callback function failed.";

int CDispatcher_DeInit(CDDeInit **pp)
{
    CDDeInitL *l;
    CDDeInitN *n;

    if (pp == NULL) {
        return 2;
    }
    if (*pp == NULL) {
        return 1;
    }
    while ((*pp)->preDeInit != NULL) {
        l = (*pp)->preDeInit;
        if (l->fn(l->arg) != 0) {
            CDChannel_SendError2Router((*pp)->chan, errCallback);
            return 4;
        }
        (*pp)->preDeInit = l->next;
        internStarRec_PAL_free(l);
    }
    if ((*pp)->svc != 0 && sCDispatcher_DeInitServices(*pp) != 0) {
        CDChannel_SendError2Router((*pp)->chan, errServices);
        return 4;
    }
    while ((*pp)->nodes != NULL) {
        n = (*pp)->nodes;
        (*pp)->nodes = n->next;
        internStarRec_PAL_free(n->ptr);
        n->ptr = NULL;
        internStarRec_PAL_free(n);
    }
    internStarRec_PAL_free(*pp);
    *pp = NULL;
    return 0;
}
