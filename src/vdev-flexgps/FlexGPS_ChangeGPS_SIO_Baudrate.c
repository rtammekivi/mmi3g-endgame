#include "flexgps.h"

int gpsSetBaudrate(int fd, int dbgfd, int baud, char parity) __asm__("FUN_0804b300");

void FlexGPS_ChangeGPS_SIO_Baudrate(int baud, char parity)
{
    int ret;

    if (parity != 'N')
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS_ChangeGPS_SIO_Baudrate requierd parity (0x%02X)not supported\n",
                  parity);
    ret = gpsSetBaudrate(g_FlexGPS.sioFd, DbgFd, baud, parity);
    if (ret != 0)
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_ChangeGPS_SIO_Baudrate gpsSetBaudrate failed error=%d\n", ret);
}
