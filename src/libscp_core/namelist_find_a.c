#include "scp.h"

typedef struct NANode {
    const char *name;
    int a;
    struct NANode *next;
} NANode;

int sNameListA_Find(NANode *list, const char *name, NANode **out) __asm__("FUN_00030ff0");

int sNameListA_Find(NANode *list, const char *name, NANode **out)
{
    int ret = 6;
    NANode *n = NULL;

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
