/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "audiopp.h"

void audiopp_logic_notify(int event, void *handle, void *ctx, const char *param)
{
    if (audiopp_logic.callback != 0)
        audiopp_logic.callback(event, ctx, param);
    audiopp_logic.busy = 0;
}
