#include <stdlib.h>
#include "flexgps.h"

extern int (*FlexGPS_TimestampCb)(void) __asm__("d_08092a84");
extern int FlexGPS_TimestampCnt __asm__("d_0808e4b8");
extern unsigned int FlexGPS_LastNmeaTs __asm__("d_0808e4b0");
extern int FlexGPS_ObsDiffMax __asm__("d_0808e4c0");
extern int FlexGPS_ObsDiffMin __asm__("d_0808e4c4");
extern int FlexGPS_ObsDiff __asm__("d_0808e4c8");
extern unsigned int FlexGPS_ObsStartTs __asm__("d_0808e4cc");
extern int FlexGPS_ObsUbxStart __asm__("d_0808e4d0");
extern int FlexGPS_ObsNmeaStart __asm__("d_0808e4d4");
extern char FlexGPS_ObsFlag __asm__("d_0808e4d8");
extern int FlexGPS_ObsDeintPlus __asm__("d_0808e4dc");
extern int FlexGPS_ObsDeintMinus __asm__("d_0808e4e0");
extern struct {
    long long times[4];
    int cnt;
} FlexGPS_ObsTimes __asm__("d_0808e4e4");
extern const char s_UnknownNmea[] __asm__("s_0807ff20");

static int FlexGPS_Timestamp(void)
{
    FlexGPS_TimestampCnt++;
    if (FlexGPS_TimestampCb != 0)
        return FlexGPS_TimestampCb();
    return FlexGPS_TimestampCnt;
}

