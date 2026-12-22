/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

struct GdmResValue *GdmRes_IntToString(struct GdmRes *res, int value)
{
    int digits = 0;
    int sign = 1;
    int n = value;
    int quot;
    int i;
    struct GdmResValue *str;

    do {
        n /= 10;
        digits++;
    } while (n != 0);
    n = value;
    if (value < 0) {
        digits++;
        sign = -1;
    }
    str = GdmRes_NewString(res, digits);
    if (res->error != 0)
        return 0;
    for (i = digits - 1; i >= 0; i--) {
        if (i == 0 && value < 0)
            str->u.str[0] = '-';
        else {
            quot = n / 10;
            str->u.str[i] = (n - quot * 10) * sign + '0';
            n = quot;
        }
    }
    return str;
}
