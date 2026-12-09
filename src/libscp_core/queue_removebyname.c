#include "scp.h"

typedef struct NItem {
    struct NItem *next;
    void *name;
    unsigned int hash;
    void *payload;
} NItem;

typedef struct NQueue {
    int a0;
    unsigned int count;
    int a8;
    NItem *last;
    NItem *freelist;
} NQueue;

unsigned int sHash_Mask(const char *text) __asm__("FUN_000174d4");
int sQueue_RemoveByName(NQueue *q, const char *name, void **out) __asm__("FUN_000175b4");

int sQueue_RemoveByName(NQueue *q, const char *name, void **out)
{
    int ret = 0;
    unsigned int hash;
    NItem *prev;
    NItem *n;
    int cmp;

    if (q == NULL || name == NULL || out == NULL || *out != NULL) {
        ret = 1;
    } else if (q->last != NULL) {
        hash = sHash_Mask(name);
        prev = q->last;
        n = prev->next;
        do {
            if (n->hash == hash) {
                cmp = StarRec_PAL_strcmp(n->name, name);
                if (cmp == 0) {
                    *out = n->payload;
                    internStarRec_PAL_free(n->name);
                    n->name = (void *)cmp;
                    if (q->count > 1) {
                        prev->next = n->next;
                        if (n == q->last) {
                            q->last = prev;
                        }
                    } else {
                        q->last = (NItem *)cmp;
                    }
                    n->next = q->freelist;
                    q->freelist = n;
                    q->count--;
                    break;
                }
            }
            prev = n;
            n = n->next;
        } while (n != q->last->next);
    }
    return ret;
}
