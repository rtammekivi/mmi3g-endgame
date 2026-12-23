#include "scp.h"

typedef struct GaConfig {
    StarRec_PAL_Mutex mutex;
} GaConfig;

typedef struct GaString {
    char *text;
} GaString;

char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int size);
int ConfigMgr_FreeStringArray(void *c, char ***array);
int dynstring_init(GaString **ds);
int dynstring_deInit(GaString **ds);
int dynstring_reset(GaString *ds);
int dynstring_append(GaString *ds, const char *format, ...);
int sConfigMgr_GetValueString(GaConfig *c, const char *section, const char *key, const char **value, int *len)
    __asm__("FUN_0000e0f8");

int ConfigMgr_GetValueArrayEx(GaConfig *c, const char *prefix, const char *key, char ***out)
{
    int ret = 0;
    const char *text = NULL;
    GaString *ds = NULL;
    int len = 0;
    int done = 0;
    unsigned int n = 0;
    unsigned int i;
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
            if (dynstring_init(&ds) != 0) {
                ret = 3;
            } else {
                i = 0;
                do {
                    text = NULL;
                    len = 0;
                    ret = 3;
                    if (dynstring_reset(ds) == 0 && dynstring_append(ds, "%s_%d", key, i + 1) == 0) {
                        ret = sConfigMgr_GetValueString(c, prefix, ds->text, &text, &len);
                        switch (ret) {
                        case 0:
                            n++;
                            break;
                        case 9:
                            done = 1;
                            ret = n == 0 ? 9 : 0;
                            break;
                        default:
                            break;
                        }
                    }
                    i++;
                } while ((done != 1) & (ret == 0));
                if (ret == 0) {
                    if ((*out = internStarRec_PAL_calloc(n + 1, 4)) == NULL) {
                        ret = 4;
                    } else {
                        p = *out;
                        for (i = 0; (n > i) & (ret == 0); i++) {
                            text = NULL;
                            len = 0;
                            if (dynstring_reset(ds) != 0 || dynstring_append(ds, "%s_%d", key, i + 1) != 0 ||
                                sConfigMgr_GetValueString(c, prefix, ds->text, &text, &len) != 0) {
                                ret = 3;
                            } else if ((*p = internStarRec_PAL_calloc(len + 1, 1)) == NULL) {
                                ret = 4;
                            } else {
                                StarRec_PAL_strncpy(*p, text, len);
                                p++;
                            }
                        }
                        if (ret != 0) {
                            ConfigMgr_FreeStringArray(c, out);
                        }
                    }
                }
                if (dynstring_deInit(&ds) != 0) {
                    ret = 3;
                }
            }
            if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
                ret = 3;
            }
        }
    }
    return ret;
}
