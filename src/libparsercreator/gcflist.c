#include "gcf.h"

static GCFListNode *findNode(GCFList *list, void *data)
{
    GCFListNode *node = NULL;

    if (list != NULL && data != NULL && list->current != NULL) {
        if (list->current->data == data)
            node = list->current;
        else if (list->tail->data == data)
            node = list->tail;
        else
            for (node = list->head; node != NULL && node->data != data; node = node->next)
                ;
    }
    return node;
}

static int removeNode(GCFList *list, GCFListNode *node)
{
    int ret = 3;
    GCFListNode *head;

    if (list == NULL || node == NULL) {
        ret = 4;
    } else {
        head = list->head;
        if (head != NULL) {
            if (list->tail == head) {
                list->head = NULL;
                list->current = NULL;
                list->tail = NULL;
            } else if (node == head) {
                list->head = node->next;
                list->current = node->next;
            } else {
                if (list->current->next != node) {
                    list->current = head;
                    while (list->current->next != node)
                        list->current = list->current->next;
                }
                list->current->next = node->next;
                if (node == list->tail)
                    list->tail = list->current;
            }
            internStarRec_PAL_free(node);
            ret = 0;
        }
    }
    return ret;
}

int GCFList_Init(GCFList **list)
{
    int ret = 0;

    if (list == NULL || *list != NULL) {
        ret = 1;
    } else {
        *list = internStarRec_PAL_malloc(sizeof(GCFList));
        if (*list == NULL) {
            ret = 2;
        } else {
            (*list)->head = NULL;
            (*list)->current = NULL;
            (*list)->tail = NULL;
        }
    }
    return ret;
}

int GCFList_Clear(GCFList *list)
{
    int ret = 0;

    if (list == NULL) {
        ret = 1;
    } else {
        while (list->head != NULL && ret == 0)
            ret = removeNode(list, list->head);
    }
    return ret;
}

int GCFList_DeInit(GCFList **list)
{
    int ret = 1;

    if (list != NULL && *list != NULL) {
        ret = GCFList_Clear(*list);
        if (ret != 0) {
            ret = 4;
        } else {
            internStarRec_PAL_free(*list);
            *list = NULL;
        }
    }
    return ret;
}

int GCFList_Prepend(GCFList *list, void *data)
{
    int ret = 0;
    GCFListNode *node;

    if (list == NULL) {
        ret = 1;
    } else if (data == NULL) {
        ret = 1;
    } else {
        node = internStarRec_PAL_malloc(sizeof(GCFListNode));
        if (node == NULL) {
            ret = 2;
        } else {
            node->data = data;
            node->next = list->head;
            list->head = node;
            list->current = node;
            if (list->tail == NULL)
                list->tail = node;
        }
    }
    return ret;
}

int GCFList_Append(GCFList *list, void *data)
{
    int ret = 0;
    GCFListNode *node;

    if (list == NULL) {
        ret = 1;
    } else if (data == NULL) {
        ret = 1;
    } else {
        node = internStarRec_PAL_malloc(sizeof(GCFListNode));
        if (node == NULL) {
            ret = 2;
        } else {
            node->next = NULL;
            node->data = data;
            if (list->tail == NULL)
                list->head = node;
            else
                list->tail->next = node;
            list->current = node;
            list->tail = node;
        }
    }
    return ret;
}

int GCFList_InsertAfter(GCFList *list, void *after, void *data)
{
    int ret = 0;
    GCFListNode *prev;
    GCFListNode *node;

    if (list == NULL) {
        ret = 1;
    } else if (after == NULL) {
        ret = 1;
    } else if (data == NULL) {
        ret = 1;
    } else {
        prev = findNode(list, after);
        if (prev == NULL) {
            ret = 3;
        } else {
            node = internStarRec_PAL_malloc(sizeof(GCFListNode));
            if (node == NULL) {
                ret = 2;
            } else {
                node->data = data;
                node->next = prev->next;
                prev->next = node;
                list->current = node;
                if (list->tail == prev)
                    list->tail = node;
            }
        }
    }
    return ret;
}

int GCFList_First(GCFList *list, void **data)
{
    int ret = 3;

    if (list == NULL) {
        ret = 1;
    } else if (data == NULL) {
        ret = 1;
    } else if (*data != NULL) {
        ret = 1;
    } else if (list->head != NULL) {
        list->current = list->head;
        ret = 0;
        *data = list->head->data;
    }
    return ret;
}

