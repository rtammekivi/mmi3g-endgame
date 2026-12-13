#include <string.h>
#include <stdlib.h>
#include "flexgps.h"

extern int FlexGPS_DetectState __asm__("d_0808e4b4");
extern int FlexGPS_MgrState __asm__("d_0808e4a4");

extern const char s_UnknownState[] __asm__("s_0807f630");
extern const char s_AntOpen[] __asm__("s_0807f640");
extern const char s_AntInit[] __asm__("s_0807f654");
extern const char s_AntDontKnow[] __asm__("s_0807f668");
extern const char s_AntOk[] __asm__("s_0807f680");
extern const char s_AntShort[] __asm__("s_0807f694");
extern const char s_latchAntennaState[] __asm__("s_0807f6a8");
extern const char s_AntChange[] __asm__("s_0807f6c4");

static const char *AntStateName(unsigned int state)
{
    switch (state) {
    case GPS_ANTSTATUS_INIT:
        return s_AntInit;
    case GPS_ANTSTATUS_DONTKNOW:
        return s_AntDontKnow;
    case GPS_ANTSTATUS_OK:
        return s_AntOk;
    case GPS_ANTSTATUS_SHORT:
        return s_AntShort;
    case GPS_ANTSTATUS_OPEN:
        return s_AntOpen;
    }
    return s_UnknownState;
}

static int latchAntennaState(unsigned int state)
{
    if (g_FlexGPS.antState != state) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, s_AntChange, s_latchAntennaState, AntStateName(g_FlexGPS.antState),
                  g_FlexGPS.antState, AntStateName(state), state);
        g_FlexGPS.antState = state;
    }
    return g_FlexGPS.antState;
}

static short getCoreVersion(void)
{
    short v = -1;

    pthread_mutex_lock(&FlexGPS_VersionMutex);
    if (g_FlexGPS.verValid)
        v = g_FlexGPS.verMinor + g_FlexGPS.verMajor * 100;
    pthread_mutex_unlock(&FlexGPS_VersionMutex);
    return v;
}

