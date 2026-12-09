#include "scp.h"

typedef struct ResultSet {
    int a[6];
    void *first;
    void *second;
    void **names;
    void **values;
    void *extra;
    int valid;
} ResultSet;

int sResultSet_Free(ResultSet *r) __asm__("FUN_00033e08");

int sResultSet_Free(ResultSet *r)
{
    int ret = 0;
    void **p;

    if (r == NULL) {
        ret = 1;
    } else {
        if (r->first != NULL) {
            internStarRec_PAL_free(r->first);
            r->first = NULL;
        }
        if (r->second != NULL) {
            internStarRec_PAL_free(r->second);
            r->second = NULL;
        }
        if (r->names != NULL) {
            p = r->names;
            while (*p != NULL) {
                internStarRec_PAL_free(*p++);
            }
            internStarRec_PAL_free(r->names);
            r->names = NULL;
        }
        if (r->values != NULL) {
            p = r->values;
            while (*p != NULL) {
                internStarRec_PAL_free(*p++);
            }
            internStarRec_PAL_free(r->values);
            r->values = NULL;
        }
        if (r->extra != NULL) {
            internStarRec_PAL_free(r->extra);
            r->extra = NULL;
        }
        if (r->valid == 1) {
            r->valid = 0;
        }
    }
    return ret;
}
