/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV17CHBJobDriveUpdate=0x099499f0 _ZN14CHBSWDLJobBaseC2EP17CHBSWDLDataObject=0x08f9e148 _ZN17CHBJobDriveUpdateC1EP17CHBSWDLDataObject=0x08fa03b0 _ZN17CGSwdlIODeviceQNXC1ERK9CHBString=0x08fa0f0c _ZN17CGSwdlIODeviceQNXD1Ev=0x08fa0f88 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBJobDriveUpdate.h"
#include "CHBSWDLDebugLog.h"
#include "CHBTrace.h"

#define errno (*__get_errno_ptr())

struct stat {
    long long st_ino;
    int st_size;
    int m_12[15];
};

int hbStat(const char *path, struct stat *status) __asm__("FUN_086e9a9c");
void *hbMemset(void *destination, int value, unsigned size) __asm__("FUN_0804b7cc");
void traceDump(CHBTrace *trace, const void *data, int size) __asm__("FUN_08079834");

extern const CHBString jobName __asm__("d_09d77a4c");
extern unsigned char lastPercentage __asm__("d_09a5c8d8");
extern int remainingCount __asm__("d_09a5c8dc");
extern const CHBTraceInfo traceInterpreter __asm__("d_09d77a50");
extern const CHBTraceInfo traceCloseDoor __asm__("d_09d77a5c");
extern const CHBTraceInfo traceSendFile __asm__("d_09d77a68");
extern const CHBTraceInfo traceResetDrive __asm__("d_09d77a74");
extern const CHBTraceInfo traceExecute __asm__("d_09d77a80");
extern const CHBTraceInfo traceInit __asm__("d_09d77a8c");
extern const CHBTraceInfo traceConstructor __asm__("d_09d77aa4");
extern const char updateDevice[] __asm__("s_09949a0c");
extern const char fileName[] __asm__("s_09949a1c");
extern const char msgConstructor[] __asm__("s_09949a2c");
extern const char msgInit[] __asm__("s_09949a4c");
extern const char msgCannotOpen[] __asm__("s_09949a74");
extern const char commandDevice[] __asm__("s_09949aa4");
extern const char msgReset[] __asm__("s_09949ab4");
extern const char commandReset[] __asm__("s_09949ae4");
extern const char msgWriteCommand[] __asm__("s_09949aec");
extern const char msgResetFailed[] __asm__("s_09949b00");
extern const char msgResetOpenFailed[] __asm__("s_09949b1c");
extern const char msgResetMaxRetries[] __asm__("s_09949b44");
extern const char msgSendFile[] __asm__("s_09949b7c");
extern const char msgSendFileFailed[] __asm__("s_09949bb8");
extern const char msgFileMissing[] __asm__("s_09949bec");
extern const char msgCloseDoor[] __asm__("s_09949c00");
extern const char commandLoad[] __asm__("s_09949c34");
extern const char msgCloseDoorFailed[] __asm__("s_09949c3c");
extern const char msgInterpreter[] __asm__("s_09949c60");
extern const char msgStatus[] __asm__("s_09949c94");
extern const char msgUpdateRunning[] __asm__("s_09949ca8");
extern const char msgProgressStuck[] __asm__("s_09949ce0");
extern const char msgReady[] __asm__("s_09949d14");
extern const char msgFinished[] __asm__("s_09949d44");
extern const char msgFatal[] __asm__("s_09949d68");
extern const char msgProgressError[] __asm__("s_09949db0");
extern const char msgSameVersion[] __asm__("s_09949dd4");
extern const char msgIllegalStatus[] __asm__("s_09949dfc");
extern const char msgReadFailed[] __asm__("s_09949e20");
extern const char msgReadReturned[] __asm__("s_09949e54");

enum {
    CategoryUpdateRunning = 0,
    CategoryNoError = 1,
    CategoryRecoverableErrorReset = 216,
    CategoryFatal = 235,
    CategoryRecoverableError = 236,
    DetailDoorOpen = 243,
    DetailSameVersion = 249
};

enum {
    ErrorProtocol = 0x1000,
    ErrorOpen = 0x3000,
    ErrorFileMissing = 0x3200
};

enum { MaxCommandRetries = 9, MaxOpenRetries = 10 };

inline bool fileStatus(const CHBString &file, struct stat *status)
{
    return hbStat(file.c_str(), status) == 0;
}

CHBJobDriveUpdate::CHBJobDriveUpdate(CHBSWDLDataObject *dataObject)
    : CHBSWDLJobBase(dataObject)
    , m_fileSize(0)
    , m_driver(CHBString(updateDevice))
    , m_updateStarted(0)
    , m_openRetries(0)
{
    CHBTrace trace(&traceConstructor);
    setInitialProgress(100);
    if (!m_dataObject)
        hbAssertFailed(74, fileName);
    trace.info(msgConstructor, jobName.c_str(), m_dataObject->image().c_str());
}

int CHBJobDriveUpdate::init()
{
    CHBTrace trace(&traceInit);
    hbMemset(m_readBuffer, 0, sizeof(m_readBuffer));
    if (!m_driver.isOpen()) {
        setInitialProgress(100);
        trace.info(msgInit, jobName.c_str());
        m_driver.open(3);
        hbSleep(50);
        if (m_driver.isOpen())
            return 1;
        m_openRetries++;
        trace.error(msgCannotOpen, m_openRetries, MaxOpenRetries);
        if (m_openRetries > MaxOpenRetries)
            finish(ErrorOpen);
        return 0;
    }
    return 1;
}

