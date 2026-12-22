/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV20CInternalDriveWorker=0x094f7a14 _ZN20CInternalDriveWorkerC1EPv=0x083d03a0 _ZN15CHBWorkerThreadC2Ev=0x08c781e8 _ZN9CIODeviceC1Ev=0x0807ff34 _ZN19CDriveLoaderMessageC1ERK16CDriveLoaderInfoRKi=0x083cfc08 _ZN19CDriveLoaderMessageD1Ev=0x083cfc74 memset=0x0804b7cc memcmp=0x0804b44c memcpy=0x08049910 __get_errno_ptr=0x0804acc0 */
#include "CInternalDriveWorker.h"

extern "C" {
void *memset(void *data, int value, unsigned size);
void *memcpy(void *target, const void *source, unsigned size);
int memcmp(const void *a, const void *b, unsigned size);
int *__get_errno_ptr();
}

#define errno (*__get_errno_ptr())

enum {
    DCMD_HBDRV_GETLOADERINFO_QUEUED = 0xc10c0507,
    DEVICE_TIMEOUT = 1,
    ERRNO_AGAIN = 11,
    TRACE_LEVEL_INFO = 8,
    CLOSED_POLL_INTERVAL = 5000
};

enum { SLOT_COUNT = 10, LOADERINFO_EVENT_MISSED = 1 };

unsigned hbTickPeriod() __asm__("FUN_08084014");
int toMechanicalStatus(unsigned status) __asm__("FUN_083cfa00");
int toDiscStatus(unsigned status) __asm__("FUN_083cfa70");
int toDoorStatus(int status) __asm__("FUN_083cfa40");
int toSlotStatus(unsigned status) __asm__("FUN_083cfab0");
int toDiscType(unsigned type) __asm__("FUN_083cf998");
int toTemperatureInfo(int info) __asm__("FUN_083cfae4");
int toErrorCode(int code) __asm__("FUN_083cfb14");
const char *changeMaskName(int mask) __asm__("FUN_083cfb4c");
const char *mechanicalStatusName(const int &status) __asm__("FUN_08f70164");
const char *discStatusName(const int &status) __asm__("FUN_08f701d4");
const char *doorStatusName(const int &status) __asm__("FUN_08f70244");
const char *slotStatusName(int status) __asm__("FUN_08f706d4");
const char *discTypeName(int type) __asm__("FUN_08f70480");
const char *temperatureInfoName(const int &info) __asm__("FUN_08f70280");
const char *errorCodeName(const int &code) __asm__("FUN_08f702d8");

extern const CHBTraceInfo traceExecute __asm__("d_09cd9f78");
extern const CHBTraceInfo traceLife __asm__("d_09cd9f9c");
extern const char sMissedEvent[] __asm__("s_094f7ba8");
extern const char sLoaderInfo[] __asm__("s_094f7bc8");
extern const char sChangeMask[] __asm__("s_094f7be0");
extern const char sMechanicalStatus[] __asm__("s_094f7bf4");
extern const char sDiscStatus[] __asm__("s_094f7c0c");
extern const char sDoorStatus[] __asm__("s_094f7c20");
extern const char sSlotCount[] __asm__("s_094f7c34");
extern const char sCurrentSlot[] __asm__("s_094f7c50");
extern const char sSlotStatus[] __asm__("s_094f7c6c");
extern const char sDiscInfo[] __asm__("s_094f7c8c");
extern const char sTemperatureInfo[] __asm__("s_094f7c9c");
extern const char sTemperature[] __asm__("s_094f7cb4");
extern const char sErrorCode[] __asm__("s_094f7cc8");
extern const char sControlFailed[] __asm__("s_094f7cd8");

int CInternalDriveWorker::execute()
{
    CHBTrace trace(&traceExecute);
    unsigned timeout = m_timeout;
    if (!m_waitStatus)
        return CLOSED_POLL_INTERVAL;
    CDriveLoaderInfo info;
    memset(&info, 0, sizeof(info));
    info.m_mechanicalStatus = m_waitStatus;
    if (m_device.control(DCMD_HBDRV_GETLOADERINFO_QUEUED, &info, sizeof(info), 0, timeout)) {
        if (memcmp(&info, &m_info, sizeof(info))) {
            memcpy(&m_info, &info, sizeof(info));
            if (info.m_flags & LOADERINFO_EVENT_MISSED)
                trace.warning(sMissedEvent);
            if (trace.isEnabled(TRACE_LEVEL_INFO)) {
                trace.info(sLoaderInfo);
                trace.info(sChangeMask, changeMaskName(info.m_changeMask));
                trace.info(sMechanicalStatus, mechanicalStatusName(toMechanicalStatus(info.m_mechanicalStatus)));
                trace.info(sDiscStatus, discStatusName(toDiscStatus(info.m_discStatus)));
                trace.info(sDoorStatus, doorStatusName(toDoorStatus(info.m_doorStatus)));
                trace.info(sSlotCount, info.m_slotCount);
                trace.info(sCurrentSlot, info.m_currentSlot);
                for (int i = 0; i < SLOT_COUNT; i++)
                    trace.info(sSlotStatus, i, slotStatusName(toSlotStatus(info.m_slotStatus[i])));
                trace.info(sDiscInfo, discTypeName(toDiscType(info.m_discInfo.m_type)));
                trace.info(sTemperatureInfo, temperatureInfoName(toTemperatureInfo(info.m_temperatureInfo)));
                trace.info(sTemperature, info.m_temperature);
                trace.info(sErrorCode, errorCodeName(toErrorCode(info.m_errorCode)));
            }
            CDriveLoaderMessage message(info, DRIVELOADEREVENT_INFO);
            message.post();
        }
    } else {
        int result = m_device.error();
        int error = errno;
        int isFailed = result != DEVICE_TIMEOUT;
        int isFatal = error != ERRNO_AGAIN;
        if (isFailed & isFatal) {
            trace.error(sControlFailed, error);
            {
                CDriveLoaderMessage message(info, DRIVELOADEREVENT_ERROR);
                message.post();
            }
            closeDevice();
        }
    }
    return 0;
}

CInternalDriveWorker::CInternalDriveWorker(void *owner) : m_owner(owner)
{
    memset(&m_info, 0, sizeof(m_info));
    m_waitStatus = 0;
    m_timeout = hbTickPeriod() * 4 / 10;
    CHBTrace trace(&traceLife);
    if (m_timeout == 0 || m_timeout > 10000)
        m_timeout = 10000;
    if (m_timeout < 1000)
        m_timeout = 1000;
    if (!openDevice()) {
        CDriveLoaderMessage message(m_info, DRIVELOADEREVENT_ERROR);
        message.post();
    }
}