int FlexGPS_Telegramm_observe(int cmd)
{
    int ret = 0;
    unsigned int ts = 0;
    unsigned int elapsed;
    unsigned int age;

    if (FlexGPS_TimestampCb != 0) {
        ts = FlexGPS_TimestampCb();
    } else if (cmd == 4) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR: sec100Callback ist entfallen.\n");
        return 0;
    }
    if (cmd == 0) {
        FlexGPS_ObsTimes.times[0] = 0;
        FlexGPS_ObsTimes.times[1] = 0;
        FlexGPS_ObsTimes.times[2] = 0;
        FlexGPS_ObsTimes.times[3] = 0;
        FlexGPS_ObsTimes.cnt = 0;
        FlexGPS_ObsDiffMax = 0;
        FlexGPS_ObsDiffMin = 0;
        FlexGPS_ObsDiff = 0;
        g_FlexGPS.nmeaDiff = 0;
        g_FlexGPS.ubxDiff = 0;
        g_FlexGPS.extraUbxCnt = 0;
        return 0;
    } else if (cmd == 3) {
        if (FlexGPS_TimestampCb != 0) {
            FlexGPS_ObsStartTs = ts;
            g_FlexGPS.lastDeint = 0;
            FlexGPS_ObsNmeaStart = g_FlexGPS.nmeaCnt;
            FlexGPS_ObsUbxStart = g_FlexGPS.ubxCnt - g_FlexGPS.extraUbxCnt;
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS_Obs. Ueberwachung gestartet ! \n");
            return 0;
        } else {
            if (FlexGPS_ObsFlag == 0) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGps_Obs. !!! Timestampcallback nicht gesetzt\n");
                FlexGPS_ObsFlag = 1;
            }
            ret = 3;
            return ret;
        }
    }
    g_FlexGPS.nmeaDiff = g_FlexGPS.nmeaCnt - FlexGPS_ObsNmeaStart;
    g_FlexGPS.ubxDiff = g_FlexGPS.ubxCnt - FlexGPS_ObsUbxStart;
    elapsed = (ts - FlexGPS_ObsStartTs) / 100;
    FlexGPS_ObsDiff = g_FlexGPS.telPerSec * elapsed + g_FlexGPS.extraUbxCnt - g_FlexGPS.ubxDiff;
    if (g_FlexGPS.mode == 6)
        FlexGPS_ObsDiff = 0;
    if ((unsigned int)abs(g_FlexGPS.lastDiff - FlexGPS_ObsDiff) > 15) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 1,
                  "FlexGPS_Obs. TelegramDiffSchwelle ueberschr %d ****************************\n", FlexGPS_ObsDiff);
        DbgLvlOut(DbgFd, DbgLvlInfo + 1,
                  "FlexGPS_Obs. DeintegNeu: Alter = %d Diff = %d (%d) AnR = %d, RelRxTask = %d\n",
                  elapsed - g_FlexGPS.lastDeint, FlexGPS_ObsDiff, g_FlexGPS.lastDiff, g_FlexGPS.ubxDiff,
                  ts - FlexGPS_LastNmeaTs);
        g_FlexGPS.lastDeint = elapsed;
        g_FlexGPS.lastDiff = FlexGPS_ObsDiff;
    }
    if (FlexGPS_ObsDiff > FlexGPS_ObsDiffMax)
        FlexGPS_ObsDiffMax = FlexGPS_ObsDiff;
    if (FlexGPS_ObsDiff < FlexGPS_ObsDiffMin)
        FlexGPS_ObsDiffMin = FlexGPS_ObsDiff;
    age = elapsed - g_FlexGPS.lastDeint;
    if (age > 60 && abs(FlexGPS_ObsDiff) > g_FlexGPS.telPerSec) {
        g_FlexGPS.lastDeint = elapsed;
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS_Obs. Deintegrator: Alter = %d Diff = %d AnR = %d\n", age,
                  FlexGPS_ObsDiff, g_FlexGPS.ubxDiff);
        if (FlexGPS_ObsDiff < -g_FlexGPS.telPerSec) {
            FlexGPS_ObsUbxStart += 5;
            g_FlexGPS.deintTooMany += 5;
            FlexGPS_ObsDeintMinus++;
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "FlexGPS_Obs.Deintegrator: Telegrammdiff deintegriert --------------\n");
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_Obs.Deintegrator: %d times - %d telegramm\n",
                      FlexGPS_ObsDeintMinus, g_FlexGPS.deintTooMany);
        }
        if (FlexGPS_ObsDiff > g_FlexGPS.telPerSec) {
            FlexGPS_ObsUbxStart -= 5;
            g_FlexGPS.deintTooFew += 5;
            FlexGPS_ObsDeintPlus++;
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "FlexGPS_Obs.Deintegrator: Telegrammdiff deintegriert +++++++++++++++++\n");
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_Obs.Deintegrator: %d times - %d telegramm\n",
                      FlexGPS_ObsDeintPlus, g_FlexGPS.deintTooFew);
        }
        if (((g_FlexGPS.deintTooMany + g_FlexGPS.deintTooFew) & 7) == 0)
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "$W: FlexGPS_Obs.Deintegrator: Alter = %d Diff %d;  %ld zuviel; %ld zuwenig\n", age,
                      FlexGPS_ObsDiff, g_FlexGPS.deintTooMany, g_FlexGPS.deintTooFew);
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Start. %ld Timest. %ld Runtime %ld Sek. %d GPSResets ts = %lu\n",
              FlexGPS_ObsStartTs, ts, elapsed, g_FlexGPS.resetCnt, FlexGPS_Timestamp());
    if (FlexGPS_ObsFlag) {
        FlexGPS_ObsFlag = 0;
        DbgLvlOut(DbgFd, DbgLvlInfo + 1,
                  "erw %d p. Sek -> erw zykl. Tele %ld - Diff %ld T. DMin=%ld(lost) DMax=%ld\n",
                  g_FlexGPS.telPerSec, g_FlexGPS.telPerSec * elapsed, FlexGPS_ObsDiff, FlexGPS_ObsDiffMax,
                  FlexGPS_ObsDiffMin);
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Anz NMEA-Tlgr       %ld, Abst  %d\n", g_FlexGPS.nmeaDiff,
                  ts - FlexGPS_LastNmeaTs);
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Anz UBX-Tlgr Ges.   %ld  Alter %d\n", g_FlexGPS.ubxDiff, age);
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Anz ExtraUBX-Tlgr   %ld  Diff  %d |%d|\n", g_FlexGPS.extraUbxCnt,
                  FlexGPS_ObsDiff, abs(FlexGPS_ObsDiff));
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Anz Zch von SIO     %ld\n", g_FlexGPS.sioCnt);
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Anz SIO-Zch seitTlgr%ld\n", g_FlexGPS.sioSinceTel);
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Anz SIO-Z n.i.Tele %ld Dek %ld\n", g_FlexGPS.sioNotInTel,
                  g_FlexGPS.decoderCnt);
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, s_UnknownNmea, g_FlexGPS.unknownNmeaCnt);
    } else {
        FlexGPS_ObsFlag++;
    }
    if (FlexGPS_ObsDiff < 0) {
        if (g_FlexGPS.telPerSec > 0 && g_FlexGPS.telPerSec * -5 > FlexGPS_ObsDiff)
            ret = 1;
    }
    if (FlexGPS_ObsDiff > 0 && g_FlexGPS.telPerSec > 0 && FlexGPS_ObsDiff > g_FlexGPS.telPerSec * 5) {
        if (elapsed <= 10 && g_FlexGPS.ubxDiff <= 100) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "$ERR: GPS communication faulty, if serial GPS debug connetor connected\n");
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "$ERR: SH4-Tx and serial line driver collides - disconnect signal pin 3\n");
        } else {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "erw %d p. Sek -> erw zykl. Tele %ld - Diff %ld T. Telegramme n. reset %d\n",
                      g_FlexGPS.telPerSec, g_FlexGPS.telPerSec * elapsed, FlexGPS_ObsDiff, g_FlexGPS.ubxDiff);
        }
        ret = 1;
    }
    return ret;
}