void CHBJobDriveUpdate::resetDrive()
{
    CHBTrace trace(&traceResetDrive);
    unsigned char retries = 0;
    CHBString name(commandDevice);
    CGSwdlIODeviceQNX device(name);
    device.open(2);
    trace.info(msgReset, jobName.c_str());
    hbSleep(50);
    if (device.isOpen()) {
        CHBString command(commandReset);
        trace.info(msgWriteCommand, command.c_str());
        while (retries <= MaxCommandRetries && device.write(command.c_str(), command.length(), 5000) == -1) {
            hbSleep(100);
            trace.error(msgResetFailed, device.lastError(), errno);
            retries++;
        }
        device.close();
    } else {
        trace.error(msgResetOpenFailed, name.c_str(), device.lastError(), errno);
    }
    if (retries > MaxCommandRetries)
        trace.error(msgResetMaxRetries, name.c_str(), device.lastError(), errno);
}

void CHBJobDriveUpdate::sendFile()
{
    CHBTrace trace(&traceSendFile);
    CHBString file;
    if (m_dataObject)
        file = m_dataObject->image();
    struct stat status;
    if (fileStatus(file, &status)) {
        m_fileSize = status.st_size;
        int size = file.length() + 1;
        int written = m_driver.write(file.c_str(), size, 2000);
        trace.info(msgSendFile, file.c_str(), size);
        if (size != written) {
            trace.error(msgSendFileFailed, file.c_str(), size, written);
            finish(ErrorProtocol);
        }
    } else {
        trace.error(msgFileMissing, file.c_str());
        finish(ErrorFileMissing);
    }
}

void CHBJobDriveUpdate::closeDoor()
{
    CHBTrace trace(&traceCloseDoor);
    CHBString name(commandDevice);
    CGSwdlIODeviceQNX device(name);
    device.open(2);
    trace.info(msgCloseDoor, jobName.c_str());
    hbSleep(100);
    if (device.isOpen()) {
        unsigned char retries = 0;
        CHBString command(commandLoad);
        trace.info(msgWriteCommand, command.c_str());
        while (retries <= MaxCommandRetries && device.write(command.c_str(), command.length(), 5000) == -1) {
            hbSleep(100);
            trace.warning(msgCloseDoorFailed, device.lastError(), errno);
            retries++;
        }
        device.close();
    }
}

void CHBJobDriveUpdate::interpreter()
{
    CHBTrace trace(&traceInterpreter);
    int delta;
    unsigned char status = m_readBuffer[1];
    trace.info(msgInterpreter, jobName.c_str(), m_readBuffer[0], m_readBuffer[0], status, status,
        m_readBuffer[2], m_readBuffer[2]);
    trace.info(msgStatus, status, status);
    switch (status) {
    case CategoryUpdateRunning: {
        unsigned char percentage = m_readBuffer[0];
        delta = percentage - lastPercentage;
        lastPercentage = percentage;
        progress(delta);
        trace.info(msgUpdateRunning, percentage, delta);
        if (lastPercentage == 99) {
            remainingCount++;
            if (remainingCount == 100) {
                trace.info(msgProgressStuck);
                delta = 100 - lastPercentage;
                lastPercentage = 100;
                progress(delta);
                resetDrive();
                finish(0);
            }
        }
        break;
    }
    case CategoryNoError:
        if (!m_updateStarted) {
            trace.info(msgReady);
            m_updateStarted = 1;
            remainingCount = 0;
            lastPercentage = 0;
            sendFile();
        } else {
            trace.info(msgFinished);
            delta = 100 - lastPercentage;
            lastPercentage = 100;
            progress(delta);
            resetDrive();
            finish(0);
        }
        break;
    case CategoryRecoverableError:
        if (m_readBuffer[0] == DetailDoorOpen)
            closeDoor();
        break;
    case CategoryRecoverableErrorReset:
    case CategoryFatal:
        trace.warning(msgFatal, m_readBuffer[2]);
        if (m_readBuffer[0] != DetailSameVersion) {
            trace.error(msgProgressError, (signed char)m_readBuffer[0], m_readBuffer[0], m_readBuffer[1]);
            finish(m_readBuffer[0]);
        } else {
            trace.info(msgSameVersion);
            delta = 100 - lastPercentage;
            lastPercentage = 100;
            progress(delta);
            resetDrive();
            finish(0);
        }
        break;
    default:
        trace.error(msgIllegalStatus);
        finish(ErrorProtocol);
        break;
    }
}

void CHBJobDriveUpdate::execute()
{
    CHBTrace trace(&traceExecute);
    if (init()) {
        hbSleep(200);
        int count = m_driver.read(m_readBuffer, sizeof(m_readBuffer), 2000);
        if (count > 0) {
            traceDump(&trace, m_readBuffer, count);
            interpreter();
        } else if (count == -1) {
            trace.error(msgReadFailed);
            m_driver.close();
        } else {
            trace.info(msgReadReturned, count);
        }
    }
}
