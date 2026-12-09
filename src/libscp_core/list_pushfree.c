#include "scp.h"

typedef struct ListNode {
    int a;
    int b;
    struct ListNode *next;
} ListNode;

int sListA_Push(ListNode **head, int a, int b) __asm__("FUN_00030dac");
int sListA_FreeAll(ListNode **head) __asm__("FUN_00030e20");
int sListB_Push(ListNode **head, int a, int b) __asm__("FUN_00030e6c");
int sListB_FreeAll(ListNode **head) __asm__("FUN_00030ee0");

int sListA_Push(ListNode **head, int a, int b)
{
    int ret = 0;
    ListNode *node;

    if (head == NULL) {
        ret = 1;
    } else {
        node = internStarRec_PAL_calloc(1, 12);
        if (node == NULL) {
            ret = 5;
        } else {
            node->a = a;
            node->next = *head;
            node->b = b;
            *head = node;
            node = NULL;
        }
        if (ret != 0) {
            if (node != NULL) {
                internStarRec_PAL_free(node);
            }
        }
    }
    return ret;
}

int sListA_FreeAll(ListNode **head)
{
    int ret = 0;

    if (head == NULL) {
        ret = 1;
    } else {
        while (*head != NULL) {
            ListNode *node = *head;
            *head = node->next;
            internStarRec_PAL_free(node);
        }
    }
    return ret;
}

int sListB_Push(ListNode **head, int a, int b)
{
    int ret = 0;
    ListNode *node;

    if (head == NULL) {
        ret = 1;
    } else {
        node = internStarRec_PAL_calloc(1, 12);
        if (node == NULL) {
            ret = 5;
        } else {
            node->a = a;
            node->next = *head;
            node->b = b;
            *head = node;
            node = NULL;
        }
        if (ret != 0) {
            if (node != NULL) {
                internStarRec_PAL_free(node);
            }
        }
    }
    return ret;
}

int sListB_FreeAll(ListNode **head)
{
    int ret = 0;

    if (head == NULL) {
        ret = 1;
    } else {
        while (*head != NULL) {
            ListNode *node = *head;
            *head = node->next;
            internStarRec_PAL_free(node);
        }
    }
    return ret;
}
