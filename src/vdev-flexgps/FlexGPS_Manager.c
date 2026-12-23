#include <errno.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "flexgps.h"

struct FlexGPS_NmeaCfg {
    int debugOn;
    int waitMs;
};

enum FlexGPS_State {
    FLEXGPS_RESET,
    FLEXGPS_PREPARE,
    FLEXGPS_CONFIG,
    FLEXGPS_PREPARE_OBSERVER,
    FLEXGPS_RUN,
    FLEXGPS_GPSUPDATE,
    FLEXGPS_GPSERROR,
    FLEXGPS_WAIT_STARTUP,
    FLEXGPS_SWUPLOAD,
    FLEXGPS_UPDATE_FAILED,
    FLEXGPS_FLASH_ERROR,
    FLEXGPS_HW_DEFECT,
    FLEXGPS_FLASH_DEFECT,
    FLEXGPS_UPDATE_FINISHED
};

extern enum FlexGPS_State FlexGPS_MgrState __asm__("d_0808e4a4");
extern long FlexGPS_MgrHold __asm__("d_0808d6d4");
extern unsigned char FlexGPS_BailCnt __asm__("d_0808e53c");
extern unsigned int FlexGPS_UpdTimeout __asm__("d_0808e540");
extern int FlexGPS_NmeaRetry __asm__("d_0808e544");
extern short FlexGPS_CyclicUbx __asm__("d_08092aac");
extern struct FlexGPS_NmeaCfg FlexGPS_NmeaCfg __asm__("d_08092c58");
extern int (*FlexGPS_TimestampCb)(void) __asm__("d_08092a84");
extern int FlexGPS_TimestampCnt __asm__("d_0808e4b8");

extern const char s_ModeUnknown[] __asm__("s_0808174c");
extern const char s_UpdateFinished[] __asm__("s_0808175c");
extern const char s_FlashDefect[] __asm__("s_0808176c");
extern const char s_HwDefect[] __asm__("s_0808177c");
extern const char s_FlashError[] __asm__("s_08081788");
extern const char s_UpdateFailed[] __asm__("s_08081794");
extern const char s_SwUpload[] __asm__("s_080817a4");
extern const char s_WaitStartup[] __asm__("s_080817b0");
extern const char s_GpsError[] __asm__("s_080817c0");
extern const char s_GpsUpdate[] __asm__("s_080817cc");
extern const char s_Run[] __asm__("s_080817d8");
extern const char s_PrepareObserver[] __asm__("s_080817dc");
extern const char s_Config[] __asm__("s_080817f0");
extern const char s_Prepare[] __asm__("s_080817f8");
extern const char s_Reset[] __asm__("s_08081800");
extern const char s_UpdModeChanged[] __asm__("s_080815c8");
extern const char s_UpdModeTimingErr[] __asm__("s_08081604");
extern const char s_PrepareRet[] __asm__("s_080818c4");

int FlexGPS_Updater_Prepare(void) __asm__("FUN_08048cc0");
int FlexGPS_Telegramm_observe(int state) __asm__("FUN_080433a0");
int FlexGPS_GPS_Start(int mode) __asm__("FUN_08043b80");
int GpsGetUbxCyclicCount(int cfg) __asm__("FUN_08054e60");
int GpsConfAdapt_SetBaudrate(int ver) __asm__("FUN_08048aa0");
int GpsConfAdapt_SetMode(int mode) __asm__("FUN_08048bc0");
void GpsDecAdapt_SetPlainMode(int on) __asm__("FUN_08049140");
void NLUpdAdapt_GpsUpdateStart(struct FlexGPS_UpdateInfo *info, int arg) __asm__("FUN_08048580");
void NLUpdAdapt_SetBaudrate(int baud) __asm__("FUN_08048600");
int NLUpdAdapt_GpsUpdateStop(void) __asm__("FUN_08048640");
int NLUpdAdapt_GetResult(void) __asm__("FUN_08048660");
int NLUpdAdapt_GetProgress(void) __asm__("FUN_08048680");
void FlexGPS_ReleaseFwBuffer(void);
void FlexGPS_PrintStats(int fd);
void FlexGPS_ReadConfigVersion(void);
int FlexGPS_StartAntennaThread(void);
void FlexGPS_ChangeGPS_SIO_Baudrate(int baud, char parity);

static int FlexGPS_Timestamp(void)
{
    FlexGPS_TimestampCnt++;
    if (FlexGPS_TimestampCb != 0)
        return FlexGPS_TimestampCb();
    return FlexGPS_TimestampCnt;
}

