/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_Write(struct GRemoteCtrl *grc, const void *data, unsigned int len, int dnl) __asm__("FUN_08107168");
void AT_SendError(struct GRemoteCtrl *grc, unsigned int code) __asm__("FUN_081193e4");
extern const char str_atOk[] __asm__("s_083074d4");

void AT_SendResult(struct GRemoteCtrl *grc, unsigned int code) __asm__("FUN_08119438");

void AT_SendResult(struct GRemoteCtrl *grc, unsigned int code)
{
    if (code == 0xffff)
        GRemoteCtrl_Write(grc, str_atOk, 6, 1);
    else
        AT_SendError(grc, code);
}
