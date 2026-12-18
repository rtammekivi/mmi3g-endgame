#include <errno.h>
#include <pthread.h>
#include <sched.h>
#include <string.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include "flexgps.h"

extern const char s_QnxTodo[] __asm__("s_0807fde4");
extern const char s_Qer[] __asm__("s_0807fcf0");
extern const char s_StoerGenCmd[] __asm__("s_08080b10");
extern const char s_StoerGenUnknown[] __asm__("s_08080b30");
extern const char s_StoerGenPre[] __asm__("s_08080b60");
extern const char s_StoerGenPost[] __asm__("s_08080b90");
extern int (*FlexGPS_TimestampCb)(void) __asm__("d_08092a84");
extern unsigned int FlexGPS_LastNmeaTs __asm__("d_0808e4b0");

void doSelectRead(int fd);
int GpsDecAdapt_Decode(const unsigned char *buf, int len);

static unsigned int TestStoergenRxModifiz(char *buf, unsigned int pos, unsigned int max)
{
    if (buf == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_GPS_TestStoergenRxModifiz $ERR NULL-Ptr call\n");
        return -1;
    }
    if (FlexGPS_StoerGenCmd.cmd != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_StoerGenCmd, FlexGPS_StoerGenCmd.cmd);
        if (FlexGPS_StoerGenCmd.cmd == 1) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_StoerGenPre, 1, FlexGPS_StoerGenCmd.cnt, FlexGPS_StoerGenCmd.val, pos);
            while (FlexGPS_StoerGenCmd.cnt != 0) {
                if (pos + 1 >= max)
                    break;
                buf[pos] = FlexGPS_StoerGenCmd.val;
                pos++;
                FlexGPS_StoerGenCmd.cmd = 0;
                FlexGPS_StoerGenCmd.cnt--;
            }
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_StoerGenPost, FlexGPS_StoerGenCmd.cmd, FlexGPS_StoerGenCmd.cnt,
                      FlexGPS_StoerGenCmd.val, pos);
        } else {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_StoerGenUnknown, FlexGPS_StoerGenCmd.cmd);
            FlexGPS_StoerGenCmd.cmd = 0;
        }
    }
    return pos;
}

void FlexGPS_RxTask(int mode)
{
    char buf[56];
    struct sched_param param;
    struct timespec ts;
    int policy;
    int n;
    unsigned short fd;
    short len;
    int i;
    const char *name;

    ts.tv_sec = 0;
    ts.tv_nsec = 3000000;
    nanosleep(&ts, NULL);
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Start FlexGPS: Rx-Task (Modus = %d)", mode);
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, " von Task (TID=%p) %s \n", 0, s_QnxTodo);
    pthread_getschedparam(pthread_self(), &policy, &param);
    if (policy == SCHED_RR)
        name = "SCHED_RR";
    else if (policy == SCHED_FIFO)
        name = "SCHED_FIFO";
    else if (policy == SCHED_OTHER)
        name = "SCHED_OTHER";
    else
        name = "unknown";
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "thread %x policy: '%s', priority: %d\n", pthread_self(), name,
              param.sched_priority);
    fd = g_FlexGPS.sioFd;
    if (fd == 0)
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS / Receive Task $ERR: Falscher Filedesciptor %d!\n", fd);
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS RxTask wait 4 Manager GPS-Reset Rdy\n");
    while (!(g_FlexGPS.resetFlags & 1)) {
        ts.tv_sec = 0;
        ts.tv_nsec = 2000000;
        nanosleep(&ts, NULL);
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS RxTask running\n");
    if (ioctl(fd, FIONREAD, &n) == -1) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "Problem $ERR p: %d %d FD= %d AnzZeich %d -> 0\n", -1, errno, fd, n);
        n = 0;
    } else {
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS Rx-Task nach SIO-Reset %d Zeichen in SIO(erwarte 0)\n", n);
    }
    if (g_FlexGPS.mode == 6) {
        doSelectRead(fd);
        return;
    }
    for (;;) {
        FlexGPS_TxCaller++;
        if ((n = tcischars(fd)) == -1) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "Problem $ERR p: %d %d -> '%s' FD= %d AnzZeich %d -> 0\n", -1, errno,
                      strerror(errno), fd, n);
            n = 0;
        }
        if (n <= 0) {
            ts.tv_sec = 0;
            ts.tv_nsec = 16000000;
            nanosleep(&ts, NULL);
            if (ioctl(fd, FIONREAD, &n) == -1) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "Problem 2 $ERR: %d %d FD= %d AnzZeich %d -> 0\n", -1, errno, fd, n);
                n = 0;
            } else if (n <= 0) {
                n = 1;
                if (FlexGPS_TimestampCb != NULL)
                    FlexGPS_LastNmeaTs = FlexGPS_TimestampCb();
            }
        }
        if (n > 54)
            len = 55;
        else
            len = n;
        if (len <= 0)
            continue;
        n = read(fd, buf, len);
        if (n <= 0) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS-Rx $ERR:%d, errno=%d, FD = %d\n", n, errno, fd);
            n = 0;
            continue;
        }
        if (!(g_FlexGPS.resetFlags & 1)) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "$ERR FlexGPS_FLAG_RX_SCHLEIFE_LAEUFT blockiert.\n");
            while (!(g_FlexGPS.resetFlags & 1)) {
                n = 0;
                ts.tv_sec = 0;
                ts.tv_nsec = 16000000;
                nanosleep(&ts, NULL);
            }
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "$ERR FlexGPS_FLAG_RX_SCHLEIFE_LAEUFT wieder freigegeben.\n");
        }
        g_FlexGPS.sioCnt += n;
        g_FlexGPS.sioSinceTel += n;
        if (g_FlexGPS.updMode == 2) {
            buf[n] = 0;
            if (n == 1)
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, " RxUpd: 0x%02X\n", (unsigned char)buf[0]);
            else
                FlexGPS_HexDump((int)buf, n, 0, "RxU", DbgFd);
        }
        n = TestStoergenRxModifiz(buf, n, 55);
        if (FlexGPS_RxDumpFd != 0 && g_FlexGPS.updMode != 2) {
            for (i = 0; i < n; i++) {
                if ((unsigned int)FlexGPS_RxSioCnt > 399)
                    break;
                ((char *)FlexGPS_RxDumpFd)[FlexGPS_RxSioCnt] = buf[i];
                FlexGPS_RxSioCnt++;
            }
            if ((unsigned int)FlexGPS_RxSioCnt > 399 && g_FlexGPS.noRxElemCnt <= 14) {
                if ((n = DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                                   "FlexGPS $ERR Zu viele Zeichen, ohne da\337 ein Telegramm erkannt wurde: %u niTeleQu %u\n",
                                   FlexGPS_RxSioCnt, g_FlexGPS.noRxElemCnt)) != 0)
                    FlexGPS_HexDump(FlexGPS_RxDumpFd, FlexGPS_RxSioCnt, 0, s_Qer, DbgFd);
                FlexGPS_RxSioCnt = 0;
            }
        }
        GpsDecAdapt_Decode((unsigned char *)buf, n);
    }
}
