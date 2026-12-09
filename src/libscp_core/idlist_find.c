#include "scp.h"

typedef struct IdNode {
    int id;
    int a[2];
    struct IdNode *next;
} IdNode;

int sIdList_Find(void *self, IdNode *list, int id, IdNode **out) __asm__("FUN_00012630");

int sIdList_Find(void *self, IdNode *list, int id, IdNode **out)
{
    int ret = 3;
    IdNode *n = NULL;

    if (self == NULL) {
        ret = 2;
    } else if (list == NULL) {
        ret = 2;
    } else if (out == NULL) {
        ret = 2;
    } else {
        *out = n;
        n = list;
        while (n != NULL && ret != 0) {
            if (n->id == id) {
                *out = n;
                ret = 0;
            } else {
                n = n->next;
            }
        }
    }
    return ret;
}
