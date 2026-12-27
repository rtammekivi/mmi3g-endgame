/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIPConfData_GetListElem(int elem, const char **str, int *len)
{
    int ret = 1;
    int no = 0;
    int cnt = 0;
    int found = 0;
    const char *start;
    const unsigned char *p;

    if (str == 0 || len == 0)
        return 5;
    start = *str;
    p = (const unsigned char *)start;
    while (!found) {
        if (*p == ',' || *p == 0) {
            if (no == elem || *p == 0) {
                if (no == elem) {
                    *str = start;
                    *len = cnt;
                } else {
                    ret = 3;
                    *str = 0;
                    *len = 0;
                }
                found = 1;
            } else {
                p++;
                cnt = 0;
                no++;
                start = (const char *)p;
            }
        } else {
            p++;
            cnt++;
        }
    }
    return ret;
}
