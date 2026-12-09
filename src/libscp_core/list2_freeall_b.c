#include "scp.h"

typedef struct LBNode {
    void *data;
    struct LBNode *next;
} LBNode;

int sListLB_FreeAll(LBNode **head) __asm__("FUN_000311f8");

int sListLB_FreeAll(LBNode **head)
{
    int ret = 0;

    if (head == NULL) {
        ret = 1;
    } else {
        while (*head != NULL) {
            LBNode *node = *head;
            *head = node->next;
            internStarRec_PAL_free(node->data);
            internStarRec_PAL_free(node);
        }
    }
    return ret;
}
