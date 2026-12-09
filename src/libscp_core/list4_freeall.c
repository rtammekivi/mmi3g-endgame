#include "scp.h"

typedef struct L4Sub {
    int a;
    struct L4Sub *next;
} L4Sub;

typedef struct L4Node {
    void *data;
    int a[2];
    L4Sub *subs;
    struct L4Node *next;
} L4Node;

int sL4_FreeAll(L4Node **head) __asm__("FUN_000315d4");

int sL4_FreeAll(L4Node **head)
{
    int ret = 0;

    if (head == NULL) {
        ret = 1;
    } else {
        while (*head != NULL) {
            L4Node *node = *head;

            *head = node->next;
            while (node->subs != NULL) {
                L4Sub *sub = node->subs;

                node->subs = sub->next;
                internStarRec_PAL_free(sub);
            }
            internStarRec_PAL_free(node->data);
            internStarRec_PAL_free(node);
        }
    }
    return ret;
}
