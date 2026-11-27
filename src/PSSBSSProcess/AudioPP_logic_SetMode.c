/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "audiopp.h"

int AudioPP_logic_SetMode(int mode)
{
    int ret = 0;

    if (audiopp_logic.opened == 0 || audiopp_logic.f20 == 0) {
        ret = 1;
    } else if (audiopp_logic.busy != 0) {
        ret = 3;
    } else if (cvc_setMode(cvc_handle, mode) != 2) {
        ret = 1;
    } else {
        audiopp_logic.busy = 1;
    }
    return ret;
}
