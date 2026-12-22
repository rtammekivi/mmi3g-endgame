/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "amxsvccomp.h"

void sAmxSvcComp_FreeModeData(struct AmxModeData **modeData)
{
    struct AmxModeData *data;

    if (modeData != 0) {
        while (*modeData != 0) {
            data = *modeData;
            if (data->name != 0)
                internStarRec_PAL_free(data->name);
            if (data->links != 0)
                sAmxSvcComp_FreeLinks(&data->links);
            *modeData = data->next;
            internStarRec_PAL_free(data);
        }
    }
}
