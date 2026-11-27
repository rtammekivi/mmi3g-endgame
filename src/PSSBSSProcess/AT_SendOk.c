/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

void AT_SendResult(struct GRemoteCtrl *grc, unsigned int code) __asm__("FUN_08119438");

void AT_SendOk(struct GRemoteCtrl *grc) __asm__("FUN_08119488");

void AT_SendOk(struct GRemoteCtrl *grc)
{
    AT_SendResult(grc, 0xffff);
}
