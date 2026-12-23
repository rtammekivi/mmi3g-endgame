#include "scp.h"

typedef struct TraceObj {
    char *name;
    int a;
    int b;
    int c;
    int elemCount;
    int elemSum;
    int maxValue;
    struct TraceObj *next;
} TraceObj;

typedef struct Tracer {
    void *cfg;
    int a4[2];
    TraceObj *head;
    int a16;
    char **text;
} Tracer;

int ConfigMgr_GetValueStringElem(void *c, const char *section, const char *key, int index, char **text, int *len);
int ConfigMgr_GetValueIntegerElem(void *c, const char *section, const char *key, int index, int *value);
int ConfigMgr_DeleteKey(void *c, const char *section, const char *key);
unsigned short sHash_Name16(const char *name) __asm__("FUN_00023144");
int sNameFmt_Set(Tracer *t, const char *name, unsigned short n, int sub) __asm__("FUN_00023174");
extern const char kId[] __asm__("d_00048728") __attribute__((visibility("hidden")));
extern const char kValue[] __asm__("d_00048720") __attribute__((visibility("hidden")));

int Tracer_DeleteElem(Tracer *t, const char *section, const char *name)
{
    int ret = 0;
    int rc = 0;
    int value = 0;
    unsigned short hash;
    int idx = 0;
    int len = 0;
    char *text = NULL;
    _Bool found;
    TraceObj *n;

    if (t == NULL || section == NULL || name == NULL) {
        ret = 3;
    } else {
        hash = sHash_Name16(name);
        found = 0;
        do {
            ret = sNameFmt_Set(t, kId, hash, idx);
            if (ret == 0) {
                rc = ConfigMgr_GetValueStringElem(t->cfg, section, *t->text, 0, &text, &len);
                if (rc == 0) {
                    if (StarRec_PAL_strncmp(name, text, len) == 0) {
                        found = 1;
                    } else {
                        idx++;
                    }
                } else {
                    ret = (rc == 9) ? 2 : 1;
                }
            }
        } while ((rc == 0) & !found);
        if (ret == 0) {
            ret = sNameFmt_Set(t, kValue, hash, idx);
            if (ret == 0) {
                ret = 1;
                rc = ConfigMgr_GetValueIntegerElem(t->cfg, section, *t->text, 0, &value);
                if (rc == 0) {
                    rc = ConfigMgr_DeleteKey(t->cfg, section, *t->text);
                    if (rc == 0) {
                        ret = sNameFmt_Set(t, kId, hash, idx);
                        if (ret == 0 && ConfigMgr_DeleteKey(t->cfg, section, *t->text) == 0) {
                            n = t->head;
                            found = 0;
                            while ((n != NULL) & (found != 1)) {
                                if (StarRec_PAL_strcmp(section, n->name) == 0) {
                                    found = 1;
                                } else {
                                    n = n->next;
                                }
                            }
                            if (found == 1 && n != NULL) {
                                n->elemSum -= value;
                                n->elemCount--;
                            } else {
                                ret = 1;
                            }
                        } else {
                            ret = 1;
                        }
                    }
                }
            }
        }
    }
    return ret;
}
