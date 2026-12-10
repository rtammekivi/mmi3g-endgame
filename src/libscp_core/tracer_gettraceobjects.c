#include "scp.h"

typedef struct TroObj {
    char *name;
    int a[6];
    struct TroObj *next;
} TroObj;

typedef struct TroOwner {
    int a0;
    int count;
    int a8;
    TroObj *head;
} TroOwner;

int Tracer_GetTraceObjects(TroOwner *t, char ***out, int *count)
{
    int ret = 0;
    TroObj *n;
    char *copy;
    int len;

    if (t == NULL || out == NULL) {
        ret = 3;
    } else if (count == NULL) {
        ret = 3;
    } else if (t->count > 0) {
        *out = internStarRec_PAL_malloc(t->count * 4);
        if (*out == NULL) {
            ret = 1;
        } else {
            *count = 0;
            n = t->head;
            while (ret == 0 && n != NULL) {
                len = StarRec_PAL_strlen(n->name);
                if (len == 0) {
                    ret = 1;
                } else {
                    copy = internStarRec_PAL_malloc(len + 1);
                    if (copy == NULL) {
                        ret = 1;
                    } else if (StarRec_PAL_strcpy(copy, n->name) == NULL) {
                        ret = 1;
                    } else {
                        (*out)[*count] = copy;
                        *count = *count + 1;
                        n = n->next;
                    }
                }
            }
            if (ret != 0) {
                while (*count > 0) {
                    internStarRec_PAL_free((*out)[*count - 1]);
                    (*out)[*count - 1] = NULL;
                    *count = *count - 1;
                }
                internStarRec_PAL_free(*out);
                *out = NULL;
            }
        }
    } else {
        *count = ret;
        *out = NULL;
    }
    return ret;
}
