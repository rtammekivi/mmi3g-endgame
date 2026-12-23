#include "scp.h"

typedef struct NvNode {
    char *name;
    char *value;
    int a8;
    struct NvNode *next;
} NvNode;

int sNvList_Prepend(NvNode **pp, const char *name, const char *value) __asm__("FUN_00031648");

int sNvList_Prepend(NvNode **pp, const char *name, const char *value)
{
    int ret = 0;
    NvNode *n;

    if (pp == NULL) {
        ret = 1;
    } else if (name == NULL) {
        ret = 1;
    } else if (*name == 0) {
        ret = 1;
    } else {
        n = internStarRec_PAL_calloc(1, 16);
        if (n == NULL) {
            ret = 5;
        } else {
            n->name = internStarRec_PAL_calloc(StarRec_PAL_strlen(name) + 1, 1);
            if (n->name == NULL) {
                ret = 5;
            } else {
                StarRec_PAL_strcpy(n->name, name);
                if (value != NULL) {
                    n->value = internStarRec_PAL_calloc(StarRec_PAL_strlen(value) + 1, 1);
                    if (n->value == NULL) {
                        ret = 5;
                    } else {
                        StarRec_PAL_strcpy(n->value, value);
                    }
                }
                if (ret == 0) {
                    n->next = *pp;
                    *pp = n;
                    n = NULL;
                }
            }
            if (ret != 0) {
                if (n != NULL) {
                    if (n->name != NULL) {
                        internStarRec_PAL_free(n->name);
                    }
                    if (n->value != NULL) {
                        internStarRec_PAL_free(n->value);
                    }
                    internStarRec_PAL_free(n);
                }
            }
        }
    }
    return ret;
}
