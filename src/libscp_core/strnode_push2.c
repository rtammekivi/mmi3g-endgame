#include "scp.h"

typedef struct StrNode2 {
    char *str;
    int a;
    int b;
    int c;
    struct StrNode2 *next;
} StrNode2;

int sStrNode2_Push(StrNode2 **list, const char *s, int a, int b) __asm__("FUN_00031254");

int sStrNode2_Push(StrNode2 **list, const char *s, int a, int b)
{
    int ret = 0;
    StrNode2 *n;

    if (list == NULL) {
        ret = 1;
    } else if (s == NULL) {
        ret = 1;
    } else if (*s == 0) {
        ret = 1;
    } else {
        n = internStarRec_PAL_calloc(1, 20);
        if (n == NULL) {
            ret = 5;
        } else {
            n->str = internStarRec_PAL_calloc(StarRec_PAL_strlen(s) + 1, 1);
            if (n->str == NULL) {
                ret = 5;
            } else {
                StarRec_PAL_strcpy(n->str, s);
                n->a = a;
                n->b = b;
                n->c = 0;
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
