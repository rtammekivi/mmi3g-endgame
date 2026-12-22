/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

struct MelBank;

struct StarRecFront {
    int f0[8];
    void *f32;
    void *f36;
    int f40[2];
    void *f48;
    int f52;
    void *f56;
    void *f60;
    void *f64;
    void *f68;
    int f72;
    void *f76;
    void *f80;
    struct MelBank *banks[3];
    void *f96;
};

extern struct StarRecRef *d_081807c8;

void MelBank_Free(struct MelBank **handle) __asm__("FUN_0810c910");
void StarRecFront_Free(struct StarRecFront **handle) __asm__("FUN_080fe730");

#define FRONT_FREE(p) (internStarRec_PAL_free(p), (p) = 0)

void StarRecFront_Free(struct StarRecFront **handle)
{
    struct StarRecFront *front = *handle;

    if (StarRecRef_Release(&d_081807c8, front) >= 0 && front != 0) {
        FRONT_FREE(front->f32);
        FRONT_FREE(front->f36);
        FRONT_FREE(front->f56);
        FRONT_FREE(front->f60);
        FRONT_FREE(front->f68);
        FRONT_FREE(front->f64);
        FRONT_FREE(front->f48);
        FRONT_FREE(front->f76);
        FRONT_FREE(front->f80);
        FRONT_FREE(front->f96);
        MelBank_Free(&front->banks[0]);
        MelBank_Free(&front->banks[1]);
        MelBank_Free(&front->banks[2]);
        internStarRec_PAL_free(front);
        *handle = 0;
    }
}
