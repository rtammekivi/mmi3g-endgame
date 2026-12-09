#include "scp.h"

typedef struct NBNode {
    const char *name;
    int a[3];
    struct NBNode *next;
} NBNode;

int sNameListB_Find(NBNode *list, const char *name, NBNode **out) __asm__("FUN_0003131c");

int sNameListB_Find(NBNode *list, const char *name, NBNode **out)
{
    int ret = 6;
    NBNode *n = NULL;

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
