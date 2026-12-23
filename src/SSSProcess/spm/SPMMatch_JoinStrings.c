/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"

void *StarRec_PAL_memset(void *p, int c, unsigned size);
unsigned StarRec_PAL_strlen(const char *s);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned size);
void *internStarRec_PAL_calloc(unsigned count, unsigned size);
void *internStarRec_PAL_realloc(void *p, unsigned size);
int SPMMatch_JoinStrings(const char **strings, unsigned count, char **str, unsigned *size, unsigned *length) __asm__("FUN_080796b4");

extern char s_0814928c[];

int SPMMatch_JoinStrings(const char **strings, unsigned count, char **str, unsigned *size, unsigned *length)
{
    int ret = 1;
    unsigned i = 0;
    unsigned pos = 0;
    unsigned len;
    char *p;

    if (strings == 0 || str == 0 || length == 0 || size == 0) {
        ret = 1;
    } else {
        if (*str != 0)
            StarRec_PAL_memset(*str, 0, *size);
        while (i < count) {
            len = StarRec_PAL_strlen(strings[i]);
            if (len != 0) {
                if (pos + len + 1 > *size) {
                    if (*size == 0) {
                        *size = (len + 1) * 3;
                        *str = internStarRec_PAL_calloc(*size, 1);
                        if (*str == 0) {
                            ret = 0;
                            pos = 0;
                            *size = 0;
                        }
                    } else {
                        *size = (pos + len + 1) * 2;
                        p = internStarRec_PAL_realloc(*str, *size);
                        if (p == 0) {
                            internStarRec_PAL_free(*str);
                            *str = 0;
                            ret = 0;
                            pos = 0;
                            *size = 0;
                        } else {
                            *str = p;
                        }
                    }
                }
                if (ret == 1 && str != 0) {
                    if (i != 0)
                        StarRec_PAL_memcpy(*str + pos - 1, s_0814928c, 1);
                    StarRec_PAL_memcpy(*str + pos, strings[i], len);
                    pos = pos + len + 1;
                    (*str)[pos - 1] = 0;
                }
                i++;
            }
        }
        *length = pos;
    }
    return ret;
}
