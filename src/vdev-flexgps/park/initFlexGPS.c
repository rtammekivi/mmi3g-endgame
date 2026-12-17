#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "flexgps.h"

extern int FlexGPS_DetectState __asm__("d_0808e4b4");
extern char *FlexGPS_RxDumpBuf __asm__("d_08092a80");
extern int FlexGPS_X8092a74 __asm__("d_08092a74");
extern const char s_ResetDetect[] __asm__("s_0807fd4c");
extern const char s_AttrInitErr[] __asm__("s_08081820");
extern const char s_DetachErr[] __asm__("s_08081854");
extern const char s_CreateErr[] __asm__("s_08081894");

short FlexGPS_ReadConfigFile(FILE *f) __asm__("FUN_08047700");
struct FlexGPS_QElem *FlexGPS_QueueElementCreate(unsigned long flags, unsigned long size);
int FlexGps_NavLibUpdaterAdapt_init(void);
void *FlexGPS_Manager(void *arg) __asm__("FUN_08044ca0");
void *FlexGPS_RxTask(void *arg) __asm__("FUN_08046b00");

int initFlexGPS(int fd, int (*setBootMode)(int), int (*resetCb)(int), int x160, FILE *cfg)
{
    pthread_attr_t mgrAttr;
    pthread_attr_t rxAttr;
    int mode;
    int i;
    int r;
    struct FlexGPS_QElem *e;

    mode = g_FlexGPS.mode;
    memset(&g_FlexGPS, 0, 0x1c8);
    g_FlexGPS.telPerSec = -1;
    g_FlexGPS.resetFlags &= ~1;
    g_FlexGPS.parity = 'N';
    g_FlexGPS.mode = mode;
    g_FlexGPS.sioFd = fd;
    g_FlexGPS.baud = 57600;
    g_FlexGPS.resetCb = resetCb;
    g_FlexGPS.x16c = 0;
    g_FlexGPS.x160 = x160;
    if (mode == 6) {
        g_FlexGPS.setBootMode = setBootMode;
        g_FlexGPS.verX20 = 1;
        g_FlexGPS.sioCnt = 0;
        g_FlexGPS.sioSinceTel = 0;
        g_FlexGPS.sioNotInTel = 0;
        g_FlexGPS.decoderCnt = 0;
        g_FlexGPS.txCnt = 0;
        g_FlexGPS.unknownNmeaCnt = 0;
        g_FlexGPS.deintTooFew = 0;
        g_FlexGPS.deintTooMany = 0;
        g_FlexGPS.x7c = -2;
        g_FlexGPS.hwStatusValid = 0;
        g_FlexGPS.antState = 0;
        g_FlexGPS.updBaudrate = 115200;
        g_FlexGPS.nmeaCnt = 0;
        g_FlexGPS.ubxCnt = 0;
        g_FlexGPS.qElemCnt = 0;
        g_FlexGPS.rxQueue = 0;
        g_FlexGPS.noRxElemCnt = 0;
        g_FlexGPS.updResult = 0;
        pthread_mutex_lock(&FlexGPS_VersionMutex);
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_ResetDetect);
        g_FlexGPS.model = 0;
        g_FlexGPS.verX1c = 0;
        g_FlexGPS.verX18 = 0;
        g_FlexGPS.verValid = 0;
        FlexGPS_DetectState = 0;
        pthread_mutex_unlock(&FlexGPS_VersionMutex);
    } else {
        g_FlexGPS.setBootMode = setBootMode;
        g_FlexGPS.verX20 = 2;
        g_FlexGPS.sioCnt = 0;
        g_FlexGPS.sioSinceTel = 0;
        g_FlexGPS.sioNotInTel = 0;
        g_FlexGPS.decoderCnt = 0;
        g_FlexGPS.txCnt = 0;
        g_FlexGPS.unknownNmeaCnt = 0;
        g_FlexGPS.deintTooFew = 0;
        g_FlexGPS.deintTooMany = 0;
        g_FlexGPS.x7c = -2;
        g_FlexGPS.hwStatusValid = 0;
        g_FlexGPS.antState = 0;
        g_FlexGPS.updBaudrate = 115200;
        g_FlexGPS.nmeaCnt = 0;
        g_FlexGPS.ubxCnt = 0;
        g_FlexGPS.qElemCnt = 0;
        g_FlexGPS.rxQueue = 0;
        g_FlexGPS.noRxElemCnt = 0;
        g_FlexGPS.updResult = 0;
        pthread_mutex_lock(&FlexGPS_VersionMutex);
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_ResetDetect);
        g_FlexGPS.model = 0;
        g_FlexGPS.verX1c = 0;
        g_FlexGPS.verX18 = 0;
        g_FlexGPS.verValid = 0;
        FlexGPS_DetectState = 0;
        pthread_mutex_unlock(&FlexGPS_VersionMutex);
    }
    if (cfg != NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS GPS config file present\n");
        FlexGPS_ReadConfigFile(cfg);
    } else {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS No GPS config file GPS_ConfigFileHandle = NULL\n");
        g_FlexGPS.cfgUser = 0;
    }
    for (i = 0; i < 90; i++) {
        e = FlexGPS_QueueElementCreate(0, 600);
        if (e == NULL) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR Kann Rx QueueElement Nr %d nicht anlegen -> Abort\n", i);
            return -1;
        }
        if (i == 0)
            g_FlexGPS.rxQueue = e;
    }
    r = FlexGps_NavLibUpdaterAdapt_init();
    if (r != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR FlexGps_NavLibUpdaterAdapt_init ret = %d -> Abort\n", r);
        return -1;
    }
    FlexGPS_RxDumpBuf = malloc(400);
    if (FlexGPS_RxDumpBuf == NULL)
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR Kann Debugspeicher nicht allozieren errno %d\n", errno);
    FlexGPS_RxSioCnt = 0;
    FlexGPS_StoerGenCmd.cmd = 0;
    FlexGPS_X8092a74 = 0;
    if (pthread_attr_init(&mgrAttr) != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_AttrInitErr, errno, strerror(errno));
        return 1;
    }
    if (pthread_attr_setinheritsched(&mgrAttr, PTHREAD_INHERIT_SCHED) != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR on pthread_attr_setinheritsched errno=- %d - %s\n", errno,
                  strerror(errno));
        return 1;
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Creating Manager Thread with PTHREAD_INHERIT_SCHED\n");
    if (pthread_attr_setdetachstate(&mgrAttr, PTHREAD_CREATE_DETACHED) != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_DetachErr, errno, strerror(errno));
        return 1;
    }
    if (pthread_create(NULL, &mgrAttr, FlexGPS_Manager, NULL) != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_CreateErr, errno, strerror(errno));
        return 1;
    }
    if (pthread_attr_init(&rxAttr) != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_AttrInitErr, errno, strerror(errno));
        return 1;
    }
    if (pthread_attr_setinheritsched(&rxAttr, PTHREAD_INHERIT_SCHED) != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR on pthread_attr_setinheritsched errno=- %d - %s\n", errno,
                  strerror(errno));
        return 1;
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Creating Rx Thread with PTHREAD_INHERIT_SCHED\n");
    if (pthread_attr_setdetachstate(&rxAttr, PTHREAD_CREATE_DETACHED) != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_DetachErr, errno, strerror(errno));
        return 1;
    }
    if (pthread_create(NULL, &rxAttr, FlexGPS_RxTask, NULL) != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_CreateErr, errno, strerror(errno));
        return 1;
    }
    return 0;
}
