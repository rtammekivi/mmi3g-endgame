/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

void Feat_Free(struct Feat **handle)
{
    struct Feat *feat = *handle;

    if (feat != 0) {
        SIG_FREE(feat->f152);
        SIG_FREE(feat->f108);
        SIG_FREE(feat->f144);
        SIG_FREE(feat->f140);
        SIG_FREE(feat->f132);
        SIG_FREE(feat->f124);
        SIG_FREE(feat->f120);
        SIG_FREE(feat->f112);
        SIG_FREE(feat->f164);
        SIG_FREE(*handle);
    }
}
