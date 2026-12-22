/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

int SPMResult_GetHeader(struct SPMResult *result, char **list, char **name, char **language, char *separator)
    __asm__("FUN_08082534");

int SPMResult_GetHeader(struct SPMResult *result, char **list, char **name, char **language, char *separator)
{
    if (result == 0 || list == 0 || name == 0 || language == 0 || separator == 0)
        return 0;
    if (StarRec_PAL_MutexWait(result->mutex) != 0)
        return 0;
    *list = result->f56;
    *name = result->f60;
    *language = result->f64;
    *separator = result->separator;
    return StarRec_PAL_MutexSignal(result->mutex) == 0;
}
