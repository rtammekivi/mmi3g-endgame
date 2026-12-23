/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN15CGIrcRingBufferI9E080445ccE3addEPKS0_=0x08044740 _ZN8CGIrcLogI9E080445ccE3addERKS0_=0x080447e8 _ZN9E080445ccaSERKS_=0x080651e4 _ZN15E080445ccFieldsC1Ev=0x080445cc _ZN15E080445ccFieldsD1Ev=0x080445e4 _ZN9CHBStringC1EPKc=0x08068150 _ZN9CHBStringD1Ev=0x08067e04 */
#include <devctl.h>
#include <errno.h>
#include <fcntl.h>
#include <sched.h>
#include <string.h>
#include <unistd.h>

extern const char ircSourceFile[] __asm__("s_0806ef50");

#include "GIrcLogEntries.h"
#include "GIrcLogEntryFields.h"
#include "irc.h"

struct DriveInfo {
    char m_0[196];
    char vendorId[158];
    char productId[26];
};

struct LoaderInfo {
    int handle;
    int discState;
    char m_8[48];
    int loaderState;
    char m_60[188];
    int powerState;
    int temperature;
    int errorCode;
    unsigned int changes;
    int m_264;
};

enum { DISC_CHANGED = 2, LOADER_CHANGED = 4, POWER_CHANGED = 5, ERROR_CHANGED = 6 };

static inline int hasChanged(const LoaderInfo &loader, int bit)
{
    return loader.changes >> bit & 1;
}

#define DCMD_DRIVE_INFO __DIOF(5, 8, DriveInfo)
#define DCMD_CREATE_NOTIFICATION __DIOTF(5, 9, int)
#define DCMD_LOADER_INFO __DIOTF(5, 7, LoaderInfo)

extern int driveFd __asm__("d_08075760");
extern int drivePriority __asm__("d_0807575c");
extern int driveBufferHandle __asm__("d_08075758");
extern int driveNumEntries __asm__("d_08075754");
extern CHBString driveHandler __asm__("d_08075750");
extern CGIrcLog<E080445cc> *driveLog __asm__("d_08074be8");
extern int driveIsDvd __asm__("d_08074be4");

int initDriveReader(CGIrcConfig *config) __asm__("FUN_08044604");
int initDriveReader(CGIrcConfig *config)
{
    if (ircTraceLevel > 7)
        ircTrace("entry of: initDRIVEReader\n");
    if (config) {
        drivePriority = config->priority();
        driveBufferHandle = config->value("BufferHandle", 1);
        driveNumEntries = config->value("NumEntries", 10);
        driveHandler = config->value("HANDLER", CHBString(""));
        if (ircTraceLevel > 7)
            ircTrace("BufferHandle %d, NumEntries %d, HANDLER %s\n", driveBufferHandle, driveNumEntries,
                     driveHandler.c_str());
        driveLog = (CGIrcLog<E080445cc> *)ircLogByType(0x419);
        if (!driveLog) {
            if (ircTraceLevel > 0)
                ircError("DRIVEReader: no log file for Drive configured\n");
            return 0;
        }
        if (driveHandler != CHBString(""))
            return 1;
    }
    return 0;
}

template int CGIrcRingBuffer<E080445cc>::add(const E080445cc *e);
template int CGIrcLog<E080445cc>::add(const E080445cc &e);

int readDrive() __asm__("FUN_08044824");
int readDrive()
{
    int none = 0;
    int reported = none;
    int handle = driveNumEntries;
    LoaderInfo loader;
    DriveInfo drive;
    int status = devctl(driveFd, DCMD_DRIVE_INFO, &drive, sizeof(drive), 0);
    if (status == 0) {
        if (ircTraceLevel > 7)
            ircTrace("received driveinfo: vendor_id %s, product_id %s\n", drive.vendorId, drive.productId);
        if (memcmp(drive.productId, "DVD", 3) == 0)
            driveIsDvd = 1;
    }
    status = devctl(driveFd, DCMD_CREATE_NOTIFICATION, &handle, sizeof(handle), 0);
    if (status == 0) {
        if (ircTraceLevel > 7)
            ircTrace("notification buffer created handle: %d\n", handle);
        int notification = handle;
        E080445ccFields e;
        for (;;) {
            memset(&loader, 0, sizeof(loader));
            loader.handle = notification;
            e.m_10 = none;
            e.m_11 = none;
            e.m_12 = none;
            e.m_13 = none;
            e.m_20 = none;
            e.m_16 = none;
            e.m_24 = none;
            e.m_28 = none;
            int error = devctl(driveFd, DCMD_LOADER_INFO, &loader, sizeof(loader), 0);
            if (error == 0) {
                if (ircTraceLevel > 7)
                    ircTrace("received loaderinfo: \n");
                reported = 0;
                if (hasChanged(loader, LOADER_CHANGED) && loader.loaderState == 3)
                    e.m_20 = -1;
                if (hasChanged(loader, POWER_CHANGED) && loader.powerState == 2)
                    e.m_20 = -2;
                if (hasChanged(loader, ERROR_CHANGED) && loader.errorCode > 1)
                    e.m_20 = loader.errorCode;
                if (hasChanged(loader, DISC_CHANGED) && loader.discState == 6)
                    e.m_20 = -3;
                if (e.m_20) {
                    e.m_10 = driveIsDvd;
                    e.m_16 = loader.temperature;
                    e.m_11 = loader.powerState;
                    e.m_time = ircSlogTime();
                    e.m_source = ircSource;
                    if (ircTraceLevel > 7)
                        ircTrace("driveentry.errorcode: %d, temp: %d, ticks: %d, timerid: %d\n", e.m_20, e.m_16,
                                 e.m_time, e.m_source);
                    driveLog->add((const E080445cc &)e);
                }
            } else {
                ircError("error in devctl errno=%d errCode=%d\n", errno, error);
                if (!reported) {
                    e.m_time = ircSlogTime();
                    e.m_source = ircSource;
                    e.m_20 = -4;
                    driveLog->add((const E080445cc &)e);
                    reported = 1;
                }
                sleep(1);
            }
        }
    }
    ircError("could not create notification buffer with errno=%d ioResult %d\n", errno, status);
    sleep(1);
    return 0;
}

int runDriveReader(void *) __asm__("FUN_08044b04");
int runDriveReader(void *)
{
    do {
        driveFd = open(driveHandler.c_str(), O_RDWR);
        if (driveFd == -1) {
            if (ircTraceLevel > 7)
                ircTrace("waiting 1 sec for drive handler\n");
            sleep(1);
        } else if (ircTraceLevel > 7)
            ircTrace("opened fd %d\n", driveFd);
    } while (driveFd == -1);
    if (drivePriority > 0) {
        struct sched_param param;
        if (sched_getparam(0, &param) == 0) {
            param.sched_priority = drivePriority;
            sched_setparam(0, &param);
        }
    }
    if (ircTraceLevel > 7)
        ircTrace("runDRIVEReader\n");
    do
        readDrive();
    while (ircRunning());
}

int ircStartDriveReader(CGIrcConfig *config, int thread)
{
    if (ircTraceLevel > 7)
        ircTrace("startDRIVEReader configptr.: %p startthread: %d \n", config, thread);
    if (config && initDriveReader(config)) {
        if (thread) {
            if (ircTraceLevel > 7)
                ircTrace("startDRIVEReader start thread\n");
            ircStartThread(runDriveReader, 0, config);
        } else
            runDriveReader(0);
        return 1;
    }
    return 0;
}