int FlexGPS_NMEA_HandleTXT(void *ctx, const char *msg, int len)
{
    const char *p;
    char *q;
    char *ver = 0;
    char *end;
    long major, minor;
    char c;

    if (msg == 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_NMEA_HandleTXT $ERR NULL-Ptr call\n");
        return -1;
    }
    if (len < 9)
        return -1;
    if (g_FlexGPS.mode != 6) {
        msg += 2;
        __asm__ ("" : "+r" (msg));
        c = *msg++;
        {
            register const char *err __asm__("r7") = msg;
            __asm__ ("" : "+r" (msg));
            if (c != ',') {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_NMEA_HandleTXT unexpected NMEA string %s\n", err);
                return -1;
            }
            msg += 5;
        }
    } else {
        msg += 3;
    }
    p = msg + 1;
    if (g_FlexGPS.mode == 6 && g_FlexGPS.x7c == -2) {
        g_FlexGPS.x78 = g_FlexGPS.model;
        g_FlexGPS.x7c = 1;
        g_FlexGPS.verMajor = 1;
        g_FlexGPS.verMinor = 0;
        g_FlexGPS.coreVersion = getCoreVersion();
        strcpy(g_FlexGPS.swVersion, "NMEA stand.");
        strcpy(g_FlexGPS.hwVersion, "NMEA stand.");
        strcpy(g_FlexGPS.romVersion, "");
        strcpy(g_FlexGPS.extVersion, "");
        g_FlexGPS.model = 6;
        g_FlexGPS.verX1c = 1;
        g_FlexGPS.verX18 |= 1;
    }
    if (g_FlexGPS.verValid != 1) {
        if (strstr(p, "ANTARIS ATR0620")) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() Detected ANTARIS 3 ATR0620 GPS\n", __FUNCTION__);
            g_FlexGPS.model = 4;
            FlexGPS_DetectState |= 0x10;
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "GPS detection state 0x%02X\n", FlexGPS_DetectState);
        } else if (strstr(p, "ANTARIS ATR062x")) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() Detected ANTARIS 4 ATR062x GPS\n", __FUNCTION__);
            g_FlexGPS.model = 5;
            FlexGPS_DetectState |= 0x20;
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "GPS detection state 0x%02X\n", FlexGPS_DetectState);
        } else if (strstr(p, "ANTARIS ATR0621")) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() Detected ANTARIS 4 ATR0621 GPS\n", __FUNCTION__);
            g_FlexGPS.model = 5;
            FlexGPS_DetectState |= 0x40;
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "GPS detection state 0x%02X\n", FlexGPS_DetectState);
        }
        if (strstr(p, "u-blox ag")) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() Detected UBX capability\n", __FUNCTION__);
            g_FlexGPS.verX18 |= 2;
            FlexGPS_DetectState |= 4;
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "GPS detection state 0x%02X\n", FlexGPS_DetectState);
            return 0;
        }
        if (strstr(p, "NMEA unknown msg")) {
            g_FlexGPS.unknownNmeaCnt++;
            if (FlexGPS_MgrState != 2)
                DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                          "%s() Unintelligible NMEA sent to receiver; Check RESET line.\n", __FUNCTION__);
        }
        if (!(g_FlexGPS.verX18 & 1)) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() Detected NMEA capability\n", __FUNCTION__);
            g_FlexGPS.verX18 |= 1;
            FlexGPS_DetectState |= 8;
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "GPS detection state 0x%02X\n", FlexGPS_DetectState);
        }
    }
    switch ((unsigned int)g_FlexGPS.model) {
    case 4:
    case 5:
        if (strstr(p, "ANTSTATUS=DONTKNOW"))
            latchAntennaState(GPS_ANTSTATUS_DONTKNOW);
        else if (strstr(p, "ANTSTATUS=SHORT"))
            latchAntennaState(GPS_ANTSTATUS_SHORT);
        else if (strstr(p, "ANTSTATUS=OPEN"))
            latchAntennaState(GPS_ANTSTATUS_OPEN);
        else if (strstr(p, "ANTSTATUS=OK"))
            latchAntennaState(GPS_ANTSTATUS_OK);
        else if (strstr(p, "ANTSTATUS=INIT"))
            latchAntennaState(GPS_ANTSTATUS_INIT);
        if (g_FlexGPS.verValid != 1) {
            if ((q = strstr(p, "ROM CORE")) != 0) {
                g_FlexGPS.verX1c = 1;
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() ROM CORE detected\n", __FUNCTION__);
                ver = q + 8;
                FlexGPS_DetectState |= 1;
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "GPS detection state 0x%02X\n", FlexGPS_DetectState);
            }
            if ((q = strstr(p, "EXT CORE")) != 0) {
                g_FlexGPS.verX1c = 2;
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() FLASH (EXT) CORE detected\n", __FUNCTION__);
                ver = q + 8;
                FlexGPS_DetectState |= 2;
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "GPS detection state 0x%02X\n", FlexGPS_DetectState);
            }
            if (ver != 0) {
                if (*ver != 0) {
                    major = strtol(ver, &end, 10);
                    minor = -1;
                    if (end != 0 && *++end != 0) {
                        if (*end == '0') {
                            minor = strtol(end, 0, 10);
                        } else {
                            minor = strtol(end, 0, 10);
                            if (minor < 10)
                                minor *= 10;
                        }
                    }
                    if (minor < 0) {
                        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() Could not parse version number in string %s\n",
                              __FUNCTION__, ver);
                    } else {
                        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() CORE Version: %02d.%02d (was: %02d.%02d)\n",
                              __FUNCTION__, major, minor, g_FlexGPS.verMajor, g_FlexGPS.verMinor);
                    g_FlexGPS.verMinor = minor;
                    g_FlexGPS.verMajor = major;
                    }
                } else {
                    DbgLvlOut(DbgFd, DbgLvlInfo + 1,
                              "%s() Could not determine version number, version string empty\n", __FUNCTION__);
                }
            }
        }
        break;
    case 6:
        g_FlexGPS.verX1c = 1;
        break;
    default:
        if (FlexGPS_MgrState != 2)
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "$ERR %s() FlexGPS_HW_Modelle %d not yet supported - state %x\n",
                      __FUNCTION__, g_FlexGPS.model, FlexGPS_DetectState);
        return -1;
    }
    if (g_FlexGPS.verX18 && g_FlexGPS.model && (g_FlexGPS.verX1c || g_FlexGPS.mode == 6)
        && g_FlexGPS.verValid != 1) {
        g_FlexGPS.verValid = 1;
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() GPS detection completed  XXX -- OK -- XXX \n", __FUNCTION__);
    } else if (g_FlexGPS.verX18 && g_FlexGPS.model && (g_FlexGPS.verX1c || g_FlexGPS.mode == 6)
               && g_FlexGPS.verValid == 1) {
        DbgLvlOut(DbgFd, DbgLvlInfo, "%s() GPS detection again      XXX -- OK -- XXX \n", __FUNCTION__);
    } else {
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() GPS detection  XXX -- NOK -- XXXXX protocol %d mod %d typ %d\n",
                  __FUNCTION__, g_FlexGPS.verX18, g_FlexGPS.model, g_FlexGPS.verX1c);
    }
    return 0;
}
