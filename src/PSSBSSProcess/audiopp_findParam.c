/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "audiopp.h"

struct audiopp_param *audiopp_findParam(int id)
{
    unsigned i;

    for (i = 0; i < 9; i++)
        if (id == audiopp_params[i].id)
            return &audiopp_params[i];
    return 0;
}
