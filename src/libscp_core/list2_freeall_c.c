#include "scp.h"

typedef struct LCNode {
    void *data;
    int a[3];
    struct LCNode *next;
} LCNode;

int sListLC_FreeAll(LCNode **head) __asm__("FUN_0003139c");

int sListLC_FreeAll(LCNode **head)
{
    int ret = 0;

    if (head == NULL) {
        ret = 1;
    } else {
        while (*head != NULL) {
            LCNode *node = *head;
            *head = node->next;
            internStarRec_PAL_free(node->data);
            internStarRec_PAL_free(node);
        }
    }
    return ret;
}
