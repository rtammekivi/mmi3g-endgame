#include "scp.h"

typedef struct NCNode {
    const char *name;
    int a[3];
    struct NCNode *next;
} NCNode;

int sNameListC_Find(NCNode *list, const char *name, NCNode **out) __asm__("FUN_000314e8");

int sNameListC_Find(NCNode *list, const char *name, NCNode **out)
{
    int ret = 6;
    NCNode *n = NULL;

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
