#include "scp.h"

typedef struct TraceObj {
    char *name;
    int maxValue;
    int maxElemValue;
    int maxElemNo;
    int elemCount;
    int elemSum;
    int elemMax;
    struct TraceObj *next;
} TraceObj;

typedef struct TraceOwner {
    void *cfg;
    int a[2];
    TraceObj *head;
} TraceOwner;

int ConfigMgr_GetKeyElem(void *c, const char *section, int index, const char **key, int *len);
int ConfigMgr_GetValueStringElem(void *c, const char *section, const char *key, int index, char **text, int *len);
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);
extern const char kMaxValue[] __asm__("d_000486f8") __attribute__((visibility("hidden")));
extern const char kMaxElemNo[] __asm__("d_00048704") __attribute__((visibility("hidden")));
extern const char kMaxElemValue[] __asm__("d_00048710") __attribute__((visibility("hidden")));
extern const char kId[] __asm__("d_00048728") __attribute__((visibility("hidden")));

static __inline__ int sTracer_ComparePrefix(const char *key, const char *prefix)
{
    return StarRec_PAL_strncmp(key, prefix, StarRec_PAL_strlen(prefix));
}

int Tracer_GetElemsOfTraceObject(TraceOwner *t, const char *name, char ***elems, int *count)
{
    int ret = 0;
    int rc = 0;
    int index = 0;
    int found = 0;
    int len = 0;
    const char *key = NULL;
    char *text = NULL;
    char *copy;
    TraceObj *n;

    if (t == NULL || elems == NULL || count == NULL || name == NULL) {
        ret = 3;
    } else {
        *count = 0;
        *elems = NULL;
        n = t->head;
        while (ret == 0 && n != NULL && found != 1) {
            if (StarRec_PAL_strcmp(name, n->name) == 0) {
                found = 1;
            } else {
                n = n->next;
            }
        }
        if (found != 1 && ret == 0) {
            ret = 2;
        } else if (found == 1 && ret == 0 && n != NULL && n->elemCount != 0) {
            *elems = internStarRec_PAL_malloc(n->elemCount * sizeof(char *));
            if (*elems == NULL) {
                ret = 1;
            } else {
                while (ret == 0 && (rc = ConfigMgr_GetKeyElem(t->cfg, name, index, &key, &len)) == 0) {
                    if (StarRec_PAL_strncmp(key, kMaxValue, len) != 0 && StarRec_PAL_strncmp(key, kMaxElemValue, len) != 0
                        && StarRec_PAL_strncmp(key, kMaxElemNo, len) != 0 && sTracer_ComparePrefix(key, kId) == 0) {
                        if (ConfigMgr_GetValueStringElem(t->cfg, n->name, key, 0, &text, &len) != 0) {
                            ret = 1;
                        } else if ((copy = internStarRec_PAL_malloc(len + 1)) == NULL) {
                            ret = 1;
                        } else if (StarRec_PAL_memcpy(copy, text, len) == NULL) {
                            ret = 1;
                        } else {
                            copy[len] = 0;
                            (*elems)[*count] = copy;
                            (*count)++;
                        }
                    }
                    index++;
                }
                if (rc != 9) {
                    ret = 1;
                }
                if (ret == 1) {
                    while (*count > 0) {
                        internStarRec_PAL_free((*elems)[*count - 1]);
                        (*elems)[*count - 1] = NULL;
                        (*count)--;
                    }
                    internStarRec_PAL_free(*elems);
                    *elems = NULL;
                    *count = 0;
                }
            }
        }
    }
    return ret;
}
