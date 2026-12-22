/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc */
#include "tmcDriver.h"
#include "tmcSystem.h"
#include "tmcTrace.h"

extern "C" void *memset(void *to, int value, unsigned size);

extern const char textEmpty[] __asm__("s_0942f12c");
extern const char textNoName[] __asm__("s_0942f130");
extern const char textNotAvailable[] __asm__("s_0942f134");
extern const char textNotConfigured[] __asm__("s_0942f160");
extern const char textOverflow[] __asm__("s_0942f18c");
extern const char textInstalled[] __asm__("s_0942f1c8");
extern const char textRds[] __asm__("s_0942f1f0");
extern const char textSirius[] __asm__("s_0942f1fc");
extern const char textInitFailed[] __asm__("s_0942f208");
extern const char textIn[] __asm__("s_0942f23c");
extern const char textActive[] __asm__("s_0942f240");
extern const char textDataError[] __asm__("s_0942f268");
extern const char textDataOverflow[] __asm__("s_0942f298");
extern const char textPowerDown[] __asm__("s_0942f2cc");
extern const char textNotShutDown[] __asm__("s_0942f2fc");
extern const char textAvailableFailed[] __asm__("s_0942f338");
extern const char textReceivingFailed[] __asm__("s_0942f360");

CTmcDriver *tmcCreateRdsDriver(int queueSize) __asm__("FUN_0826acac");
CTmcDriver *tmcCreateSiriusDriver(int queueSize) __asm__("FUN_08269150");
void tmcInitMessages(int restarted) __asm__("FUN_0825f7c8");
void tmcFlushMessages() __asm__("FUN_0825f9a0");

int tmcDriverCapabilities(int level)
{
    int capabilities = 0;
    for (unsigned i = 0; i < tmcGetDriverCount(); i++) {
        if (tmcDriverIsActive(i) && (level <= 0 || tmcDriverIsAvailable(i)) && (level <= 1 || tmcDriverIsReceiving(i))) {
            CTmcDriver *driver = tmcGetDriver(i);
            if (driver)
                capabilities |= driver->capabilities();
        }
    }
    return capabilities;
}

void tmcInstallDriver(const char *name, CTmcDriver *driver)
{
    if (!driver) {
        navTrace(&tmcInfo, textNotAvailable, tmcDriverCount, name ? name : textNoName);
        return;
    }
    if (driver->control(CTmcDriver::Configured, 0) <= 0) {
        navTrace(&tmcInfo, textNotConfigured, tmcDriverCount, driver->name());
        return;
    }
    if (tmcDriverCount > 7) {
        navTrace(&tmcProblem, textOverflow, tmcDriverCount, driver->name());
        return;
    }
    navTrace(&tmcInfo, textInstalled, tmcDriverCount, driver->name());
    tmcDrivers[tmcDriverCount++] = driver;
}

void tmcInstallDrivers()
{
    int queueSize = tmcConfig->m_queueSize ? tmcConfig->m_queueSize : -1;
    tmcDriverCount = 0;
    tmcInstallDriver(textRds, tmcCreateRdsDriver(queueSize));
    tmcInstallDriver(textSirius, tmcCreateSiriusDriver(queueSize));
    tmcDriverState = 0;
}

int tmcInitDrivers(int restarted)
{
    if (tmcDriverState < 0)
        tmcInstallDrivers();
    tmcDriverState = 0;
    memset(tmcDriverActive, 0, sizeof(tmcDriverActive));
    tmcInitMessages(restarted);
    int error = 0;
    int active = 0;
    for (unsigned i = 0; i < tmcDriverCount; i++) {
        CTmcDriver *driver = tmcDrivers[i];
        if (driver) {
            int result = driver->init(restarted);
            if (result < 0) {
                navTrace(&tmcError, textInitFailed, i, tmcDriverName(i), result);
                error = result;
            } else {
                navTrace(&tmcInfo, textActive, i, tmcDriverName(i), !result ? textIn : textEmpty);
                if (result > 0) {
                    tmcDriverActive[i] = 1;
                    active++;
                }
            }
        }
    }
    if (error < 0)
        return error;
    tmcDriverState = 1;
    return active;
}

