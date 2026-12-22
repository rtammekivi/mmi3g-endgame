/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "amxsvccomp.h"

extern char s_0813f184[], s_0813f94c[], s_0813f988[], s_0813f9c4[], s_0813f9fc[], s_0813fa08[], s_0813fa44[],
    s_0813fa50[], s_0813fa64[], s_0813fa74[], s_0813fab0[], s_0813faf4[];

int sAmxSvcComp_CbSetModeLayer(void *data, void *message)
{
    int ret = 0;
    const char *name = 0;
    const char *setOption = 0;
    struct AmxSvcComp *comp = data;
    unsigned int option = 0;
    struct GCFStruct *msg = message;
    int res;

    if (comp == 0) {
        CDC_ThrowMsg(0, s_0813f94c, s_0813f184, 3488, 1, 1);
        ret = 1;
    } else if (msg == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_0813f988, s_0813f184, 3494, 1, 1);
        ret = 1;
    } else if (msg->type != 1) {
        CDC_ThrowMsg(comp->cdispatcher, s_0813f9c4, s_0813f184, 3503, 1, 1);
        ret = 1;
    } else {
        if ((res = GCFStruct_GetString(msg, s_0813f9fc, &name)) != 0) {
            CDC_ThrowMsg(comp->cdispatcher, s_0813fa08, s_0813f184, 3515, 1, 1);
            ret = 1;
        } else if (GCFStruct_GetIdentifier(msg, s_0813fa44, &setOption) != 0) {
            CDC_ThrowMsg(comp->cdispatcher, s_0813fa08, s_0813f184, 3522, 1, 1);
            ret = 1;
        } else {
            res = StarRec_PAL_strcmp(s_0813fa50, setOption);
            if (res == 0) {
                option = 1;
            } else if (StarRec_PAL_strcmp(s_0813fa64, setOption) != 0) {
                CDC_ThrowMsg(comp->cdispatcher, s_0813fa74, s_0813f184, 3538, 1, 1);
                ret = 1;
            }
            if (ret == 0) {
                if (sAmxSvcComp_SetMode(comp, name, option) != 0) {
                    CDC_ThrowMsg(comp->cdispatcher, s_0813fab0, s_0813f184, 3550, 1, 1);
                    ret = 1;
                }
            }
        }
        if (sAmxSvcComp_SendResponse(comp, msg, ret) == 0) {
            ret = 0;
        } else {
            CDC_ThrowMsg(comp->cdispatcher, s_0813faf4, s_0813f184, 3561, 1, 1);
            ret = 1;
        }
    }
    return ret;
}
