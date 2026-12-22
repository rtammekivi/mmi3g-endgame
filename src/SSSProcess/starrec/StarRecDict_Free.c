/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

void StarRecDict_Free(struct StarRecDict **handle)
{
    struct StarRecDict *dict = *handle;

    if (dict != 0) {
        STARREC_FREE(dict->f4);
        STARREC_FREE(dict->f20);
        STARREC_FREE(dict->f28);
        STARREC_FREE(dict->f52);
        STARREC_FREE(dict->f48);
        STARREC_FREE(dict->f44);
        STARREC_FREE(dict->f76);
        STARREC_FREE(dict->f68);
        STARREC_FREE(*handle);
    }
}
