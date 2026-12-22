/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "amxsvccomp.h"

extern char s_0813f184[], s_0813f38c[], s_0813fb38[], s_0813fb70[], s_0813fba8[], s_0813fbdc[], s_0813fbe4[],
    s_0813fc1c[], s_0813fc5c[], s_0813fca0[], s_0813fcd8[], s_0813fd14[], s_0813fd4c[];

int sAmxSvcComp_CbSetMode(void *data, void *message)
{
    struct AmxSvcComp *comp;
    struct GCFStruct *msg;
    int ret = 0;
    struct AmxMultiMode *mode = 0;
    unsigned int option = 1;
    const char *name = 0;
    int change = 1;
    int r;

    msg = message;
    comp = data;
    if (comp == 0) {
        CDC_ThrowMsg(0, s_0813fb38, s_0813f184, 3620, 1, 1);
        ret = 1;
    } else if (msg == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_0813fb70, s_0813f184, 3626, 1, 1);
        ret = 1;
    } else if (msg->type != 1) {
        CDC_ThrowMsg(comp->cdispatcher, s_0813fba8, s_0813f184, 3635, 1, 1);
        ret = 1;
    } else {
        if (GCFStruct_GetString(msg, s_0813fbdc, &name) != 0) {
            CDC_ThrowMsg(comp->cdispatcher, s_0813fbe4, s_0813f184, 3646, 1, 1);
            ret = 1;
        } else {
            r = sAmxSvcComp_GetMultiMode(comp, name, &mode);
            switch (r) {
            case 0:
                if (mode->f8 != 0) {
                    change = 0;
                    CDC_ThrowMsg(comp->cdispatcher, s_0813fc1c, s_0813f184, 3666, 0, 0);
                }
                break;
            case 3:
                if (AudioMatrix_GetMatrixModeState(comp->matrix, name, &option) != 0) {
                    CDC_ThrowMsg(comp->cdispatcher, s_0813fc5c, s_0813f184, 3678, 1, 1);
                    ret = 1;
                } else if (option == 0) {
                    change = 0;
                    CDC_ThrowMsg(comp->cdispatcher, s_0813fca0, s_0813f184, 3687, 0, 0);
                }
                break;
            default:
                CDC_ThrowMsg(comp->cdispatcher, s_0813fcd8, s_0813f184, 3695, 1, 1);
                ret = 1;
            }
            if (ret == 0 && change != 0) {
                if (sAmxSvcComp_SetMode(comp, s_0813f38c, 1) != 0) {
                    CDC_ThrowMsg(comp->cdispatcher, s_0813fd14, s_0813f184, 3710, 1, 1);
                    ret = 1;
                } else if (sAmxSvcComp_SetMode(comp, name, 0) != 0) {
                    CDC_ThrowMsg(comp->cdispatcher, s_0813fd14, s_0813f184, 3721, 1, 1);
                    ret = 1;
                }
            }
        }
        if (sAmxSvcComp_SendResponse(comp, msg, ret) != 0) {
            CDC_ThrowMsg(comp->cdispatcher, s_0813fd4c, s_0813f184, 3733, 1, 1);
            ret = 1;
        } else
            ret = 0;
    }
    return ret;
}
