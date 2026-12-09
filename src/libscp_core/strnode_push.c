#include "scp.h"

typedef struct StrNode {
    char *str;
    struct StrNode *next;
} StrNode;

typedef struct StrOwner {
    int a[2];
    StrNode *head;
} StrOwner;

char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int size);
int sStrNode_Push(StrOwner *o, const char *s) __asm__("FUN_000317d0");

int sStrNode_Push(StrOwner *o, const char *s)
{
    int ret = 0;
    StrNode *n;

    if (o == NULL) {
        ret = 1;
    } else if (s == NULL) {
        ret = 1;
    } else if (*s == 0) {
        ret = 1;
    } else {
        n = internStarRec_PAL_calloc(1, 8);
        if (n == NULL) {
            ret = 5;
        } else {
            n->str = internStarRec_PAL_calloc(StarRec_PAL_strlen(s) + 1, 1);
            if (n->str == NULL) {
                ret = 5;
            } else {
                StarRec_PAL_strcpy(n->str, s);
                n->next = o->head;
                o->head = n;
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
