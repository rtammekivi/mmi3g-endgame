/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int Saop_ReleaseSamplesCallBack(void *buffer, void *channel, void *paco)
{
    if (buffer == 0 || channel == 0) {
    } else if (paco != 0) {
        PaCo_ReleaseSamplesForChannel(paco, (int)channel, (int)buffer, 0);
    }
}
