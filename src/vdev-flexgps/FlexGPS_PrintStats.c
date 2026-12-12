#include "flexgps.h"

void FlexGPS_PrintStats(int fd)
{
    DbgLvlOut(fd, DbgLvlInfo + 1, "Anz NMEA-Telegramme       %ld\n", g_FlexGPS.nmeaCnt);
    DbgLvlOut(fd, DbgLvlInfo + 1, "Anz UBX-Telegramme        %ld\n", g_FlexGPS.ubxCnt);
    DbgLvlOut(fd, DbgLvlInfo + 1, "Anz ExtraUBX-T. nReset    %ld\n", g_FlexGPS.extraUbxCnt);
    DbgLvlOut(fd, DbgLvlInfo + 1, "Anz Zeichen von SIO       %ld\n", g_FlexGPS.sioCnt);
    DbgLvlOut(fd, DbgLvlInfo + 1, "Anz SIO-Zeich seit Telegr %ld\n", g_FlexGPS.sioSinceTel);
    DbgLvlOut(fd, DbgLvlInfo + 1, "Anz SIO-Zeich nicht im Telegr %ld Dekoder: %ld\n", g_FlexGPS.sioNotInTel,
              g_FlexGPS.decoderCnt);
    DbgLvlOut(fd, DbgLvlInfo + 1, "Anz SIO-Zeich seit Telegr %ld\n", g_FlexGPS.txCnt);
    DbgLvlOut(fd, DbgLvlInfo + 1, "Anz Deintegr kompens. %ld zuviel; %ld zuwenig\n", g_FlexGPS.deintTooMany,
              g_FlexGPS.deintTooFew);
    DbgLvlOut(fd, DbgLvlInfo + 1, "Anz Unknown NMEA Messages %ld\n", g_FlexGPS.unknownNmeaCnt);
}
