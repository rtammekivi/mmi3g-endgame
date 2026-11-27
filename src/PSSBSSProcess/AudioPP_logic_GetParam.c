/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "audiopp.h"

int AudioPP_logic_GetParam(unsigned id)
{
    int ret = 0;
    struct audiopp_param *param;

    if (audiopp_logic.opened == 0) {
        ret = 1;
    } else if (audiopp_logic.busy != 0) {
        ret = 3;
    } else if ((param = audiopp_findParam(id)) == 0) {
        ret = 4;
    } else if (param->request(cvc_handle) != 2) {
        ret = 1;
    } else {
        audiopp_logic.param = param;
        audiopp_logic.busy = 3;
    }
    return ret;
}
