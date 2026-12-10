#include "scp.h"

typedef struct GaConfig {
    StarRec_PAL_Mutex mutex;
} GaConfig;

char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int size);
int ConfigMgr_FreeStringArray(void *c, char ***array);
int sConfigMgr_GetValueStringElem(GaConfig *c, const char *section, const char *key, int index, const char **value,
                                  int *len) __asm__("FUN_0000e1b8");
int sConfigMgr_GetNumValueElems(GaConfig *c, const char *section, const char *key, unsigned int *count)
    __asm__("FUN_0000e264");

int ConfigMgr_GetValueArray(GaConfig *c, const char *prefix, const char *key, char ***out)
{
    int ret = 0;
    const char *text = NULL;
    int len = 0;
    unsigned int n = 0;
    unsigned int i = 0;
    char **p;

    if (c == NULL) {
        ret = 1;
    } else if (key == NULL) {
        ret = 2;
    } else if (*key == 0) {
        ret = 2;
    } else if (out == NULL) {
        ret = 2;
    } else if (*out != NULL) {
        ret = 2;
    } else {
        ret = 3;
        if (StarRec_PAL_MutexWait(c->mutex) == 0) {
            ret = sConfigMgr_GetNumValueElems(c, prefix, key, &n);
            if (ret != 0 && ret != 9) {
            } else if ((*out = internStarRec_PAL_calloc(n + 1, 4)) == NULL) {
                ret = 4;
            } else {
                p = *out;
                while (n > i && ret == 0) {
                    text = NULL;
                    len = 0;
                    ret = sConfigMgr_GetValueStringElem(c, prefix, key, i, &text, &len);
                    if (ret == 0) {
                        if ((*p = internStarRec_PAL_calloc(len + 1, 1)) == NULL) {
                            ret = 4;
                        } else {
                            StarRec_PAL_strncpy(*p, text, len);
                            p++;
                        }
                    }
                    i++;
                }
                if (ret != 0) {
                    ConfigMgr_FreeStringArray(c, out);
                }
            }
            if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
                ret = 3;
            }
        }
    }
    return ret;
}
