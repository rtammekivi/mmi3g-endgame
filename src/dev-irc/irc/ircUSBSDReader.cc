/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN15CGIrcRingBufferI9E08044d6cE3addEPKS0_=0x08044fc0 _ZN8CGIrcLogI9E08044d6cE3addERKS0_=0x0804506c _ZN9E08044d6caSERKS_=0x080638b8 _ZN15CGIrcRingBufferI9E08044da4E3addEPKS0_=0x08045184 _ZN8CGIrcLogI9E08044da4E3addERKS0_=0x08045230 _ZN9E08044da4aSERKS_=0x080639c8 _ZN15E08044d6cFieldsC1Ev=0x08044d6c _ZN15E08044d6cFieldsD1Ev=0x08044d84 _ZN15E08044da4FieldsC1Ev=0x08044da4 _ZN15E08044da4FieldsD1Ev=0x08044dbc _ZN9CHBStringC1EPKc=0x08068150 _ZN9CHBStringD1Ev=0x08067e04 */
#include <devctl.h>
#include <errno.h>
#include <fcntl.h>
#include <sched.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/select.h>
#include <unistd.h>

extern const char ircSourceFile[] __asm__("s_0806f1fc");

#include "GIrcLogEntries.h"
#include "GIrcLogEntryFields.h"
#include "irc.h"

enum { STORAGE_NONE, STORAGE_USB, STORAGE_SD };

struct Storage {
    int type;
    int subType;
    int m_8;
    int vendorId;
    int deviceId;
    int m_20;
    int subClass;
    int protocol;
    int speed;
    char m_36[192];
    char mountedAs[140];
    int flags;
    int m_372;
};

#define DCMD_STORAGE_INFO __DIOTF(5, 3, Storage)

extern int launcherFd __asm__("d_080761bc");
extern int launcherPriority __asm__("d_080761b8");
extern int filterCount __asm__("d_080761b4");
extern int activeFilters __asm__("d_080761b0");
extern CHBString launcherDevice __asm__("d_080761ac");
extern int usbEnabled __asm__("d_08074bf0");
extern int sdEnabled __asm__("d_08074bec");
extern Storage storages[7] __asm__("d_08075764");

int sdSlot(int event) __asm__("FUN_08044cf0");
int sdSlot(int event)
{
    int slot = 0;
    switch (event) {
    case 441:
        slot = 1;
        break;
    case 442:
        slot = 2;
        break;
    case 443:
        slot = 3;
        break;
    case 444:
        slot = 4;
        break;
    case 445:
        slot = 5;
        break;
    case 446:
        slot = 6;
        break;
    case 447:
        slot = 7;
        break;
    case 448:
        slot = 8;
        break;
    case 449:
        slot = 9;
        break;
    case 450:
        slot = 10;
        break;
    case 451:
        slot = 11;
        break;
    }
    return slot;
}

int usbClass(int subType) __asm__("FUN_08044d4c");
int usbClass(int subType)
{
    switch (subType) {
    case 1:
        return 8;
    case 2:
        return 9;
    }
    return 0;
}

int initUsbSdReader(CGIrcConfig *config) __asm__("FUN_08044ddc");
int initUsbSdReader(CGIrcConfig *config)
{
    if (ircTraceLevel > 8)
        ircTrace("entry of: initUSBSDReader\n");
    if (config) {
        launcherPriority = config->priority();
        filterCount = config->value("FilterCount", 0);
        CHBString name;
        CHBString filter;
        if (ircTraceLevel > 8)
            ircTrace("initUSBSDReader: %d filters\n", filterCount);
        activeFilters = 0;
        for (int i = 0; i < filterCount; i++) {
            name.format("Filter%d", i);
            filter = config->value(name, CHBString(""));
            if (stricmp(filter.c_str(), "USB") == 0) {
                usbEnabled = 1;
                activeFilters++;
                if (ircTraceLevel > 8)
                    ircTrace("initUSBSDReader found USB filter\n");
            } else if (stricmp(filter.c_str(), "SD") == 0) {
                sdEnabled = 1;
                activeFilters++;
                if (ircTraceLevel > 8)
                    ircTrace("initUSBSDReader found SD filter\n");
            } else
                ircError("error reading filter: %s", filter.c_str());
        }
        if (activeFilters > 0) {
            launcherDevice = config->value("Automounter", CHBString("/dev/medialauncher"));
            return 1;
        }
    }
    return 0;
}

