/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

void AT_SendError(struct GRemoteCtrl *grc, unsigned int code) __asm__("FUN_081193e4");

void AT_SendErrorUnknown(struct GRemoteCtrl *grc) __asm__("FUN_081194a4");

void AT_SendErrorUnknown(struct GRemoteCtrl *grc)
{
    AT_SendError(grc, 100);
}