static const char *FlexGPS_StateName(unsigned int state)
{
    switch (state) {
    case 0:
        return s_Reset;
    case 1:
        return s_Prepare;
    case 2:
        return s_Config;
    case 3:
        return s_PrepareObserver;
    case 4:
        return s_Run;
    case 5:
        return s_GpsUpdate;
    case 6:
        return s_GpsError;
    case 7:
        return s_WaitStartup;
    case 8:
        return s_SwUpload;
    case 9:
        return s_UpdateFailed;
    case 10:
        return s_FlashError;
    case 11:
        return s_HwDefect;
    case 12:
        return s_FlashDefect;
    case 13:
        return s_UpdateFinished;
    }
    return s_ModeUnknown;
}

static void FlexGPS_setUpdateMode(int mode)
{
    int ret;

    if (mode == 0) {
        ret = FlexGPS_ChangeGPS_SIO_Timing(g_FlexGPS.sioFd, 0);
        if (ret != 0)
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_UpdModeTimingErr, ret);
    }
    if (g_FlexGPS.updMode != mode) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, s_UpdModeChanged, g_FlexGPS.updMode, mode);
        g_FlexGPS.updMode = mode;
    }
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

static int FlexGPS_Prepare(void)
{
    int ret = FlexGPS_Updater_Prepare();

    DbgLvlOut(DbgFd, DbgLvlInfo + 1, s_PrepareRet, ret);
    return ret;
}

void *FlexGPS_Manager(void *mode)
{
    char buf[256];
    struct timespec ts;
    int ticks;
    int ret = 0;
    int n;
    int ver;
    struct FlexGPS *gps;

    ticks = 0;
    ts.tv_sec = 0;
    ts.tv_nsec = 1000000;
    nanosleep(&ts, NULL);
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Start FlexGPS: Manager Thread (Modus = %d)", (int)mode);
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "ManagerTask thread is %d\n", pthread_self());
    g_FlexGPS.resetCnt = 0;
    for (;;) {
        g_FlexGPS.drvState = FlexGPS_MgrState;
        switch (FlexGPS_MgrState) {
        case 1:
            ts.tv_sec = 0;
            ts.tv_nsec = FlexGPS_NmeaCfg.waitMs * 1000000;
            ret = nanosleep(&ts, NULL);
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPSManager wait NMEA for Config = %dms \n", FlexGPS_NmeaCfg.waitMs);
            if (ret != 0)
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPSManager $ERR nanosleep 0x%X; errno = %d \n", ret, errno);
            break;
        case 3:
        case 4:
        case 11:
            ts.tv_sec = 1;
            ts.tv_nsec = 0;
            ret = nanosleep(&ts, NULL);
            if (ret != 0)
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPSManager $ERR nanosleep 0x%X; errno = %d \n", ret, errno);
            break;
        case 8:
            ts.tv_sec = 0;
            ts.tv_nsec = 5000000;
            ret = nanosleep(&ts, NULL);
            if (ret != 0)
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPSManager $ERR nanosleep 0x%X; errno = %d \n", ret, errno);
            break;
        default:
            ts.tv_sec = 0;
            ts.tv_nsec = 10000000;
            nanosleep(&ts, NULL);
            break;
        }
        switch (FlexGPS_MgrState) {
        case 0:
            if (g_FlexGPS.x160 != 0)
                g_FlexGPS.verX20 = 1;
            ret = FlexGPS_GPS_Start(g_FlexGPS.x16c);
            if (ret != 0) {
                ts.tv_sec = 1;
                ts.tv_nsec = 0;
                ret = nanosleep(&ts, NULL);
                ts.tv_sec = 1;
                FlexGPS_MgrState = 0;
                break;
            }
            if (g_FlexGPS.mode == 6) {
                FlexGPS_NmeaRetry++;
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "RNEG test software, disable GPS coldstart $PPLMG,3");
                strcpy(buf, "$PPLMN,1,0,1,1,1,1,1,1\r\n");
                n = write(g_FlexGPS.sioFd, buf, strlen(buf));
                if (n != strlen(buf))
                    DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                              "Error writing NMEA GPS configuration sequence (wrote %d-%d retry %d)", n, strlen(buf),
                              FlexGPS_NmeaRetry);
                else
                    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS - wrote NMEA GPS configuration sequence\n");
                if (FlexGPS_NmeaCfg.debugOn != 0) {
                    strcpy(buf, "$PPLMB,1,1\r\n");
                    n = write(g_FlexGPS.sioFd, buf, strlen(buf));
                    if (n != strlen(buf))
                        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "Error switch NMEA debug data on (wrote %d-%d retry %d)", n,
                                  strlen(buf), FlexGPS_NmeaRetry);
                    else
                        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "switch NMEA debug data on \n");
                }
                ts.tv_sec = 0;
                ts.tv_nsec = 200000000;
                ret = nanosleep(&ts, NULL);
                ts.tv_sec = 1;
            }
            ticks = 100;
            FlexGPS_MgrHold = 4;
            if (g_FlexGPS.x16c == 1 || g_FlexGPS.x16c == 2)
                FlexGPS_MgrState = 4;
            else
                FlexGPS_MgrState = 7;
            break;
        case 7:
