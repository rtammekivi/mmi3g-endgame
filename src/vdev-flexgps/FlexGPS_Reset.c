#include <errno.h>
#include <string.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include "flexgps.h"

extern int FlexGPS_DetectState __asm__("d_0808e4b4");
extern int FlexGPS_MgrState __asm__("d_0808e4a4");
extern int FlexGPS_FactoryRetry __asm__("d_0808e508");
extern const unsigned char s_HotStart[4] __asm__("d_08080bf6");
extern const unsigned char s_ColdStart[4] __asm__("d_08080bfa");
extern const char s_ResetDetect[] __asm__("s_0807fd4c");
extern const char s_SimResetTag[31] __asm__("s_080810a8") __attribute__((aligned(4)));
extern const char s_SimResetErr[] __asm__("s_080810c8");
extern const char s_SimResetOk[] __asm__("s_08081100");

int FlexGPS_TelegQueue_Flush(void);
int FlexGPS_Telegramm_observe(int cmd) __asm__("FUN_080433a0");
void GpsDecAdapt_Reset(void);

static void ResetAutoDetectionInfo(void)
{
    pthread_mutex_lock(&FlexGPS_VersionMutex);
    DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_ResetDetect);
    g_FlexGPS.model = 0;
    g_FlexGPS.verX1c = 0;
    g_FlexGPS.verX18 = 0;
    g_FlexGPS.verValid = 0;
    FlexGPS_DetectState = 0;
    pthread_mutex_unlock(&FlexGPS_VersionMutex);
}

int FlexGPS_Reset(int type)
{
    int n = 0;
    int ret;
    int i;
    int r;
    int w;
    unsigned char hot[4];
    unsigned char cold[4];
    char buf[256];
    struct timespec ts;

    if (g_FlexGPS.resetCb != NULL) {
        if (type == 1) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() SW_RESET called\n", __func__);
            if (g_FlexGPS.model == 4 || g_FlexGPS.model == 5) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS - extensive software reset\n");
                memcpy(hot, s_HotStart, 4);
                memcpy(cold, s_ColdStart, 4);
                FlexGPS_SendUbx(6, 4, hot, 4);
            } else {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_Reset - incompatible reset type %d, receiver model %d \n",
                          type, g_FlexGPS.model);
                return -1;
            }
        } else if (type == 2) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() FACTORY_RESET called\n", __func__);
            if (g_FlexGPS.mode == 6) {
                strcpy(buf, "$PPLMG,0\r\n");
                w = write(g_FlexGPS.sioFd, buf, strlen(buf));
                if (w != strlen(buf)) {
                    DbgLvlOut(DbgFd, DbgLvlInfo + 3, "Error factory reset - GPS off(wrote %d-%d retry %d)", w,
                              strlen(buf), FlexGPS_FactoryRetry);
                } else {
                    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS - factory reset, GPS off\n");
                    ts.tv_sec = 0;
                    ts.tv_nsec = 100000000;
                    nanosleep(&ts, NULL);
                    strcpy(buf, "$PPLMG,3\r\n");
                    w = write(g_FlexGPS.sioFd, buf, strlen(buf));
                    if (w != strlen(buf))
                        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "Error factory reset - GPS on(wrote %d-%d retry %d)", w,
                                  strlen(buf), FlexGPS_FactoryRetry);
                    else
                        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS - factory reset, GPS on\n");
                }
            } else {
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS - factory reset\n");
                memcpy(hot, s_HotStart, 4);
                memcpy(cold, s_ColdStart, 4);
                FlexGPS_SendUbx(6, 4, cold, 4);
            }
        } else if (g_FlexGPS.resetCb(1) != 0) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() $ERR No reset callback for Gps receiver\n", __func__);
            return -1;
        }
        FlexGPS_TelegQueue_Flush();
        if (g_FlexGPS.x16c != 1 && g_FlexGPS.x16c != 2) {
            ResetAutoDetectionInfo();
            g_FlexGPS.x7c = -2;
        }
        ret = FlexGPS_Telegramm_observe(0);
        if (ret != 0) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "$ERR: *** FlexGPS_Man. FlexGPS_Telegramm_observe() ret = %d\n", ret);
            FlexGPS_MgrState = 0;
        }
        memcpy(buf, s_SimResetTag, 31);
        w = write(g_FlexGPS.sioFd, buf, strlen(buf));
        if (w != strlen(buf))
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_SimResetErr, w, strlen(buf));
        else
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, s_SimResetOk);
        ts.tv_sec = 0;
        ts.tv_nsec = 1000000;
        nanosleep(&ts, NULL);
        r = tcflush(g_FlexGPS.sioFd, 0);
        if (r != 0)
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR SIO-Reset Problem1 p: %d %d FD= %d AnzZeich %d -> 0\n", r,
                      errno, g_FlexGPS.sioFd, n);
        if (g_FlexGPS.setBootMode != NULL) {
            if (g_FlexGPS.setBootMode(2) != 0) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() $ERR Gps BootMode is not available\n", __func__);
                return -1;
            }
            if (g_FlexGPS.verX20 == 1) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() Setting starttype to ROM\n", __func__);
                g_FlexGPS.setBootMode(0);
            } else {
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() Setting starttype to FLASH (startTypeReq: %d)\n", __func__,
                          g_FlexGPS.verX20);
                g_FlexGPS.setBootMode(1);
            }
        } else {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "%s() $ERR Can't set bootmode, callback not installed (startTypeReq: %d)\n", __func__,
                      g_FlexGPS.verX20);
            return -1;
        }
        if (type != 1 && type != 2) {
            if (g_FlexGPS.resetCb(0) != 0) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s() $ERR Can't take Gps receiver from reset\n", __func__);
                return -1;
            }
        }
        for (i = 0; i < 3; i++) {
            r = ioctl(g_FlexGPS.sioFd, FIONREAD, &n);
            if (r == -1)
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR SIO-Reset Problem3 p: %d %d FD= %d AnzZeich %d -> 0\n",
                          r, errno, g_FlexGPS.sioFd, n);
            else if (n != 0)
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "SIO-ResetLoop %d, %d Z gef:\n", i, n);
            ts.tv_sec = 0;
            ts.tv_nsec = 1000000;
            nanosleep(&ts, NULL);
        }
        r = ioctl(g_FlexGPS.sioFd, FIONREAD, &n);
        if (r == -1)
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR SIO-Reset Problem5 p: %d %d FD= %d AnzZeich %d -> 0\n", r,
                      errno, g_FlexGPS.sioFd, n);
        else
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS SIO-Reset Nach FIOFLUSH %d Zeichen in SIO\n", n);
        if (type != 3)
            GpsDecAdapt_Reset();
    } else {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "Problem: $ERR FlexGPS_Reset(): Callbacks nicht gesetzt!\n");
        return -1;
    }
    g_FlexGPS.resetFlags |= 1;
    return ret == 0 ? 0 : -1;
}
