/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815a56c[], s_0815a5a0[], s_0815a5dc[], s_0815a614[], s_0815a648[], s_0815a684[];

void SAIP_AmxPostModeSwitchCB(void *data, const char *mode)
{
    int active = 1;
    void *devices = 0;
    struct Saip *saip = data;
    int type = 1;
    const char *name = 0;

    if (data == 0 || mode == 0)
        return;
    if (mode == 0)
        return;
    SAIP_GetName(saip, &name);
    if (SAIP_GetModeType(saip, mode, &type) != 1)
        SAIP_SendError(saip, s_0815a56c);
    else {
        switch ((unsigned int)type) {
        case 0:
            SAIP_SendInfo(saip, s_0815a5a0);
            active = 0;
            break;
        case 1:
            active = 0;
            break;
        case 2:
        case 3:
            active = 1;
            break;
        default:
            active = 0;
            break;
        }
        if (active == 1) {
            if (SAIP_GetDevDataList(saip, &devices) != 1)
                SAIP_SendError(saip, s_0815a5dc);
            else if (devices == 0)
                SAIP_SendError(saip, s_0815a614);
            else {
                if (SAIP_SetFirstPcktFlag(saip, 1) != 1)
                    SAIP_SendError(saip, s_0815a648);
                if (SAIPDevData_StartPALDevices(devices) != 1)
                    SAIP_SendError(saip, s_0815a684);
            }
        }
    }
}
