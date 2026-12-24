/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"
#include "starrecfront.h"

void MelBank_Free(struct MelBank **handle) __asm__("FUN_0810c910");

#define FRONT_FREE(p) (internStarRec_PAL_free(p), (p) = 0)

void StarRecFront_Free(struct StarRecFront **handle)
{
    struct StarRecFront *front = *handle;

    if (StarRecRef_Release(StarRecFront_refs, front) >= 0 && front != 0) {
        FRONT_FREE(front->means);
        FRONT_FREE(front->gamma);
        FRONT_FREE(front->lda);
        FRONT_FREE(front->ldaSorted);
        FRONT_FREE(front->covar8);
        FRONT_FREE(front->covar16);
        FRONT_FREE(front->kmb);
        FRONT_FREE(front->itemClass);
        FRONT_FREE(front->classItems);
        FRONT_FREE(front->dct);
        MelBank_Free(&front->banks[0]);
        MelBank_Free(&front->banks[1]);
        MelBank_Free(&front->banks[2]);
        internStarRec_PAL_free(front);
        *handle = 0;
    }
}
