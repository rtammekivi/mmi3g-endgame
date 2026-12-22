/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

float ExpFloat(float x)
{
    return StarRec_PAL_exp(x);
}

