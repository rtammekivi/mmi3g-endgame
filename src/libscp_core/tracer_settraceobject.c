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
int ConfigMgr_GetValueIntegerElem(void *c, const char *section, const char *key, int index, int *value);
int ConfigMgr_SetValueIntegerList(void *c, const char *section, const char *key, int *values, unsigned int count);
extern const char kMaxValue[] __asm__("d_000486f8") __attribute__((visibility("hidden")));
extern const char kMaxElemNo[] __asm__("d_00048704") __attribute__((visibility("hidden")));
extern const char kMaxElemValue[] __asm__("d_00048710") __attribute__((visibility("hidden")));
extern const char kValue[] __asm__("d_00048720") __attribute__((visibility("hidden")));

static __inline__ int sTracer_ComparePrefix(const char *key, const char *prefix)
{
    return StarRec_PAL_strncmp(key, prefix, StarRec_PAL_strlen(prefix));
}

int Tracer_SetTraceObject(TraceOwner *t, const char *name, int maxValue, int maxElemNo, int maxElemValue)
{
    int ret = 0;
    int found = 0;
    int rc = 0;
    int index = 0;
    int len = 0;
    int value = 0;
    const char *key = NULL;
    TraceObj *n;

    if (t == NULL || name == NULL || maxValue < -1 || maxElemNo < -1 || maxElemValue < -1) {
        ret = 3;
    } else {
        n = t->head;
        while (ret == 0 && n != NULL && found != 1) {
            if (StarRec_PAL_strcmp(name, n->name) == 0) {
                found = 1;
            } else {
                n = n->next;
            }
        }
        if (found != 1) {
            ret = 2;
        } else {
            if (n != NULL) {
                n->elemMax = 0;
                while (ret == 0 && (rc = ConfigMgr_GetKeyElem(t->cfg, n->name, index, &key, &len)) == 0) {
                    if (StarRec_PAL_strncmp(key, kMaxValue, len) != 0 && StarRec_PAL_strncmp(key, kMaxElemValue, len) != 0
                        && StarRec_PAL_strncmp(key, kMaxElemNo, len) != 0 && sTracer_ComparePrefix(key, kValue) == 0) {
                        if (ConfigMgr_GetValueIntegerElem(t->cfg, n->name, key, 0, &value) != 0) {
                            ret = 1;
                        } else if (value > n->elemMax) {
                            n->elemMax = value;
                        }
                    }
                    index++;
                }
                if (rc != 9) {
                    ret = 1;
                } else {
                    if (maxValue != -1 && maxValue < n->elemSum) {
                        ret = 4;
                    } else if (maxElemNo != -1 && maxElemNo < n->elemCount) {
                        ret = 5;
                    } else if (maxElemValue != -1 && maxElemValue < n->elemMax) {
                        ret = 5;
                    }
                }
            }
            if (ret == 0 && n != NULL) {
                if (ConfigMgr_SetValueIntegerList(t->cfg, name, kMaxValue, &maxValue, 1) != 0) {
                    internStarRec_PAL_free(NULL);
                    ret = 1;
                } else {
                    n->maxValue = maxValue;
                }
            }
            if (ret == 0 && n != NULL) {
                if (ConfigMgr_SetValueIntegerList(t->cfg, name, kMaxElemNo, &maxElemNo, 1) != 0) {
                    internStarRec_PAL_free(NULL);
                    ret = 1;
                } else {
                    n->maxElemNo = maxElemNo;
                }
            }
            if (ret == 0 && n != NULL) {
                if (ConfigMgr_SetValueIntegerList(t->cfg, name, kMaxElemValue, &maxElemValue, 1) != 0) {
                    internStarRec_PAL_free(NULL);
                    ret = 1;
                } else {
                    n->maxElemValue = maxElemValue;
                }
            }
        }
    }
    return ret;
}
