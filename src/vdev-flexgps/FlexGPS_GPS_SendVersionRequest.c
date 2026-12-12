#include "flexgps.h"

void FlexGPS_GPS_SendVersionRequest(void)
{
    FlexGPS_SendUbx(10, 4, 0, 0);
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Versionsanfrage-Telegramm gesendet\n");
}
