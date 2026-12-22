/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopConfig_FieldGet(const char *str, unsigned int len, int index, const char **field, unsigned int *fieldLen)
{
    int ret = 0;
    unsigned int i = 0;
    int n = 0;
    int found = 0;

    if (str == 0 || field == 0 || *field != 0 || fieldLen == 0)
        ret = 1;
    else {
        *field = str;
        *fieldLen = 0;
        while (i < len && !found) {
            if (*str == ',') {
                if (n == index)
                    found = 1;
                else {
                    n++;
                    *fieldLen = 0;
                    *field = str + 1;
                }
            } else
                *fieldLen += 1;
            i++;
            str++;
        }
        if (i == len && !found && n == index)
            found = 1;
        if (!found) {
            *field = 0;
            *fieldLen = 0;
            ret = 7;
        }
    }
    return ret;
}