int GCFList_Last(GCFList *list, void **data)
{
    int ret = 3;

    if (list == NULL) {
        ret = 1;
    } else if (data == NULL) {
        ret = 1;
    } else if (*data != NULL) {
        ret = 1;
    } else if (list->tail != NULL) {
        list->current = list->tail;
        ret = 0;
        *data = list->tail->data;
    }
    return ret;
}

int GCFList_Current(GCFList *list, void **data)
{
    int ret = 3;

    if (list == NULL) {
        ret = 1;
    } else if (data == NULL) {
        ret = 1;
    } else if (*data != NULL) {
        ret = 1;
    } else if (list->current != NULL) {
        ret = 0;
        *data = list->current->data;
    }
    return ret;
}

int GCFList_Next(GCFList *list, void **data)
{
    int ret = 3;

    if (list == NULL) {
        ret = 1;
    } else if (data == NULL) {
        ret = 1;
    } else if (list->current != list->tail) {
        list->current = list->current->next;
        ret = 0;
        *data = list->current->data;
    }
    return ret;
}

int GCFList_RemoveFirst(GCFList *list)
{
    int ret = 3;

    if (list == NULL)
        ret = 1;
    else if (list->head != NULL)
        ret = removeNode(list, list->head);
    return ret;
}

int GCFList_RemoveLast(GCFList *list)
{
    int ret = 3;

    if (list == NULL)
        ret = 1;
    else if (list->tail != NULL)
        ret = removeNode(list, list->tail);
    return ret;
}

int GCFList_Remove(GCFList *list, void *data)
{
    int ret = 3;
    GCFListNode *node;

    if (list == NULL) {
        ret = 1;
    } else if (data == NULL) {
        ret = 1;
    } else {
        node = findNode(list, data);
        if (node != NULL)
            ret = removeNode(list, node);
    }
    return ret;
}

int GCFList_IsEmpty(GCFList *list, int *empty)
{
    int ret = 0;

    if (list == NULL)
        ret = 1;
    else if (empty == NULL)
        ret = 1;
    else if (list->head == NULL)
        *empty = 1;
    else
        *empty = 0;
    return ret;
}

int GCFList_Count(GCFList *list, int *count)
{
    int ret = 0;
    GCFListNode *node;
    int n;

    if (list == NULL) {
        ret = 1;
    } else if (count == NULL) {
        ret = 1;
    } else {
        node = list->head;
        *count = 0;
        if (node != NULL) {
            n = 0;
            do {
                node = node->next;
                n++;
            } while (node != NULL);
            *count = n;
        }
    }
    return ret;
}

int GCFList_Seek(GCFList *list, void *data)
{
    int ret = 0;

    if (list == NULL) {
        ret = 1;
    } else if (data == NULL) {
        ret = 1;
    } else {
        list->current = findNode(list, data);
        if (list->current == NULL) {
            ret = 3;
            list->current = list->head;
        }
    }
    return ret;
}

int GCFList_Contains(GCFList *list, void *data, int *found)
{
    int ret = 0;

    if (list == NULL)
        ret = 1;
    else if (found == NULL)
        ret = 1;
    else if (data == NULL)
        ret = 1;
    else if (findNode(list, data) != NULL)
        *found = 1;
    else
        *found = 0;
    return ret;
}

int GCFList_FindFirst(GCFList *list, void **data, void *key, int (*compare)(void *, void *))
{
    int ret = 3;
    GCFListNode *node;
    int diff = -1;

    if (list == NULL) {
        ret = 1;
    } else if (data == NULL) {
        ret = 1;
    } else if (key == NULL) {
        ret = 1;
    } else if (compare == NULL) {
        ret = 1;
    } else {
        node = list->head;
        while (node != NULL && diff != 0) {
            diff = compare(node->data, key);
            if (diff == 0) {
                ret = 0;
                list->current = node;
                *data = node->data;
            } else {
                node = node->next;
            }
        }
    }
    return ret;
}

int GCFList_FindNext(GCFList *list, void **data, void *key, int (*compare)(void *, void *))
{
    int ret = 3;
    GCFListNode *node;
    int diff = -1;

    if (list == NULL) {
        ret = 1;
    } else if (data == NULL) {
        ret = 1;
    } else if (key == NULL) {
        ret = 1;
    } else if (compare == NULL) {
        ret = 1;
    } else if (list->current != list->tail) {
        node = list->current->next;
        while (node != NULL && diff != 0) {
            diff = compare(node->data, key);
            if (diff == 0) {
                ret = 0;
                list->current = node;
                *data = node->data;
            } else {
                node = node->next;
            }
        }
    }
    return ret;
}
