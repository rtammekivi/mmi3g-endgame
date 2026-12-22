/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_08158a78[], s_08159164[], s_081591b0[], s_081591c0[], s_081591c8[], s_08159218[], s_08159228[],
    s_0815927c[], s_08159284[];

int SAIP_ActivateSendRecogDataCB(struct SaipAmxCtrl *ctrl, struct Saip *saip, unsigned int event)
{
    int ret = 0;

    if (saip == 0)
        ret = 1;
    else if (ctrl == 0)
        ret = 1;
    else if (ctrl == saip->amxCtrl) {
        switch (event) {
        case 3:
            if (saip->f32[0] == 0 && saip->state != 2) {
                if (StarRec_PAL_MutexWait(saip->sseMutex) != 0) {
                    SAIP_SendError(saip, s_08159164);
                    ret = 2;
                } else {
                    if (sseSetDataString(saip->sse, s_081591b0, s_081591c0) != 0) {
                        SAIP_SendError(saip, s_081591c8);
                        ret = 2;
                        SAIP_SendSSEError(saip);
                        saip->f32[0] = 0;
                    } else
                        saip->f32[0] = 1;
                    if (StarRec_PAL_MutexSignal(saip->sseMutex) != 0) {
                        SAIP_SendError(saip, s_08158a78);
                        ret = 2;
                    }
                }
            }
            saip->f88[1] = 1;
            saip->f88[2]++;
            break;
        case 0:
            saip->f88[1] = 1;
            saip->f88[2]++;
            if (saip->f32[2] == 1) {
                if (saip->f32[1] == 0) {
                    if (StarRec_PAL_MutexWait(saip->sseMutex) != 0) {
                        SAIP_SendError(saip, s_08159164);
                        ret = 2;
                    } else {
                        if (sseSetDataString(saip->sse, s_08159218, s_081591c0) != 0) {
                            SAIP_SendError(saip, s_08159228);
                            SAIP_SendSSEError(saip);
                            ret = 2;
                        } else
                            saip->f32[1] = 1;
                        if (StarRec_PAL_MutexSignal(saip->sseMutex) != 0) {
                            SAIP_SendError(saip, s_08158a78);
                            ret = 2;
                        }
                    }
                }
            }
            break;
        case 4:
            if (saip->state != 2 && saip->f32[0] == 1) {
                if (StarRec_PAL_MutexWait(saip->sseMutex) != 0) {
                    SAIP_SendError(saip, s_08159164);
                    ret = 2;
                } else {
                    if (sseSetDataString(saip->sse, s_081591b0, s_0815927c) != 0) {
                        SAIP_SendError(saip, s_08159284);
                        ret = 2;
                        SAIP_SendSSEError(saip);
                    }
                    saip->f32[0] = 0;
                    if (StarRec_PAL_MutexSignal(saip->sseMutex) != 0) {
                        SAIP_SendError(saip, s_08158a78);
                        ret = 2;
                    }
                }
            }
            saip->f88[2]--;
            if (saip->f88[2] == 0)
                saip->f88[1] = 0;
            break;
        case 1:
        case 2:
            saip->f88[2]--;
            if (saip->f88[2] == 0) {
                saip->f88[1] = 0;
                if (saip->f32[2] == 1 && saip->f32[1] == 1) {
                    if (StarRec_PAL_MutexWait(saip->sseMutex) != 0) {
                        SAIP_SendError(saip, s_08159164);
                        ret = 2;
                    } else {
                        if (sseSetDataString(saip->sse, s_08159218, s_0815927c) != 0) {
                            SAIP_SendSSEError(saip);
                            ret = 2;
                        } else
                            saip->f32[1] = 0;
                        if (StarRec_PAL_MutexSignal(saip->sseMutex) != 0) {
                            SAIP_SendError(saip, s_08158a78);
                            ret = 2;
                        }
                    }
                }
            }
            break;
        default:
            ret = 1;
            break;
        }
    }
    return ret;
}
