/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "amxsvccomp.h"

extern char s_0813f74c[], s_0813f788[], s_0813f7c4[];

int sAmxSvcComp_GetModeData(struct AmxSvcComp *comp, const char *name, struct AmxModeData **data)
{
    int ret = 3;
    struct AmxModeData *entry;

    if (comp == 0) {
        ret = 1;
    } else if (name == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0813f74c);
        ret = 1;
    } else if (data == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0813f788);
        ret = 1;
    } else if (*data != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0813f7c4);
        ret = 1;
    } else {
        entry = comp->modeData;
        while (entry != 0 && ret != 0) {
            if (StarRec_PAL_strcmp(entry->name, name) == 0) {
                *data = entry;
                ret = 0;
            } else {
                entry = entry->next;
            }
        }
    }
    return ret;
}
