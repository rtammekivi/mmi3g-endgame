#include "scp.h"

typedef struct NDNode {
    const char *name;
    int a[2];
    struct NDNode *next;
} NDNode;

int sNameListD_Find(NDNode *list, const char *name, NDNode **out) __asm__("FUN_00031750");

int sNameListD_Find(NDNode *list, const char *name, NDNode **out)
{
    int ret = 6;
    NDNode *n = NULL;

    if (name == NULL) {
        ret = 1;
    } else if (*name == 0) {
        ret = 1;
    } else if (out == NULL) {
        ret = 1;
    } else {
        *out = n;
        n = list;
        while (n != NULL && ret != 0) {
            if (StarRec_PAL_strcmp(name, n->name) == 0) {
                *out = n;
                ret = 0;
            } else {
                n = n->next;
            }
        }
    }
    return ret;
}
