#include "scp.h"

typedef struct TraceObj {
    char *name;
    int maxValue;
    int maxElemValue;
    int maxElemNo;
    void *head;
    void *tail;
    int a24;
    struct TraceObj *next;
} TraceObj;

typedef struct TraceOwner {
    void *cfg;
    int count;
    void *file;
    TraceObj *head;
    TraceObj *tail;
} TraceOwner;

extern const char kMaxValue[] __asm__("d_000486f8") __attribute__((visibility("hidden")));
extern const char kMaxElemNo[] __asm__("d_00048704") __attribute__((visibility("hidden")));
extern const char kMaxElemValue[] __asm__("d_00048710") __attribute__((visibility("hidden")));

int ConfigMgr_SetValueIntegerList(void *c, const char *section, const char *key, int *values, unsigned int count);

int Tracer_AddTraceObject(TraceOwner *t, const char *name, int maxValue, int maxElemNo, int maxElemValue)
{
    int ret = 0;
    int found = 0;
    TraceObj *n;
    char *copy;
    unsigned int len;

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
        if (found == 1) {
            ret = 1;
        } else {
            n = internStarRec_PAL_malloc(sizeof(TraceObj));
            if (n == NULL) {
                ret = 1;
            } else if (ConfigMgr_SetValueIntegerList(t->cfg, name, kMaxValue, &maxValue, 1) != 0) {
                ret = 1;
                internStarRec_PAL_free(n);
            } else if (ConfigMgr_SetValueIntegerList(t->cfg, name, kMaxElemNo, &maxElemNo, 1) != 0) {
                ret = 1;
                internStarRec_PAL_free(n);
            } else if (ConfigMgr_SetValueIntegerList(t->cfg, name, kMaxElemValue, &maxElemValue, 1) != 0) {
                ret = 1;
                internStarRec_PAL_free(n);
            } else {
                len = StarRec_PAL_strlen(name);
                if (len == 0) {
                    internStarRec_PAL_free(n);
                    ret = 1;
                } else {
                    copy = internStarRec_PAL_malloc(len + 1);
                    if (copy == NULL) {
                        internStarRec_PAL_free(n);
                        ret = 1;
                    } else if (StarRec_PAL_strcpy(copy, name) == NULL) {
                        internStarRec_PAL_free(n);
                        internStarRec_PAL_free(copy);
                        ret = 1;
                    } else {
                        n->next = NULL;
                        n->maxElemNo = maxElemNo;
                        n->name = copy;
                        n->maxElemValue = maxElemValue;
                        n->maxValue = maxValue;
                        n->head = NULL;
                        n->tail = NULL;
                        if (t->tail == NULL) {
                            t->head = n;
                        } else {
                            t->tail->next = n;
                        }
                        t->tail = n;
                        t->count++;
                    }
                }
            }
        }
    }
    return ret;
}
