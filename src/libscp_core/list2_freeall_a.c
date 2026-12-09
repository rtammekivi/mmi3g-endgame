#include "scp.h"

typedef struct LANode {
    void *data;
    int a[1];
    struct LANode *next;
} LANode;

int sListLA_FreeAll(LANode **head) __asm__("FUN_00031070");

int sListLA_FreeAll(LANode **head)
{
    int ret = 0;

    if (head == NULL) {
        ret = 1;
    } else {
        while (*head != NULL) {
            LANode *node = *head;
            *head = node->next;
            internStarRec_PAL_free(node->data);
            internStarRec_PAL_free(node);
        }
    }
    return ret;
}