if (g_FlexGPS.verValid != 0) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() %d wait ticks remaining\n", __func__, ticks);
            if (g_FlexGPS.mode == 6) {
                FlexGPS_MgrState = 3;
                break;
            }
            FlexGPS_MgrState = 1;
            if (g_FlexGPS.verX1c != g_FlexGPS.verX20) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() $ERR Incorrect Reboot! (requested = %d, got = %d)", __func__,
                          g_FlexGPS.verX20, g_FlexGPS.verX1c);
                if (g_FlexGPS.updMode == 1 || g_FlexGPS.updMode == 4) {
                    FlexGPS_setUpdateMode(7);
                    FlexGPS_MgrState = 9;
                }
                if (g_FlexGPS.updMode == 0)
                    FlexGPS_MgrState = 10;
            } else {
                if (g_FlexGPS.updMode == 1) {
                    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() Update commencing, ROMBoot done\n", __func__);
                    FlexGPS_setUpdateMode(2);
                    g_FlexGPS.setBootMode(1);
                    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() Set update download baudrate to NavLibs %baud\n", __func__,
                              g_FlexGPS.updBaudrate);
                    NLUpdAdapt_SetBaudrate(g_FlexGPS.updBaudrate);
                    NLUpdAdapt_GpsUpdateStart(&g_FlexGPS.update, g_FlexGPS.model);
                    FlexGPS_MgrState = 8;
                }
                if (g_FlexGPS.updMode == 4) {
                    FlexGPS_setUpdateMode(0);
                    FlexGPS_MgrState = 1;
                }
            }
 break; }
                if (ticks > 0)
                    ticks--;
                if (ticks != 0)
                    break;
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() Timeout, GPS not detected.\n", __func__);
                if (g_FlexGPS.restartCnt <= 4) {
                    g_FlexGPS.restartCnt++;
                    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() Suggesting another restart (%d)\n", __func__,
                              g_FlexGPS.restartCnt);
                    FlexGPS_MgrState = 0;
                } else {
                    DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() $ERR Ran out of restart retries\n", __func__);
                    if (g_FlexGPS.verX20 == 1) {
                        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() Switching to HW_DEFECT\n", __func__);
                        FlexGPS_BailCnt = 0;
                        FlexGPS_MgrState = 11;
                    } else {
                        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() Switching to FLASH_DEFECT\n", __func__);
                        FlexGPS_MgrState = 12;
                    }
                    if (g_FlexGPS.verX20 == 1 && g_FlexGPS.updMode == 1) {
                        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() $ERR Update failed, can't start ROM\n", __func__);
                        FlexGPS_setUpdateMode(5);
                        FlexGPS_MgrState = 13;
                    }
                    if (g_FlexGPS.verX20 == 2 && g_FlexGPS.updMode == 4) {
                        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() $ERR Update failed, can't start FLASH\n", __func__);
                        FlexGPS_setUpdateMode(6);
                        FlexGPS_MgrState = 13;
                    }
                }
            break;
        case 8:
            ret = NLUpdAdapt_GetResult();
            if (g_FlexGPS.updResult != ret) {
                g_FlexGPS.updResult = ret;
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS_Man. Updatefortschritt %d\n", ret);
            }
            ret = NLUpdAdapt_GpsUpdateStop();
            if (ret != 0 && FlexGPS_Timestamp() < FlexGPS_UpdTimeout)
                break;
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() Upload complete, invoking last restart from Flash (err = %d)\n",
                      __func__, ret);
            if (ret != 0) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, " FlexGPS-Update $ERR Timeout!\n");
                GpsDecAdapt_SetPlainMode(0);
            }
            FlexGPS_ChangeGPS_SIO_Baudrate(g_FlexGPS.baud, g_FlexGPS.parity);
            FlexGPS_setUpdateMode(4);
            g_FlexGPS.verX20 = 2;
            FlexGPS_MgrState = 13;
            break;
        case 9:
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_Man. $ERR Upd-Result = %d\n", NLUpdAdapt_GetProgress());
            DbgLvlOut(DbgFd, DbgLvlInfo + 1,
                      "FlexGPS_Man. Update abbrechen + \334bergang zum Reset. Evt. erholt er sich.\n");
            FlexGPS_setUpdateMode(0);
            FlexGPS_MgrState = 0;
            break;
        case 13:
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "Release temp. allocated GPS firmwarefile memory \n");
            if (g_FlexGPS.updMode == 4) {
                FlexGPS_ReleaseFwBuffer();
                FlexGPS_MgrState = 0;
            } else if (g_FlexGPS.updMode == 5 || g_FlexGPS.updMode == 6) {
                FlexGPS_ReleaseFwBuffer();
                FlexGPS_MgrState = 9;
            } else if (g_FlexGPS.updMode == 0) {
                FlexGPS_ReleaseFwBuffer();
                FlexGPS_MgrState = 1;
            } else {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "STATE UPDATE_FINISHED unknown request\n");
                FlexGPS_MgrState = 0;
            }
            break;
        case 10:
        case 12:
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "%s() $ERR FLASH ERROR: No GPS-Flash or Firmware in Flash found, try GPS Update\n", __func__);
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() $ERR FLASH ERROR: or to invert dev-sysregs signal GPSRom\n",
                      __func__);
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() $ERR Bailed out mStatus = %d\n", __func__, FlexGPS_MgrState);
            if (FlexGPS_MgrState == 12) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() $ERR FLASH DEFECT: Override, starting from ROM\n", __func__);
                g_FlexGPS.verX20 = 1;
                FlexGPS_MgrState = 0;
            }
            if (FlexGPS_MgrState == 10) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() $ERR FLASH ERROR: Override, allowing ROM-START\n", __func__);
                FlexGPS_MgrState = 1;
            }
            FlexGPS_PrintStats(DbgFd);
            break;
        case 11:
            if (FlexGPS_BailCnt == 0) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() $ERR Bailed out mStatus = %d\n", __func__, FlexGPS_MgrState);
                FlexGPS_PrintStats(DbgFd);
            }
            if (++FlexGPS_BailCnt >= 120)
                FlexGPS_BailCnt = 0;
            if (FlexGPS_MgrHold == 0)
                FlexGPS_MgrState = 6;
            break;
        case 1:
            if (FlexGPS_Prepare() == 0)
                FlexGPS_MgrState = 2;
            else
                FlexGPS_MgrState = 1;
            break;
        case 2:
            ver = getCoreVersion();
            if (ver < 300 || ver > 500) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, " $ERR: Atmel-BootSW Vers nicht feststellbar 0x%X\n", ver);
                ver = 300;
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, " $ERR: --> Weiter mit Defaultkonfiguration Vers 0x%X\n", ver);
            }
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "GPS firmware %d detectet (0x%X)\n", ver, ver);
            if (g_FlexGPS.cfgUser == 1)
                FlexGPS_CyclicUbx = 12;
            else
                FlexGPS_CyclicUbx = GpsGetUbxCyclicCount(GpsGetUbxConfigVersion(ver));
            gps = &g_FlexGPS;
            if (FlexGPS_CyclicUbx < 0)
                DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                          "FlexGPS $ERR Gps Ueberwachung der Zykl. Telegr per KonfigDatei deaktiviert.(0x%X) %d -> %p\n",
                          FlexGPS_CyclicUbx, ver, GpsGetUbxConfigVersion(ver));
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS expected %d cyclic ublox telegrams \n", FlexGPS_CyclicUbx);
            if (gps->cfgUser == 1) {
                GpsConfAdapt_SetMode(gps->cfgUserVersion + 61);
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "GPS config - use user config file\n", ret, ret);
            } else {
                ret = GpsConfAdapt_SetBaudrate(ver);
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "GPS config - use static version (Fw%d)\n", ret);
                if (ret != ver) {
                    if (ret == -1) {
                        DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                                  "$ERR: *** FlexGPS_Man. FlexGPS_Config: NavLibs konnten Konfig f\374r Atmel Firmware %d nicht finden - return %d\n",
                                  ver, ret);
                        DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                                  "$ERR: *** ... FlexGPS_Config: Es wurde keine Konfiguration an den GPS gesendet!\n");
                    } else {
                        DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                                  "$ERR: *** FlexGPS_Man. FlexGPS_Config: NavLibs haben andere Konfig f\374r Atmel Firmware %d verwendet - return %d Kann nicht auftreten!\n",
                                  ver, ret);
                    }
                    FlexGPS_MgrState = 2;
                    break;
                }
            }
            FlexGPS_ReadConfigVersion();
            FlexGPS_MgrState = 3;
            break;
        case 3:
            ret = FlexGPS_Telegramm_observe(3);
            FlexGPS_PrintStats(DbgFd);
            if (g_FlexGPS.mode == 6) {
                if (FlexGPS_StartAntennaThread() != 0)
                    DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                              "$ERR: *** FlexGPS_Man. FlexGPS_Telegramm_observe State %d, can not create antenna state thread\n",
                              3);
                else
                    DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_Man. create antenna state thread\n", 3);
            }
            if (ret == 0) {
                FlexGPS_MgrState = 4;
            } else if (ret == 3) {
                if (FlexGPS_BailCnt == 0) {
                    FlexGPS_BailCnt = 1;
                    DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                              "$ERR: *** FlexGPS_Man. FlexGPS_Telegramm_observe State %d aufgerufen - return %d\n", 3,
                              ret);
                }
                FlexGPS_MgrState = ret;
            } else {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                          "$ERR: *** FlexGPS_Man. FlexGPS_Telegramm_observe State %d aufgerufen - unexpected return %d\n",
                          3, ret);
                FlexGPS_MgrState = 0;
            }
            break;
        case 4:
            ret = FlexGPS_Telegramm_observe(4);
            if (ret != 0) {
                FlexGPS_MgrState = 6;
                break;
            }
            if (g_FlexGPS.updMode == 1) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS_Man. \334bergang RUN -> RESET f\374r Update\n");
                g_FlexGPS.startTime = FlexGPS_Timestamp();
                FlexGPS_UpdTimeout = g_FlexGPS.startTime + 24000;
                g_FlexGPS.restartCnt = 0;
                g_FlexGPS.updResult = -1;
                g_FlexGPS.verX20 = 1;
                ret = FlexGPS_ChangeGPS_SIO_Timing(g_FlexGPS.sioFd, 1);
                if (ret != 0)
                    DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_Man. $ERR: FlexGPS_ChangeGPS_SIO_Timing ret = %d\n", ret);
                FlexGPS_MgrState = 0;
            }
            if (FlexGPS_MgrHold == 0) {
                if (g_FlexGPS.x16c == 1 || g_FlexGPS.x16c == 2) {
                    DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                              "FlexGPS_Man. devctl called to reset GPS - %d Resets up to now, ts = %lu\n",
                              g_FlexGPS.resetCnt, FlexGPS_Timestamp());
                    g_FlexGPS.resetCnt++;
                    FlexGPS_MgrState = 0;
                } else {
                    FlexGPS_MgrState = 6;
                }
            }
            break;
        case 6:
            if (ret == 1) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                          "$ERR: *** FlexGPS_Man. da Diskrepanz Ubx Telegramm Anzahl HW reseten - %d Resets up to now, ts = %lu\n",
                          g_FlexGPS.resetCnt, FlexGPS_Timestamp());
                g_FlexGPS.resetCnt++;
                g_FlexGPS.x16c = 0;
                FlexGPS_MgrState = 0;
            } else if (ret == 0) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                          "$ERR: *** FlexGPS_Man. evtl. Timestamp entfallen HW reseten - %d Resets up to now, ts = %lu\n",
                          g_FlexGPS.resetCnt, FlexGPS_Timestamp());
                g_FlexGPS.resetCnt++;
                FlexGPS_MgrState = 0;
            } else if (FlexGPS_MgrHold == 0) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                          "$ERR: *** FlexGPS_Man. devctl called to reset GPS - %d Resets up to now, ts = %lu\n",
                          g_FlexGPS.resetCnt, FlexGPS_Timestamp());
                g_FlexGPS.resetCnt++;
                FlexGPS_MgrState = 0;
            } else {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "$ERR: *** FlexGPS_Man. unkown Error %d - Reset requested\n", ret);
                FlexGPS_MgrState = 0;
            }
            break;
        case 5:
            FlexGPS_MgrState = 5;
            break;
        default:
            FlexGPS_MgrState = 0;
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "$ERR: *** FlexGPS_Man. > default < ");
            break;
        }
        if (g_FlexGPS.drvState != FlexGPS_MgrState)
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() Statechange - '%s' (%d) -> '%s' (%d)\n", __func__,
                      FlexGPS_StateName(g_FlexGPS.drvState), g_FlexGPS.drvState,
                      FlexGPS_StateName(FlexGPS_MgrState), FlexGPS_MgrState);
    }
}
