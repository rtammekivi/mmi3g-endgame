/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopDevice_SetDataCb(struct SaopDevice *dev, int id, void *fn, void *arg)
{
    int ret = 0;
    unsigned int found = 0;
    unsigned int i;

    if (dev == 0)
        ret = 3;
    else if (fn == 0 || id == 0 || id > 100U)
        ret = 1;
    else if (dev->dataCbs == 0)
        ret = 7;
    else {
        for (i = 0; i < dev->channels && !found && ret == 0; i++) {
            if (id == dev->ids[i]) {
                if (SaopDataCb_Create(&dev->dataCbs[i], (void *)id) != 0)
                    ret = 7;
                else if (SaopDataCb_Set(dev->dataCbs[i], fn, arg) != 0)
                    ret = 7;
                found = 1;
            }
        }
        if (ret == 0 && !found)
            ret = 7;
    }
    return ret;
}
