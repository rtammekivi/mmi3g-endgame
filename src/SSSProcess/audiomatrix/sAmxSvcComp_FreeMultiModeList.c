/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "amxsvccomp.h"

extern char s_0813f184[], s_0813f6c0[], s_0813f704[];

int sAmxSvcComp_FreeMultiModeList(struct AmxSvcComp *comp)
{
    int ret = 0;
    struct AmxMultiMode *mode;

    if (comp == 0) {
        CDC_ThrowMsg(0, s_0813f6c0, s_0813f184, 1655, 1, 1);
        ret = 1;
    } else {
        mode = comp->multiModes;
        while (mode != 0 && ret == 0) {
            comp->multiModes = mode->next;
            if (mode->name != 0) {
                internStarRec_PAL_free(mode->name);
                mode->name = 0;
            }
            ret = sAmxSvcComp_FreeModeNameList(comp, &mode->modes);
            if (ret != 0) {
                CDC_ThrowMsg(comp->cdispatcher, s_0813f704, s_0813f184, 1679, 1, 1);
            } else {
                internStarRec_PAL_free(mode);
            }
            mode = comp->multiModes;
        }
    }
    return ret;
}
