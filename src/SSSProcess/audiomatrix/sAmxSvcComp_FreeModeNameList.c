/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "amxsvccomp.h"

extern char s_0813f140[], s_0813f184[], s_0813f1a4[];

int sAmxSvcComp_FreeModeNameList(struct AmxSvcComp *comp, struct AmxModeName **list)
{
    int ret = 0;
    struct AmxModeName *mode;

    if (comp == 0) {
        CDC_ThrowMsg(0, s_0813f140, s_0813f184, 808, 1, 1);
        ret = 1;
    } else if (list == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_0813f1a4, s_0813f184, 814, 1, 1);
        ret = 1;
    } else {
        while (*list != 0) {
            mode = *list;
            *list = mode->next;
            if (mode->name != 0) {
                internStarRec_PAL_free(mode->name);
                mode->name = 0;
            }
            internStarRec_PAL_free(mode);
        }
    }
    return ret;
}
