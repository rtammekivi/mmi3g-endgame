#include "scp.h"

int ConfigMgr_GetValueStringElem(void *c, const char *section, const char *key, int index, const char **text, int *len);
int strtoi(const char *text, int len, int *value);

int ConfigMgr_GetValueIntegerElem(void *c, const char *section, const char *key, int index, int *value)
{
    int ret = 0;
    const char *text = NULL;
    int len = 0;

    ret = 1;
    if (c != NULL) {
        ret = 2;
        if (key != NULL) {
            if (*key != 0) {
                if (value != NULL) {
                    ret = ConfigMgr_GetValueStringElem(c, section, key, index, &text, &len);
                    if (ret == 0) {
                        if (strtoi(text, len, value) != 1) {
                            ret = 3;
                        }
                    }
                }
            }
        }
    }
    return ret;
}

int ConfigMgr_GetValueIntegerElemDef(void *c, const char *section, const char *key, int index, int min, int max,
                                     int def, int *value)
{
    int ret;

    ret = 1;
    if (c != NULL) {
        ret = 2;
        if (key != NULL) {
            if (*key != 0) {
                if (min <= max) {
                    if (def >= min) {
                        if (def <= max) {
                            ret = ConfigMgr_GetValueIntegerElem(c, section, key, index, value);
                            switch (ret) {
                            case 0:
                                if (min > *value) {
                                    *value = min;
                                }
                                if (max < *value) {
                                    *value = max;
                                }
                                break;
                            case 9:
                                *value = def;
                                ret = 0;
                                break;
                            default:
                                ret = 3;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}
