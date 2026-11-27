/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "audiopp.h"

int AudioPP_logic_Open(void (*callback)(int event, void *ctx, const char *param), void *ctx)
{
    int ret = 0;

    if (audiopp_logic.callback == 0) {
        audiopp_logic.callback = callback;
        audiopp_logic.ctx = ctx;
    } else {
        ret = 1;
    }
    return ret;
}
