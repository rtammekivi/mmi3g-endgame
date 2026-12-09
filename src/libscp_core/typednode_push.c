#include "scp.h"

typedef struct TypedNode {
    char *str;
    unsigned int type;
    struct TypedNode *next;
} TypedNode;

int sTypedNode_Push(TypedNode **list, const char *s, unsigned int type) __asm__("FUN_00030f2c");

int sTypedNode_Push(TypedNode **list, const char *s, unsigned int type)
{
    int ret = 0;
    TypedNode *n;

    if (list == NULL) {
        ret = 1;
    } else if (s == NULL) {
        ret = 1;
    } else if (*s == 0) {
        ret = 1;
    } else if (type > 3) {
        ret = 1;
    } else {
        n = internStarRec_PAL_calloc(1, 12);
        if (n == NULL) {
            ret = 5;
        } else {
            n->str = internStarRec_PAL_calloc(StarRec_PAL_strlen(s) + 1, 1);
            if (n->str == NULL) {
                ret = 5;
            } else {
                StarRec_PAL_strcpy(n->str, s);
                n->type = type;
                n->next = *list;
                *list = n;
                n = NULL;
            }
            if (ret != 0) {
                if (n != NULL) {
                    if (n->str != NULL) {
                        internStarRec_PAL_free(n->str);
                    }
                    internStarRec_PAL_free(n);
                }
            }
        }
    }
    return ret;
}
