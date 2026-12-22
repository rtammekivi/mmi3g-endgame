#include <stdlib.h>

#include "layermanager.h"

ListNode *listPrepend(ListNode **list, void *data)
{
    ListNode *node;

    if (list == NULL)
        return NULL;
    node = calloc(1, sizeof(ListNode));
    if (node == NULL)
        return NULL;
    node->data = data;
    node->next = *list;
    *list = node;
    return node;
}

void listRemove(ListNode **list, void *data)
{
    ListNode *node;
    ListNode *previous = NULL;

    if (list == NULL)
        return;
    for (node = *list; node != NULL; node = node->next) {
        if (node->data == data) {
            if (node == *list)
                *list = node->next;
            else
                previous->next = node->next;
            free(node);
            break;
        }
        previous = node;
    }
}