template int CGIrcRingBuffer<E08044d6c>::add(const E08044d6c *e);
template int CGIrcLog<E08044d6c>::add(const E08044d6c &e);

void logUsb(int added, int index, Storage storage) __asm__("FUN_080450a8");
void logUsb(int added, int index, Storage storage)
{
    E08044d6cFields e;
    CGIrcLog<E08044d6c> *log = (CGIrcLog<E08044d6c> *)ircLogByType(1046);
    e.m_time = ircSlogTime();
    e.m_source = ircSource;
    if (added) {
        e.m_12 = storage.vendorId;
        e.m_16 = storage.deviceId;
        e.m_20 = usbClass(storage.subType);
        e.m_21 = storage.subClass;
        e.m_22 = storage.protocol;
        e.m_23 = storage.speed;
    } else {
        e.m_20 = 0;
        e.m_12 = storages[index].vendorId;
        e.m_16 = storages[index].deviceId;
        e.m_21 = storages[index].subClass;
        e.m_22 = storages[index].protocol;
        e.m_23 = storages[index].speed;
    }
    if (log)
        log->add((const E08044d6c &)e);
}

template int CGIrcRingBuffer<E08044da4>::add(const E08044da4 *e);
template int CGIrcLog<E08044da4>::add(const E08044da4 &e);

void logSd(int added, int index, Storage storage) __asm__("FUN_0804526c");
void logSd(int added, int index, Storage storage)
{
    char digit[2];
    CGIrcLog<E08044da4> *log = (CGIrcLog<E08044da4> *)ircLogByType(1047);
    E08044da4Fields e;
    e.m_time = ircSlogTime();
    e.m_source = ircSource;
    if (added) {
        e.m_12 = storage.vendorId;
        e.m_16 = sdSlot(storage.subType);
        digit[0] = storage.mountedAs[11];
        digit[1] = 0;
        int unit = atoi(digit) & 15;
        e.m_17 = unit | 16;
        if (storage.flags & 1)
            e.m_17 = unit | 48;
    } else {
        e.m_12 = storages[index].vendorId;
        e.m_16 = sdSlot(storages[index].subType);
        digit[0] = storages[index].mountedAs[11];
        digit[1] = 0;
        e.m_17 = atoi(digit) & 15;
    }
    if (log)
        log->add((const E08044da4 &)e);
}

void removeStorage(Storage storage) __asm__("FUN_0804537c");
void removeStorage(Storage storage)
{
    int found = 0;
    for (int i = 0; !found && i < 7; i++) {
        if (strcmp(storages[i].mountedAs, storage.mountedAs) == 0) {
            found = 1;
            if (ircTraceLevel > 8)
                ircTrace("found matching storage at position %d\n", i);
            switch (storages[i].type) {
            case STORAGE_USB:
                logUsb(0, i, storage);
                break;
            case STORAGE_SD:
                logSd(0, i, storage);
                break;
            }
            memset(&storages[i], 0, sizeof(Storage));
        } else if (ircTraceLevel > 8)
            ircTrace("position %d doesn't match\n", i);
    }
}

void addStorage(Storage storage) __asm__("FUN_08045488");
void addStorage(Storage storage)
{
    int stored = 0;
    if (ircTraceLevel > 7)
        ircTrace("type %d vid %#X did %#X subclass %#X protocol %#x speed %#X sub_type.c %#X  sub_type.u %#X  reserved %#x mounted_as %s",
                 storage.type, storage.vendorId, storage.deviceId, storage.subClass, storage.protocol, storage.speed,
                 storage.subType, storage.subType, storage.flags, storage.mountedAs);
    for (int i = 0; !stored && i < 7; i++) {
        if (storages[i].flags == 0) {
            storages[i] = storage;
            storages[i].flags = 1;
            stored = 1;
            if (ircTraceLevel > 7)
                ircTrace("found empty storage at position %d\n", i);
            switch (storage.type) {
            case STORAGE_USB:
                logUsb(1, i, storage);
                break;
            case STORAGE_SD:
                logSd(1, i, storage);
                break;
            default:
                ircError("unknown entry.type %d\n", storage.type);
            }
        } else if (ircTraceLevel > 7)
            ircTrace("position %d occupied with value %d\n", i, storages[i].flags);
    }
}

