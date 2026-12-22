/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopDevice_SetChannelId(struct SaopDevice *dev, int id, unsigned int channel)
{
    int ret = 0;

    if (dev == 0)
        ret = 3;
    else if (id == 0 || id > 100U || channel == 0 || dev->channels < channel)
        ret = 1;
    else if (dev->dataCbs == 0 || dev->channels == 0 || dev->dataCbs[channel - 1] != 0)
        ret = 7;
    else
        dev->ids[channel - 1] = id;
    return ret;
}
