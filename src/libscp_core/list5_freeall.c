#include "scp.h"

typedef struct L5Sub {
    void *data;
    struct L5Sub *next;
} L5Sub;

typedef struct L5Node {
    void *a;
    void *b;
    L5Sub *subs;
    struct L5Node *next;
} L5Node;

int sL5_FreeAll(L5Node **head) __asm__("FUN_00031888");

int sL5_FreeAll(L5Node **head)
{
    int ret = 0;

    if (head == NULL) {
        ret = 1;
    } else {
        while (*head != NULL) {
            L5Node *n = *head;

            *head = n->next;
            while (n->subs != NULL) {
                L5Sub *s = n->subs;

                n->subs = s->next;
                internStarRec_PAL_free(s->data);
                internStarRec_PAL_free(s);
            }
            internStarRec_PAL_free(n->a);
            internStarRec_PAL_free(n->b);
            internStarRec_PAL_free(n);
        }
    }
    return ret;
}
