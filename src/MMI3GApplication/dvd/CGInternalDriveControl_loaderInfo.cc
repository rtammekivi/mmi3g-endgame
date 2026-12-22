/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN22CGInternalDriveControl12processEventERK20CGInternalDriveEvent=0x083cf758 _ZN22CGInternalDriveControl17requestLoaderInfoEv=0x083cf4ec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZThn108_N22CGInternalDriveControl12processEventERK20CGInternalDriveEvent=0x083cf74c */
#include "CGInternalDriveControl.h"

extern const char s_eventMask[] __asm__("s_094f7568");
extern const char s_missed[] __asm__("s_094f7578");
extern const char s_gotLoader[] __asm__("s_094f7598");
extern const char s_gotDisc[] __asm__("s_094f75a8");
extern const char s_gotDiagnostic[] __asm__("s_094f75b8");
extern const char s_loader[] __asm__("s_094f75cc");
extern const char s_loaderInfo[] __asm__("s_094f75f8");
extern const char s_changeMask[] __asm__("s_094f7610");
extern const char s_mechanicalStatus[] __asm__("s_094f7624");
extern const char s_discStatus[] __asm__("s_094f763c");
extern const char s_doorStatus[] __asm__("s_094f7650");
extern const char s_numberOfSlots[] __asm__("s_094f7664");
extern const char s_currentSlot[] __asm__("s_094f7680");
extern const char s_slotStatus[] __asm__("s_094f769c");
extern const char s_discInfo[] __asm__("s_094f76bc");
extern const char s_temperatureInfo[] __asm__("s_094f76cc");
extern const char s_errorCode[] __asm__("s_094f71d4");
extern const char s_loaderError[] __asm__("s_094f76e4");
extern const char s_maskSlot[] __asm__("s_094f78f8");
extern const char s_maskMechanical[] __asm__("s_094f7910");
extern const char s_maskNone[] __asm__("s_094f792c");
extern const char s_maskDoor[] __asm__("s_094f7940");
extern const char s_maskDisc[] __asm__("s_094f795c");
extern const char s_maskTemperature[] __asm__("s_094f7978");
extern const char s_maskDiscInfo[] __asm__("s_094f7998");
extern const char s_maskError[] __asm__("s_094f79b0");
extern const char s_maskCurrent[] __asm__("s_094f79cc");
extern const char s_maskUnknown[] __asm__("s_094f79e0");

extern const CHBTraceInfo traceRequest __asm__("d_09cd9f68");
extern const CHBTraceInfo traceLoader __asm__("d_09cd9f20");
extern const CHBTraceInfo traceEvent __asm__("d_09cd9f2c");

int *errorNumber() __asm__("FUN_0804acc0");
#define errno (*errorNumber())

void CGInternalDriveControl::processLoaderInfo(const CDriverLoaderInfo &info)
{
    CHBTrace trace(&traceLoader);
    trace.info(s_eventMask, info.m_changeMask);
    if ((info.m_missedEvent & 1) != 0)
        trace.warning(s_missed);
    if ((info.m_changeMask & 0x8f) != 0) {
        trace.info(s_gotLoader);
        m_mechanicalStatus = mechanicalStatusFromDriver(info.m_mechanicalStatus);
        m_doorStatus = doorStatusFromDriver(info.m_doorStatus);
        m_discStatus = discStatusFromDriver(info.m_discStatus);
        m_loaderInfo.setSlot(info.m_currentSlot - 1);
        if ((unsigned)m_loaderInfo.slots().count() <= info.m_numberOfSlots) {
            m_loaderInfo.m_slots.resize(0, 0);
            for (int i = 0; i < info.m_numberOfSlots; i++)
                m_loaderInfo.m_slots.append(slotStateFromDriver(info.m_slotStates[i]));
        } else {
            for (int i = 0; i < info.m_numberOfSlots; i++)
                m_loaderInfo.m_slots[i] = slotStateFromDriver(info.m_slotStates[i]);
        }
        responseLoaderInfo(m_mechanicalStatus, m_discStatus, m_doorStatus, m_loaderInfo);
    }
    if ((info.m_changeMask & 0x10) != 0 || (info.m_changeMask & 0x80) != 0) {
        trace.info(s_gotDisc);
        int discType = discTypeFromDriver(info.m_discType);
        responseDiscInfo(discType);
    }
    if ((info.m_changeMask & 0x60) != 0) {
        trace.info(s_gotDiagnostic);
        int temperatureStatus = temperatureStatusFromDriver(info.m_temperatureStatus);
        int errorCode = errorCodeFromDriver(info.m_errorCode);
        responseDiagnosticInfo(temperatureStatus, info.m_temperature, errorCode);
    }
}

void CGInternalDriveControl::requestLoaderInfo()
{
    CHBTrace trace(&traceRequest);
    trace.info(s_loader);
    CDriverLoaderInfo info;
    if (m_device.control(0xc10c0506, &info, sizeof(info), 0, m_timeout)) {
        if (trace.isEnabled(8)) {
            trace.info(s_loaderInfo);
            trace.info(s_changeMask, changeMaskName(info.m_changeMask));
            trace.info(s_mechanicalStatus, mechanicalStatusName(mechanicalStatusFromDriver(info.m_mechanicalStatus)));
            trace.info(s_discStatus, discStatusName(discStatusFromDriver(info.m_discStatus)));
            trace.info(s_doorStatus, doorStatusName(doorStatusFromDriver(info.m_doorStatus)));
            trace.info(s_numberOfSlots, info.m_numberOfSlots);
            trace.info(s_currentSlot, info.m_currentSlot);
            for (int i = 0; i < 10; i++)
                trace.info(s_slotStatus, i, slotStateName(slotStateFromDriver(info.m_slotStates[i])));
            trace.info(s_discInfo, discTypeName(discTypeFromDriver(info.m_discType)));
            trace.info(s_temperatureInfo,
                       temperatureStatusName(temperatureStatusFromDriver(info.m_temperatureStatus)));
            trace.info(s_errorCode, errorCodeName(errorCodeFromDriver(info.m_errorCode)));
        }
        processLoaderInfo(info);
    } else {
        int error = errno;
        trace.error(s_loaderError, error);
        if (error == 13)
            responseFatalError(8);
    }
}

void CGInternalDriveControl::processEvent(const CGInternalDriveEvent &event)
{
    CHBTrace trace(&traceEvent);
    switch (event.m_type) {
    case 0:
        processLoaderInfo(event.m_loaderInfo);
        break;
    case 10:
        responseFatalError(10);
        terminateWorker();
        break;
    }
}

int errorCodeFromDriver(int code)
{
    switch (code) {
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    case 4:
        return 3;
    case 5:
        return 7;
    }
    return 0;
}

const char *changeMaskName(unsigned mask)
{
    const char *name;
    switch (mask) {
    case 0:
        name = s_maskNone;
        break;
    case 1:
        name = s_maskMechanical;
        break;
    case 2:
        name = s_maskDoor;
        break;
    case 4:
        name = s_maskDisc;
        break;
    case 8:
        name = s_maskSlot;
        break;
    case 16:
        name = s_maskDiscInfo;
        break;
    case 32:
        name = s_maskTemperature;
        break;
    case 64:
        name = s_maskError;
        break;
    case 128:
        name = s_maskCurrent;
        break;
    default:
        name = s_maskUnknown;
        break;
    }
    return name;
}
