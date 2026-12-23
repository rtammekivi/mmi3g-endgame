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
    int a4[2];
    TraceObj *head;
    TraceObj *tail;
    char **text;
} Tracer;

int ConfigMgr_GetValueStringElem(void *c, const char *section, const char *key, int index, char **text, int *len);
int ConfigMgr_GetValueIntegerElem(void *c, const char *section, const char *key, int index, int *value);
int ConfigMgr_SetValueIntegerList(void *c, const char *section, const char *key, int *values, unsigned int count);
int ConfigMgr_SetValueString(void *c, const char *section, const char *key, const char *value);
unsigned short sHash_Name16(const char *name) __asm__("FUN_00023144");
int sNameFmt_Set(Tracer *t, const char *name, unsigned short n, int sub) __asm__("FUN_00023174");
extern const char kId[] __asm__("d_00048728") __attribute__((visibility("hidden")));
extern const char kValue[] __asm__("d_00048720") __attribute__((visibility("hidden")));

int Tracer_AddElem(Tracer *t, const char *object, const char *name, int value)
{
    int ret = 0;
    int rc = 0;
    int found = 0;
    int old = 0;
    char *text = NULL;
    int len = 0;
    unsigned short hash;
    int idx = 0;
    TraceObj *n;

    if (t == NULL || object == NULL || name == NULL) {
        ret = 3;
    } else {
        n = t->head;
        while (n != NULL && found != 1) {
            if (StarRec_PAL_strcmp(object, n->name) == 0) {
                found = 1;
            } else {
                n = n->next;
            }
        }
        if (found == 1 && n != NULL) {
            if (n->maxElemValue != -1 && value > n->maxElemValue) {
                ret = 4;
            } else if (n->maxValue != -1 && n->elemSum + value > n->maxValue) {
                ret = 4;
            } else {
                found = 0;
                hash = sHash_Name16(name);
                while (rc == 0 && found != 1) {
                    ret = sNameFmt_Set(t, kId, hash, idx);
                    if (ret == 0) {
                        rc = ConfigMgr_GetValueStringElem(t->cfg, object, *t->text, 0, &text, &len);
                        if (rc == 0) {
                            if (StarRec_PAL_strncmp(name, text, len) == 0) {
                                found = 1;
                            } else {
                                idx++;
                            }
                        } else if (rc != 9) {
                            ret = 1;
                        }
                    }
                }
                if (ret == 0) {
                    if (found == 1) {
                        ret = sNameFmt_Set(t, kValue, hash, idx);
                        if (ret == 0) {
                            rc = ConfigMgr_GetValueIntegerElem(t->cfg, object, *t->text, 0, &old);
                            if (rc != 0) {
                                ret = 1;
                            } else {
                                value += old;
                                if (value <= 0) {
                                    ret = 3;
                                } else if (n->maxElemValue != -1 && value > n->maxElemValue) {
                                    ret = 4;
                                } else {
                                    rc = ConfigMgr_SetValueIntegerList(t->cfg, n->name, *t->text, &value, 1);
                                    if (rc != 0) {
                                        ret = 1;
                                    } else {
                                        n->elemSum += value;
                                    }
                                }
                            }
                        }
                    } else if (n->maxElemNo != -1 && n->maxElemNo == n->elemCount) {
                        ret = 5;
                    } else if (value < 0) {
                        ret = 3;
                    } else {
                        ret = 1;
                        rc = ConfigMgr_SetValueString(t->cfg, n->name, *t->text, name);
                        if (rc == 0) {
                            ret = sNameFmt_Set(t, kValue, hash, idx);
                            if (ret == 0) {
                                rc = ConfigMgr_SetValueIntegerList(t->cfg, n->name, *t->text, &value, 1);
                                if (rc != 0) {
                                    ret = 1;
                                } else {
                                    n->elemSum += value;
                                    n->elemCount++;
                                }
                            }
                        }
                    }
                }
            }
        } else {
            ret = 2;
        }
    }
    return ret;
}
