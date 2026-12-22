/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "amxsvccomp.h"

extern char s_0813f184[], s_0813f1e8[], s_0813f228[], s_0813f264[];

int sAmxSvcComp_GetMultiMode(struct AmxSvcComp *comp, const char *name, struct AmxMultiMode **mode)
{
    int ret = 3;
    struct AmxMultiMode *entry;

    if (comp == 0) {
        CDC_ThrowMsg(0, s_0813f1e8, s_0813f184, 1314, 1, 1);
        ret = 1;
    } else if (mode == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_0813f228, s_0813f184, 1320, 1, 1);
        ret = 1;
    } else if (*mode != 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_0813f264, s_0813f184, 1326, 1, 1);
        ret = 1;
    } else {
        entry = comp->multiModes;
        while (entry != 0 && ret == 3) {
            if (StarRec_PAL_strcmp(name, entry->name) == 0) {
                *mode = entry;
                ret = 0;
            } else {
                entry = entry->next;
            }
        }
    }
    return ret;
}
