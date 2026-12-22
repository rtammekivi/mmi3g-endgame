/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

struct SCLInfo {
    int f0[5];
    int f20;
    int f24;
    int f28;
    int f32;
};

int SCL_GetInfo(struct SCLInfo *scl, int *f20, int *f24, int *f28, int *f32) __asm__("FUN_08083d44");

int SCL_GetInfo(struct SCLInfo *scl, int *f20, int *f24, int *f28, int *f32)
{
    if (scl == 0 || f20 == 0 || f24 == 0 || f28 == 0 || f32 == 0)
        return 0;
    *f20 = scl->f20;
    *f24 = scl->f24;
    *f28 = scl->f28;
    *f32 = scl->f32;
    return 1;
}
