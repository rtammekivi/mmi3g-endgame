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

typedef struct Tracer {
    void *cfg;
    int count;
    char *file;
    TraceObj *head;
    TraceObj *tail;
    void *text;
} Tracer;

static const char kEmpty[] __attribute__((aligned(4))) = "";
static const char kMode[] __attribute__((aligned(4))) = "crb";
extern const char kStar[] __asm__("d_000486f4") __attribute__((visibility("hidden")));
extern const char kMaxValue[] __asm__("d_000486f8") __attribute__((visibility("hidden")));
extern const char kMaxElemNo[] __asm__("d_00048704") __attribute__((visibility("hidden")));
extern const char kMaxElemValue[] __asm__("d_00048710") __attribute__((visibility("hidden")));
extern const char kValue[] __asm__("d_00048720") __attribute__((visibility("hidden")));

int ConfigMgr_Init(void **c);
int ConfigMgr_DeInit(void **c);
int ConfigMgr_LoadFile(void *c, const char *file, const char *section);
int ConfigMgr_GetPrefixElem(void *c, int index, const char **value, int *len);
int ConfigMgr_GetKeyElem(void *c, const char *section, int index, const char **key, int *len);
int ConfigMgr_GetValueIntegerElem(void *c, const char *section, const char *key, int index, int *value);
int ConfigMgr_SetValueIntegerList(void *c, const char *section, const char *key, int *values, int count);
int dynstring_init(void **ds);
char *StarRec_PAL_strcpy(char *d, const char *s);
void *StarRec_PAL_fopen(const char *name, const char *mode);
int StarRec_PAL_fclose(void *f);
int StarRec_PAL_remove(const char *name);
int Tracer_DeInit(Tracer **pt);

static __inline__ int sTracer_ComparePrefix(const char *key, const char *prefix)
{
    return StarRec_PAL_strncmp(key, prefix, StarRec_PAL_strlen(prefix));
}

static __inline__ int sTracer_LoadObject(Tracer *t, TraceObj *n)
{
    int ret = 0;
    int rc = 0;
    int index = 0;
    int len = 0;
    int value = 0;
    const char *key = NULL;

    if (t == NULL) {
        ret = 1;
    } else if (n == NULL) {
        ret = 1;
    } else {
        n->maxElemNo = -1;
        n->maxElemValue = -1;
        n->maxValue = -1;
        n->elemCount = 0;
        n->elemSum = 0;
        n->elemMax = 0;
        n->next = NULL;
        value = -1;
        if (ConfigMgr_SetValueIntegerList(t->cfg, n->name, kMaxValue, &value, 1) != 0) {
            ret = 1;
            internStarRec_PAL_free(n);
            n = NULL;
        } else if (ConfigMgr_SetValueIntegerList(t->cfg, n->name, kMaxElemNo, &value, 1) != 0) {
            ret = 1;
            internStarRec_PAL_free(n);
            n = NULL;
        } else if (ConfigMgr_SetValueIntegerList(t->cfg, n->name, kMaxElemValue, &value, 1) != 0) {
            ret = 1;
            internStarRec_PAL_free(n);
            n = NULL;
        }
        if (n != NULL) {
            while (ret == 0 && (rc = ConfigMgr_GetKeyElem(t->cfg, n->name, index, &key, &len)) == 0) {
                if (StarRec_PAL_strncmp(key, kMaxValue, len) != 0 && StarRec_PAL_strncmp(key, kMaxElemValue, len) != 0
                    && StarRec_PAL_strncmp(key, kMaxElemNo, len) != 0 && sTracer_ComparePrefix(key, kValue) == 0) {
                    if (ConfigMgr_GetValueIntegerElem(t->cfg, n->name, key, 0, &value) != 0) {
                        ret = 1;
                    } else {
                        if (value > n->elemMax) {
                            n->elemMax = value;
                        }
                        n->elemSum += value;
                        n->elemCount++;
                    }
                }
                index++;
            }
            if (rc != 9) {
                ret = 1;
            } else {
                n->next = NULL;
            }
        }
    }
    return ret;
}

int Tracer_Init(Tracer **out, const char *file)
{
    int ret = 0;
    void *cfg = NULL;
    Tracer *t = NULL;
    const char *prefix = NULL;
    int index = 0;
    int len = 0;
    void *text = NULL;
    char *name;
    TraceObj *n;
    void *f;
    int rc;

    if (out == NULL || file == NULL || StarRec_PAL_strcmp(file, kEmpty) == 0) {
        ret = 3;
    } else if (ConfigMgr_Init(&cfg) != 0) {
        ret = 1;
    } else {
        len = StarRec_PAL_strlen(file);
        if (len == 0) {
            ConfigMgr_DeInit(&cfg);
            ret = 1;
        } else {
            name = internStarRec_PAL_malloc(len + 1);
            if (name == NULL) {
                ConfigMgr_DeInit(&cfg);
                ret = 1;
            } else if (StarRec_PAL_strcpy(name, file) == NULL) {
                internStarRec_PAL_free(name);
                ConfigMgr_DeInit(&cfg);
                ret = 1;
            } else if (dynstring_init(&text) != 0) {
                internStarRec_PAL_free(name);
                ConfigMgr_DeInit(&cfg);
                ret = 1;
            } else {
                t = internStarRec_PAL_malloc(sizeof(Tracer));
                if (t == NULL) {
                    ConfigMgr_DeInit(&cfg);
                    ret = 1;
                    internStarRec_PAL_free(name);
                } else {
                    t->file = name;
                    t->cfg = cfg;
                    t->count = 0;
                    t->text = text;
                    t->head = NULL;
                    t->tail = NULL;
                    *out = t;
                }
            }
        }
    }
    if (ret == 0 && t != NULL) {
        f = StarRec_PAL_fopen(file, kMode);
        if (f == NULL) {
            StarRec_PAL_remove(file);
        } else if (StarRec_PAL_fclose(f) != 0) {
            ret = 1;
        } else {
            rc = ConfigMgr_LoadFile(cfg, file, kStar);
            if (rc != 0) {
                if (rc != 9) {
                    ret = 1;
                }
            } else {
                while (ret == 0 && ConfigMgr_GetPrefixElem(cfg, index, &prefix, &len) == 0) {
                    n = internStarRec_PAL_malloc(sizeof(TraceObj));
                    if (n == NULL) {
                        ret = 1;
                    } else {
                        len = StarRec_PAL_strlen(prefix);
                        if (len == 0) {
                            internStarRec_PAL_free(n);
                            ret = 1;
                        } else {
                            name = internStarRec_PAL_malloc(len + 1);
                            if (name == NULL) {
                                internStarRec_PAL_free(n);
                                ret = 1;
                            } else if (StarRec_PAL_strcpy(name, prefix) == NULL) {
                                internStarRec_PAL_free(n);
                                internStarRec_PAL_free(name);
                                ret = 1;
                            } else {
                                n->name = name;
                                if (sTracer_LoadObject(t, n) != 0) {
                                    ret = 1;
                                } else {
                                    if (t->tail == NULL) {
                                        t->head = n;
                                        t->tail = n;
                                    } else {
                                        t->tail->next = n;
                                        t->tail = n;
                                    }
                                    t->count++;
                                }
                            }
                        }
                    }
                    index++;
                }
            }
        }
    }
    if (ret != 0 && out != NULL) {
        Tracer_DeInit(out);
        *out = NULL;
    }
    return ret;
}
