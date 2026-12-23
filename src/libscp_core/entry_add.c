#include "scp.h"

typedef struct EaNode {
    int owner;
    void *a;
    void *b;
    struct EaNode *next;
} EaNode;

typedef struct EaOwner {
    int a0[6];
    int id;
} EaOwner;

int sEntry_Add(EaOwner *c, void *a, void *b, EaNode **list) __asm__("FUN_000125bc");

int sEntry_Add(EaOwner *c, void *a, void *b, EaNode **list)
{
    int ret = 0;
    EaNode *n;

    if (c == NULL) {
        ret = 2;
    } else if (a == NULL) {
        ret = 2;
    } else if (b == NULL) {
        ret = 2;
    } else if (list == NULL) {
        ret = 2;
    } else {
        n = internStarRec_PAL_calloc(1, 16);
        if (n == NULL) {
            ret = 5;
        } else {
            n->a = a;
            n->b = b;
            n->owner = c->id;
            n->next = *list;
            *list = n;
        }
    }
    return ret;
}