int readLauncher() __asm__("FUN_080455d8");
int readLauncher()
{
    fd_set readable;
    char buffer[200];
    char message[50];
    Storage storage;
    int usbQueries[] = {8, 23, 9, 24, 666};
    int sdQueries[] = {441, 6664};
    int i;
    memset(storages, 0, sizeof(storages));
    if (usbEnabled) {
        if (ircTraceLevel > 8)
            ircTrace("querrying USB\n");
        for (i = 0; i < sizeof(usbQueries) / sizeof(usbQueries[0]); i++) {
            itoa(usbQueries[i], message, 10);
            write(launcherFd, message, strlen(message) + 1);
        }
    }
    if (sdEnabled) {
        if (ircTraceLevel > 8)
            ircTrace("querrying SD\n");
        for (i = 0; i < sizeof(sdQueries) / sizeof(sdQueries[0]); i++) {
            itoa(sdQueries[i], message, 10);
            write(launcherFd, message, strlen(message) + 1);
        }
    }
    FD_ZERO(&readable);
    FD_SET(launcherFd, &readable);
    for (;;) {
        switch (select(launcherFd + 1, &readable, 0, 0, 0)) {
        case -1:
            ircError("Error: %s \n ", strerror(errno));
            break;
        case 0:
            break;
        default:
            if (FD_ISSET(launcherFd, &readable)) {
                int received;
                while ((received = read(launcherFd, buffer, sizeof(buffer))) != 0) {
                    if (received == -1) {
                        ircError("Error: -1 bytes recd from vdev-medialauncher\n");
                        break;
                    }
                    if (ircTraceLevel > 8)
                        ircTrace("MediaLauncher: [%d bytes]:\t%s\n", received, buffer);
                    for (i = 0; (i < sizeof(buffer) && i < received) != 0 && buffer[i]; i++) {
                        int length = 0;
                        while (i < sizeof(buffer) && buffer[i] != '\n' &&
                               (buffer[i] && length < sizeof(message) - 1) != 0)
                            message[length++] = buffer[i++];
                        message[length] = 0;
                        if (ircTraceLevel > 8)
                            ircTrace("seperated message %s\n", message);
                        if (message[12] != 'I') {
                            switch (message[0]) {
                            case 'A': {
                                strncpy(storage.mountedAs, message + 12, 38);
                                if (ircTraceLevel > 7)
                                    ircTrace("Add message\n");
                                int error = devctl(launcherFd, DCMD_STORAGE_INFO, &storage, sizeof(storage), 0);
                                if (error != 0)
                                    ircError("devctl failed returned: %d\n", error);
                                else {
                                    strncpy(storage.mountedAs, message + 12, 38);
                                    addStorage(storage);
                                }
                                break;
                            }
                            case 'R':
                                if (ircTraceLevel > 7)
                                    ircTrace("Remove message\n");
                                strncpy(storage.mountedAs, message + 12, 38);
                                removeStorage(storage);
                                break;
                            default:
                                ircError("unknown message %s\n", message);
                            }
                        }
                        memset(message, 0, sizeof(message));
                    }
                    memset(buffer, 0, sizeof(buffer));
                }
            }
        }
    }
}

int runUsbSdReader(void *) __asm__("FUN_080459bc");
int runUsbSdReader(void *)
{
    if (activeFilters > 0) {
        do {
            launcherFd = open(launcherDevice.c_str(), O_RDWR);
            if (launcherFd == -1) {
                if (ircTraceLevel > 8)
                    ircTrace("waiting 1 sec for medialauncher\n");
                sleep(1);
            }
        } while (launcherFd == -1);
        if (launcherPriority > 0) {
            struct sched_param param;
            if (sched_getparam(0, &param) == 0) {
                param.sched_priority = launcherPriority;
                sched_setparam(0, &param);
            }
        }
        if (ircTraceLevel > 8)
            ircTrace("runUSBSDReader\n");
        do
            readLauncher();
        while (ircRunning());
    }
    return 0;
}

int ircStartUsbSdReader(CGIrcConfig *config, int thread)
{
    if (ircTraceLevel > 8)
        ircTrace("startUSBSDReader configptr.: %p startthread: %d \n", config, thread);
    if (config && initUsbSdReader(config)) {
        if (thread) {
            if (ircTraceLevel > 8)
                ircTrace("startUSBSDReader start thread\n");
            ircStartThread(runUsbSdReader, 0, config);
        } else
            runUsbSdReader(0);
        return 1;
    }
    return 0;
}
