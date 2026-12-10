#include "scp.h"

typedef struct NENode {
    const char *name;
    struct NENode *next;
} NENode;

int sNameListE_Find(NENode *list, const char *name, void *out) __asm__("FUN_00031184");

int sNameListE_Find(NENode *list, const char *name, void *out)
{
    int ret = 6;
    NENode *n;

    if (name == NULL) {
        ret = 1;
    } else if (*name == 0) {
        ret = 1;
    } else if (out == NULL) {
        ret = 1;
    } else {
        n = list;
        while (n != NULL && ret != 0) {
            if (StarRec_PAL_strcmp(name, n->name) == 0) {
                ret = 0;
            } else {
                n = n->next;
            }
        }
    }
    return ret;
}
