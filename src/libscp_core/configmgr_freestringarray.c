#include "scp.h"

int ConfigMgr_FreeStringArray(void *c, char ***array)
{
    int ret = 0;
    char **p;

    if (c == NULL) {
        ret = 2;
    } else if (array == NULL) {
        ret = 2;
    } else if (*array == NULL) {
        ret = 2;
    } else {
        p = *array;
        for (; *p != NULL; p++) {
            internStarRec_PAL_free(*p);
            *p = NULL;
        }
        internStarRec_PAL_free(*array);
        *array = NULL;
    }
    return ret;
}
