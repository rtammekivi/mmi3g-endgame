#include "flexgps.h"

extern int FlexGPS_MgrState __asm__("d_0808e4a4");
extern int FlexGPS_MgrHold __asm__("d_0808d6d4");

int SetFlexGPS_Managerstate_from_driver(int req, unsigned int data)
{
    int ret = 0;

    switch (FlexGPS_MgrState) {
    case 4:
        if (req != 0)
            break;
        if (data > 3) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "Error device does not support the command - resettype [%d] invalid ", data);
            ret = 22;
        } else if (g_FlexGPS.mode == 6 && data == 1) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "Error device does not support the command - resettype [%d]", data);
            ret = 22;
        } else {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "GPS reset request from external - resettype [%d]", data);
            g_FlexGPS.x16c = data;
            FlexGPS_MgrHold = 0;
        }
        break;
    case 11:
        if (req == 0) {
            if (data == 0) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "GPS HW reset request from external during state HW_DEFECT\n");
                g_FlexGPS.x16c = 0;
                FlexGPS_MgrHold = 0;
            } else {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "GPS reset request from external - resettype [%d]", data);
                g_FlexGPS.x16c = data;
                FlexGPS_MgrHold = 0;
            }
        } else {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "ERROR SetFlexGPS_Managerstate_from_driver - driver not in state RUN, req. state [%d,] data %d", req,
                      data);
            ret = 11;
        }
        break;
    }
    return ret;
}
