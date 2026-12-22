/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopDevice_GetName(struct SaopDevice *dev, int arg, const char **name)
{
    int ret = 0;

    if (dev == 0)
        ret = 3;
    else if (arg == 0 || name == 0 || *name != 0)
        ret = 1;
    else if (dev->format == 0 || dev->name == 0)
        ret = 7;
    else if (SaopFormat_Get(dev->format, (int *)arg, 0, 0, 0, 0, 0) != 0)
        ret = 7;
    else
        *name = *dev->name;
    return ret;
}
