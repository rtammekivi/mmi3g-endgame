/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

int StarRec_PAL_strlen(const char *s);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned size);
int SPMResult_SetHeader(struct SPMResult *result, const char *list, const char *name, const char *language,
                        unsigned char separator) __asm__("FUN_080823d8");

int SPMResult_SetHeader(struct SPMResult *result, const char *list, const char *name, const char *language,
                        unsigned char separator)
{
    int len;
    int ret = 1;

    if (result == 0 || list == 0 || name == 0 || StarRec_PAL_MutexWait(result->mutex) != 0) {
        ret = 0;
    } else {
        result->separator = separator;
        if (result->f56 != 0)
            internStarRec_PAL_free(result->f56);
        len = StarRec_PAL_strlen(list);
        result->f56 = internStarRec_PAL_malloc(len + 1);
        if (result->f56 != 0 && StarRec_PAL_memcpy(result->f56, list, len) != 0)
            result->f56[len] = 0;
        else
            ret = 0;
        if (ret == 1) {
            if (result->f60 != 0) {
                internStarRec_PAL_free(result->f60);
                result->f60 = 0;
            }
            len = StarRec_PAL_strlen(name);
            result->f60 = internStarRec_PAL_malloc(len + 1);
            if (result->f60 != 0 && StarRec_PAL_memcpy(result->f60, name, len) != 0)
                result->f60[len] = 0;
            else
                ret = 0;
        }
        if (ret == 1) {
            if (result->f64 != 0) {
                internStarRec_PAL_free(result->f64);
                result->f64 = 0;
            }
            if (language != 0) {
                len = StarRec_PAL_strlen(language);
                result->f64 = internStarRec_PAL_malloc(len + 1);
                if (result->f64 != 0 && StarRec_PAL_memcpy(result->f64, language, len) != 0)
                    result->f64[len] = 0;
                else
                    ret = 0;
            } else {
                result->f64 = 0;
            }
        }
        if (StarRec_PAL_MutexSignal(result->mutex) != 0)
            ret = 0;
    }
    return ret;
}
