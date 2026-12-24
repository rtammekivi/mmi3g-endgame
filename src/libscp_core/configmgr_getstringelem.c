#include "scp.h"

int sConfigMgr_GetValueString(void *c, const char *section, const char *key, char **value, int *len)
    __asm__("FUN_0000e0f8");
int sConfigMgr_GetValueStringElem(void *c, const char *section, const char *key, int index, char **value, int *len)
    __asm__("FUN_0000e1b8");

static inline int sConfigMgr_SplitElem(char **value, int index, int *len)
{
    int ret = 9;
    int done = 0;
    int n = 0;
    int count = 0;
    unsigned char *p;
    unsigned char *start;
    unsigned char c;

    if (value == NULL) {
        ret = 2;
    } else if (len == NULL) {
        ret = 2;
    } else {
        p = (unsigned char *)*value;
        start = p;
        do {
            c = *p;
            if (c == ',' || c == 0) {
                if (n == index || *p == 0) {
                    if (n == index) {
                        *value = (char *)start;
                        *len = count;
                        ret = 0;
                    } else {
                        *value = NULL;
                        *len = 0;
                    }
                    done = 1;
                } else {
                    p++;
                    start = p;
                    n++;
                    count = 0;
                }
            } else {
                p++;
                count++;
            }
        } while (done != 1);
    }
    return ret;
}

int sConfigMgr_GetValueStringElem(void *c, const char *section, const char *key, int index, char **value, int *len)
{
    int ret = sConfigMgr_GetValueString(c, section, key, value, len);

    if (ret != 0) {
        return ret;
    }
    return sConfigMgr_SplitElem(value, index, len);
}
