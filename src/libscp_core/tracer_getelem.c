#include "scp.h"

typedef struct Tracer {
    void *cfg;
    int a4[4];
    char **text;
} Tracer;

int ConfigMgr_GetValueStringElem(void *c, const char *section, const char *key, int index, char **text, int *len);
int ConfigMgr_GetValueIntegerElem(void *c, const char *section, const char *key, int index, int *value);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
unsigned short sHash_Name16(const char *name) __asm__("FUN_00023144");
int sNameFmt_Set(Tracer *t, const char *name, unsigned short n, int sub) __asm__("FUN_00023174");
extern const char kId[] __asm__("d_00048728") __attribute__((visibility("hidden")));
extern const char kValue[] __asm__("d_00048720") __attribute__((visibility("hidden")));

int Tracer_GetElem(Tracer *t, const char *section, const char *name, int *value)
{
    int ret = 0;
    int rc = 0;
    int found = 0;
    char *text = NULL;
    int len = 0;
    unsigned short hash;
    int idx = 0;

    if (t == NULL || section == NULL || name == NULL || value == NULL) {
        ret = 3;
    } else {
        hash = sHash_Name16(name);
        do {
            __asm__("" : "+r" (rc));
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
                    if (rc != 9) {
                        ret = 1;
                    } else {
                        ret = 2;
                    }
                }
            }
        } while (rc == 0 && found != 1);
        if (ret == 0) {
            ret = sNameFmt_Set(t, kValue, hash, idx);
            if (ret == 0) {
                if (ConfigMgr_GetValueIntegerElem(t->cfg, section, *t->text, 0, value) != 0) {
                    ret = 1;
                }
            }
        }
    }
    return ret;
}
