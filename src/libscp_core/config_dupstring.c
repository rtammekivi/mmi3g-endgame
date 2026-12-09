#include "scp.h"

typedef struct DupOwner {
    int a[2];
    void *config;
} DupOwner;

int ConfigMgr_GetValueString(void *c, const char *section, const char *key, const char **value, int *len);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int size);
int sConfig_DupString(DupOwner *o, const char *section, const char *key, char **out) __asm__("FUN_00033c20");

int sConfig_DupString(DupOwner *o, const char *section, const char *key, char **out)
{
    int ret = 0;
    const char *text = NULL;
    int len = 0;

    if (o == NULL) {
        ret = 1;
    } else if (section == NULL) {
        ret = 1;
    } else if (*section == 0) {
        ret = 1;
    } else if (key == NULL) {
        ret = 1;
    } else if (*key == 0) {
        ret = 1;
    } else if (out == NULL) {
        ret = 1;
    } else if (ConfigMgr_GetValueString(o->config, section, key, &text, &len) != 0) {
        ret = 7;
    } else {
        *out = internStarRec_PAL_calloc(len + 1, 1);
        if (*out == NULL) {
            ret = 5;
        } else {
            StarRec_PAL_strncpy(*out, text, len);
        }
    }
    return ret;
}
