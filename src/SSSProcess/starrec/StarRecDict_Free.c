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
        STARREC_FREE(dict->wordOffsets);
        STARREC_FREE(dict->words);
        STARREC_FREE(dict->text);
        STARREC_FREE(dict->names);
        STARREC_FREE(*handle);
    }
}
