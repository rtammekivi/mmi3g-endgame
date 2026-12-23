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
extern const char kMaxValue[] __asm__("d_000486f8") __attribute__((visibility("hidden")));
extern const char kMaxElemNo[] __asm__("d_00048704") __attribute__((visibility("hidden")));
extern const char kMaxElemValue[] __asm__("d_00048710") __attribute__((visibility("hidden")));
extern const char kValue[] __asm__("d_00048720") __attribute__((visibility("hidden")));

static __inline__ int sTracer_ComparePrefix(const char *key, const char *prefix)
{
    return StarRec_PAL_strncmp(key, prefix, StarRec_PAL_strlen(prefix));
}

int Tracer_GetCurrTraceObject(TraceOwner *t, const char *name, int *sum, int *count, int *max)
{
    int ret = 0;
    int found = 0;
    int rc = 0;
    int index = 0;
    int len = 0;
    int value = 0;
    const char *key = NULL;
    TraceObj *n;

    if (t == NULL || name == NULL || sum == NULL || count == NULL || max == NULL) {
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
        if (found == 1) {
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
                    *sum = 0;
                    *max = 0;
                    *count = 0;
                } else {
                    *sum = n->elemSum;
                    *max = n->elemMax;
                    *count = n->elemCount;
                }
            } else {
                ret = 1;
            }
        } else {
            ret = 2;
            *sum = 0;
            *max = 0;
            *count = 0;
        }
    }
    return ret;
}
