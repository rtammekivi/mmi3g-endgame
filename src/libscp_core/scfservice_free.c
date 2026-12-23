#include "scp.h"

int StarRec_LL_getFirst(void *l, void *out);
int StarRec_LL_getNext(void *l, void *out);
int StarRec_LL_deInit(void *l);
int StarRec_DynArray_GetSize(void *a, unsigned *n);
int StarRec_DynArray_Get(void *a, unsigned i, void *out);
int StarRec_DynArray_DeInit(void *a);

typedef struct ScfPair {
    char *name;
    char *value;
} ScfPair;

typedef struct ScfData {
    char *name;
    int a4;
    char *a8;
    int a12;
    int a16;
    char *a20;
    char *a24;
    char *a28;
    void *list;
    void *pairs;
    void *rows;
} ScfData;

void sSCFService_Free(ScfData *s) __asm__("FUN_00027cc8");

void sSCFService_Free(ScfData *s)
{
    register int z __asm__("r0") = 0;
    ScfPair *one = (void *)z;
    ScfPair *pair = (void *)z;
    unsigned rows = z;
    unsigned cols = z;
    char *item = (void *)z;
    void *row = (void *)z;
    unsigned i = 0;
    unsigned j;
    int rc;

    if (s == NULL) {
        return;
    }
    if (s->name != NULL) {
        internStarRec_PAL_free(s->name);
    }
    if (s->a8 != NULL) {
        internStarRec_PAL_free(s->a8);
    }
    if (s->a20 != NULL) {
        internStarRec_PAL_free(s->a20);
    }
    if (s->a24 != NULL) {
        internStarRec_PAL_free(s->a24);
    }
    if (s->a28 != NULL) {
        internStarRec_PAL_free(s->a28);
    }
    if (s->list != NULL) {
        one = NULL;
        for (rc = StarRec_LL_getFirst(s->list, &one); rc == 0; rc = StarRec_LL_getNext(s->list, &one)) {
            if (one != NULL) {
                if (one->name != NULL) {
                    internStarRec_PAL_free(one->name);
                }
                internStarRec_PAL_free(one);
            }
        }
        StarRec_LL_deInit(&s->list);
    }
    if (s->pairs != NULL) {
        pair = NULL;
        for (rc = StarRec_LL_getFirst(s->pairs, &pair); rc == 0; rc = StarRec_LL_getNext(s->pairs, &pair)) {
            if (pair != NULL) {
                if (pair->name != NULL) {
                    internStarRec_PAL_free(pair->name);
                }
                if (pair->value != NULL) {
                    internStarRec_PAL_free(pair->value);
                }
                internStarRec_PAL_free(pair);
            }
        }
        StarRec_LL_deInit(&s->pairs);
    }
    if (s->rows != NULL) {
        if (StarRec_DynArray_GetSize(s->rows, &rows) == 0) {
            for (i = 0; i < rows; i++) {
                if (StarRec_DynArray_Get(s->rows, i, &row) == 0 && row != NULL) {
                    if (StarRec_DynArray_GetSize(row, &cols) == 0) {
                        for (j = 0; j < cols; j++) {
                            if (StarRec_DynArray_Get(row, j, &item) == 0 && item != NULL) {
                                internStarRec_PAL_free(item);
                            }
                        }
                    }
                    StarRec_DynArray_DeInit(&row);
                }
            }
        }
        StarRec_DynArray_DeInit(&s->rows);
    }
    internStarRec_PAL_free(s);
}
