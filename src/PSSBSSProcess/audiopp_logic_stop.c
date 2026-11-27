/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "audiopp.h"

int audiopp_logic_stop(void) __asm__("FUN_081d4a90");

int audiopp_logic_stop(void)
{
    int ret = 0;

    if (cvc_close(&cvc_handle) != 0) {
        ret = 5;
    } else {
        audiopp_logic.opened = 0;
        audiopp_logic.f20 = 0;
        audiopp_logic.state = 5;
    }
    return ret;
}
