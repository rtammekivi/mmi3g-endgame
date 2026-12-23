#include "scp.h"

typedef struct TraceObj {
    char *name;
    int a;
    int b;
    int c;
    int elemCount;
    int elemSum;
    int a24;
    struct TraceObj *next;
} TraceObj;

typedef struct TraceOwner {
    void *cfg;
    int a[2];
    TraceObj *head;
} TraceOwner;

int ConfigMgr_GetKeyElem(void *c, const char *section, int index, const char **key, int *len);
int ConfigMgr_GetValueIntegerElem(void *c, const char *section, const char *key, int index, int *value);
int ConfigMgr_DeleteKey(void *c, const char *section, const char *key);
extern const char kMaxValue[] __asm__("d_000486f8") __attribute__((visibility("hidden")));
extern const char kMaxElemNo[] __asm__("d_00048704") __attribute__((visibility("hidden")));
extern const char kMaxElemValue[] __asm__("d_00048710") __attribute__((visibility("hidden")));
extern const char kValue[] __asm__("d_00048720") __attribute__((visibility("hidden")));

static __inline__ int sTracer_ComparePrefix(const char *key, const char *prefix)
{
    return StarRec_PAL_strncmp(key, prefix, StarRec_PAL_strlen(prefix));
}

int Tracer_DeleteElemsOfTraceObject(TraceOwner *t, const char *name)
{
    int ret = 0;
    int found = 0;
    int index = 0;
    int len = 0;
    int value = 0;
    const char *key = NULL;
    TraceObj *n;

    if (t == NULL || name == NULL) {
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
        if (found == 1 && ret == 0 && n != NULL) {
            while (ret == 0 && ConfigMgr_GetKeyElem(t->cfg, n->name, index, &key, &len) == 0) {
                if (StarRec_PAL_strncmp(key, kMaxValue, len) == 0 || StarRec_PAL_strncmp(key, kMaxElemValue, len) == 0
                    || StarRec_PAL_strncmp(key, kMaxElemNo, len) == 0) {
                    index++;
                } else {
                    value = 0;
                    if (sTracer_ComparePrefix(key, kValue) == 0) {
                        if (ConfigMgr_GetValueIntegerElem(t->cfg, n->name, key, 0, &value) != 0) {
                            ret = 1;
                        } else if (ConfigMgr_DeleteKey(t->cfg, n->name, key) != 0) {
                            ret = 1;
                        } else {
                            n->elemSum -= value;
                            n->elemCount--;
                        }
                    } else if (ConfigMgr_DeleteKey(t->cfg, n->name, key) != 0) {
                        ret = 1;
                    }
                }
            }
        } else if (found != 1 && ret == 0) {
            ret = 2;
        }
    }
    return ret;
}
