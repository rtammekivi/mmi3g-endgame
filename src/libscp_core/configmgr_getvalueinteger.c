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
