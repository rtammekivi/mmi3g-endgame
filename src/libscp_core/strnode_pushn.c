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
int sStrNode_PushN(StrNode **list, const char *s, unsigned int len) __asm__("FUN_000310cc");

int sStrNode_PushN(StrNode **list, const char *s, unsigned int len)
{
    int ret = 0;
    StrNode *n;

    if (list == NULL) {
        ret = 1;
    } else if (s == NULL) {
        ret = 1;
    } else if (*s == 0) {
        ret = 1;
    } else if (len == 0) {
        ret = 1;
    } else {
        n = internStarRec_PAL_calloc(1, 8);
        if (n == NULL) {
            ret = 5;
        } else {
            n->str = internStarRec_PAL_calloc(len + 1, 1);
            if (n->str == NULL) {
                ret = 5;
            } else {
                StarRec_PAL_strncpy(n->str, s, len);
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
