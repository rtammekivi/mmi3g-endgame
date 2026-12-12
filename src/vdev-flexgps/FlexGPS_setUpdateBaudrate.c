#include "flexgps.h"

int FlexGPS_setUpdateBaudrate(int baud)
{
    if (baud == 9600 || baud == 19200 || baud == 38400 || baud == 57600 || baud == 115200) {
        g_FlexGPS.updBaudrate = baud;
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "specified GPS update baudrate is %dbaud", baud);
    } else {
        g_FlexGPS.updBaudrate = 115200;
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "specified GPS update baudrate invalid - default value %dbaud will be used",
                  115200);
    }
    return 0;
}