int tmcDriverDataSize()
{
    int size = 0;
    if (tmcDriverState < 0) {
        tmcInitTrace(0);
        tmcInstallDrivers();
    }
    for (unsigned i = 0; i < tmcDriverCount; i++) {
        CTmcDriver *driver = tmcDrivers[i];
        if (driver) {
            int result = driver->control(CTmcDriver::DataSize, 0);
            if (result > 0)
                size += tmcAlign(result);
            else if (result < 0)
                navTrace(&tmcError, textDataError, i, tmcDriverName(i), result);
        }
    }
    return size;
}

int tmcInitDriverData(char *base, unsigned offset, unsigned size, int restarted, int fresh, unsigned *used)
{
    STmcDriverData data;
    unsigned start = offset;
    data.m_base = base;
    data.m_fresh = fresh;
    data.m_size = size;
    if (used)
        *used = 0;
    for (unsigned i = 0; i < tmcDriverCount; i++) {
        CTmcDriver *driver = tmcDrivers[i];
        if (driver) {
            if (offset > size) {
                navTrace(&tmcError, textDataOverflow, i, tmcDriverName(i), offset, size);
                return -1;
            }
            data.m_offset = offset;
            int result = driver->control(CTmcDriver::DataSize, &data);
            if (result > 0)
                offset += tmcAlign(result);
        }
    }
    if (used)
        *used = offset - start;
    return 0;
}

int tmcDriversWork(int events)
{
    int result = 0;
    if (tmcDriverState > 0) {
        for (unsigned i = 0; i < tmcDriverCount; i++) {
            CTmcDriver *driver = tmcDrivers[i];
            if (driver && tmcDriverActive[i])
                result |= driver->work(events | result);
        }
    }
    tmcFlushMessages();
    return result;
}

void tmcDriversPowerDown()
{
    if (tmcDriverState <= 0)
        return;
    unsigned i = 0;
    int start = navTime();
    char running[8];
    memset(running, 0, sizeof(running));
    for (; i < tmcDriverCount; i++) {
        running[i] = 0;
        if (tmcDrivers[i] && tmcDriverActive[i])
            running[i] = 1;
    }
    int pending;
    int elapsed;
    for (;;) {
        pending = 0;
        for (i = 0; i < tmcDriverCount; i++) {
            if (running[i]) {
                if (tmcDrivers[i]->powerDown(1)) {
                    running[i] = 0;
                    navTrace(&tmcInfo, textPowerDown, i, tmcDriverName(i));
                } else {
                    pending++;
                }
            }
        }
        if (!pending)
            break;
        elapsed = navTime() - start;
        if (elapsed > 500)
            break;
        tmcWaitEvent(10);
    }
    if (pending) {
        for (i = 0; i < tmcDriverCount; i++) {
            if (running[i])
                navTrace(&tmcWarning, textNotShutDown, i, tmcDriverName(i), elapsed);
        }
    }
    tmcDriverState = 0;
}

int tmcDriverIsActive(unsigned driver)
{
    if (tmcDriverState <= 0)
        return 0;
    if (driver >= tmcDriverCount)
        return 0;
    if (!tmcDriverActive[driver])
        return 0;
    return 1;
}

int tmcDriverIsAvailable(unsigned driver)
{
    if (tmcDriverState <= 0)
        return 0;
    if (driver >= tmcDriverCount)
        return 0;
    CTmcDriver *instance = tmcDrivers[driver];
    if (!instance)
        return 0;
    int result = instance->control(CTmcDriver::Available, 0);
    if (result < 0) {
        navTrace(&tmcWarning, textAvailableFailed, driver, result);
        return 1;
    }
    return result > 0;
}

int tmcDriverIsReceiving(unsigned driver)
{
    if (tmcDriverState <= 0)
        return 0;
    if (driver >= tmcDriverCount)
        return 0;
    CTmcDriver *instance = tmcDrivers[driver];
    if (!instance)
        return 0;
    int result = instance->control(CTmcDriver::Receiving, 0);
    if (result < 0) {
        navTrace(&tmcWarning, textReceivingFailed, driver, result);
        return 1;
    }
    return result != 1;
}

int tmcDriverIsUsable(unsigned driver)
{
    if (driver >= tmcDriverCount)
        return 0;
    if (!tmcDriverActive[driver])
        return 0;
    if (!tmcDrivers[driver])
        return 0;
    return tmcDriverIsAvailable(driver) > 0;
}
