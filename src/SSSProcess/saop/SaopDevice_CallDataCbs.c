/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopDevice_CallDataCbs(struct SaopDevice *dev, unsigned int *marks)
{
    int ret = 0;
    unsigned int i;

    if (dev == 0)
        ret = 3;
    else if (marks == 0 || dev->dataCbs == 0)
        ret = 7;
    else {
        for (i = 0; i < dev->channels; i++) {
            if (dev->dataCbs[i] != 0 && marks[i] != 0) {
                if (SaopDataCb_Call(dev->dataCbs[i], (void *)marks[i]) != 0)
                    ret = 7;
            }
        }
    }
    return ret;
}
