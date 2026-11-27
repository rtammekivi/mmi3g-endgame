/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

void AT_Error(struct ATCtx *at, unsigned int code) __asm__("FUN_08114bf8");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int AT_Result(struct ATCtx *at, int rc)
{
    unsigned int code;

    switch (rc) {
    case 0:
        return 0;
    case 3:
        code = 4;
        break;
    case 7:
        code = 24;
        break;
    case 2:
        code = 100;
        break;
    case 5:
        code = 21;
        break;
    default:
        code = 25;
        break;
    }
    AT_Error(at, code);
    return 0;
}
