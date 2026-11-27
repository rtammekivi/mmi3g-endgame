/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "audiopp.h"

int audiopp_checkParams(void *comp, void *message)
{
    int ret;

    if (comp == 0)
        ret = 1;
    else
        ret = message == 0;
    return ret;
}
