/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

void AT_SendResult(struct GRemoteCtrl *grc, unsigned int code) __asm__("FUN_08119438");

void AT_SendResultData(struct GRemoteCtrl *grc, const unsigned int *data, int len) __asm__("FUN_08119470");

void AT_SendResultData(struct GRemoteCtrl *grc, const unsigned int *data, int len)
{
    AT_SendResult(grc, *data);
}
