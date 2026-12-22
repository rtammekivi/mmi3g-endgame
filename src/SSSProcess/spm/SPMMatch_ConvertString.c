/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"

int StarRecUniConv_UTF8ToX(void *conv, const char *str, void *out, unsigned *size);
void *internStarRec_PAL_realloc(void *p, unsigned size);
int SPMMatch_ConvertString(struct SPMMatcher *matcher, const char *str, unsigned encoding,
                           const void **out) __asm__("FUN_080795f8");

int SPMMatch_ConvertString(struct SPMMatcher *matcher, const char *str, unsigned encoding, const void **out)
{
    void *p;
    unsigned size = 0;
    int ret = 1;

    if (matcher == 0 || str == 0 || out == 0) {
        ret = 0;
    } else {
        switch (encoding) {
        case 1:
        case 2:
            if (StarRecUniConv_UTF8ToX(matcher->uniConv, str, 0, &size) != 0) {
                ret = 0;
            } else if (size > matcher->wideSize) {
                p = internStarRec_PAL_realloc(matcher->wide, size);
                if (p == 0) {
                    ret = 0;
                } else {
                    matcher->wide = p;
                    matcher->wideSize = size;
                }
            }
            if (ret == 1) {
                if (StarRecUniConv_UTF8ToX(matcher->uniConv, str, &matcher->wide, &matcher->wideSize) != 0)
                    ret = 0;
                else
                    *out = matcher->wide;
            }
            break;
        case 3:
            *out = str;
            break;
        default:
            ret = 0;
            break;
        }
    }
    return ret;
}
