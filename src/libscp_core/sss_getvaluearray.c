#include "scp.h"

typedef struct VaHolder {
    int a0;
    int a4;
    void *cfg;
} VaHolder;

char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int size);
int ConfigMgr_GetNumValueElems(void *c, const char *section, const char *key, unsigned int *count);
int ConfigMgr_GetValueStringElem(void *c, const char *section, const char *key, int index, const char **value, int *len);
unsigned int sSSS_GetValueArray(VaHolder *h, const char *section, const char *key, char ***out) __asm__("FUN_00033cb4");

unsigned int sSSS_GetValueArray(VaHolder *h, const char *section, const char *key, char ***out)
{
    unsigned int ret = 0;
    char *item = NULL;
    const char *text = NULL;
    int len = 0;
    unsigned int n = 0;
    unsigned int i;
    int rc;
    char **p;

    if (h == NULL) {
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
    } else {
        rc = ConfigMgr_GetNumValueElems(h->cfg, section, key, &n);
        if (rc != 0) {
            ret = 7 - (rc == 9);
        }
        if (ret == 0) {
            *out = internStarRec_PAL_calloc(n + 1, 4);
            if (*out == NULL) {
                ret = 5;
            } else {
                i = 0;
                while (i < n && ret == 0) {
                    if (ConfigMgr_GetValueStringElem(h->cfg, section, key, i, &text, &len) != 0) {
                        ret = 7;
                    } else {
                        item = internStarRec_PAL_calloc(len + 1, 1);
                        if (item == NULL) {
                            ret = 5;
                        } else {
                            StarRec_PAL_strncpy(item, text, len);
                            (*out)[i] = item;
                            item = NULL;
                        }
                    }
                    i++;
                }
                if (ret != 0) {
                    if (item != NULL) {
                        internStarRec_PAL_free(item);
                    }
                    if (*out != NULL) {
                        p = *out;
                        while (*p != NULL) {
                            internStarRec_PAL_free(*p++);
                        }
                        internStarRec_PAL_free(*out);
                        *out = NULL;
                    }
                }
            }
        }
    }
    return ret;
}
