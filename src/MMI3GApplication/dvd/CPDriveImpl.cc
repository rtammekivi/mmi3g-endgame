/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CDriveStateC1Ev=0x08f6f8b4 _ZN11CDriveStateD1Ev=0x08f6f8d8 _ZN11CPickupInfoC1Ev=0x08f6ff28 _ZN11CPickupInfoD1Ev=0x08f6ff48 _ZN12CLoaderStateC1Ev=0x08f70064 _ZN12CLoaderStateD1Ev=0x08f70084 */
#include "CPDriveImpl.h"

const char *driveStateName(int state) __asm__("FUN_08f70568");
const char *driveTypeName(int type) __asm__("FUN_08f70428");
const char *discTypeName(int type) __asm__("FUN_08f70480");
const char *loaderStatusName(int status) __asm__("FUN_08f704cc");
const char *slotStateName(int state) __asm__("FUN_08f706d4");

extern const CHBTraceInfo traceDiagnosticInfo __asm__("d_09ce2784");
extern const CHBTraceInfo traceDiscInfo __asm__("d_09ce2778");
extern const CHBTraceInfo traceLoaderInfo __asm__("d_09ce2790");
extern const char sUpdateDriveState[] __asm__("s_09599ba0");
extern const char sDriveState[] __asm__("s_09599bc8");
extern const char sTemperature[] __asm__("s_09599bdc");
extern const char sUpdateDriveInformation[] __asm__("s_09599bf0");
extern const char sNumberOfSlots[] __asm__("s_09599c1c");
extern const char sDriveType[] __asm__("s_09599c3c");
extern const char sProductId[] __asm__("s_09599c58");
extern const char sProductVersion[] __asm__("s_09599c74");
extern const char sSwDate[] __asm__("s_09599c94");
extern const char sSwTime[] __asm__("s_09599cac");
extern const char sSwVersion[] __asm__("s_09599cc4");
extern const char sVendorId[] __asm__("s_09599ce0");
extern const char sUpdatePickupInformation[] __asm__("s_09599cfc");
extern const char sPickupSlotPos[] __asm__("s_09599d28");
extern const char sDiscType[] __asm__("s_09599d44");
extern const char sUpdateLoaderState[] __asm__("s_09599d60");
extern const char sLoaderSlotPos[] __asm__("s_09599d88");
extern const char sLoaderStatus[] __asm__("s_09599da4");
extern const char sUpdateSlotInformation[] __asm__("s_09599dc4");
extern const char sSlotCount[] __asm__("s_09599df0");
extern const char sSlotState[] __asm__("s_09599e04");

void CPDriveImpl::handleDriveState(const int &command, int temperature, const int &status)
{
    CHBTrace trace(&traceDiagnosticInfo);
    int state = 1;
    switch (status) {
    case 0:
        state = 10;
        break;
    case 1:
        state = 10;
        break;
    case 3:
        state = 12;
        break;
    case 4:
        state = 7;
        break;
    case 5:
        state = 8;
        break;
    }
    switch (command) {
    case 3:
        state = 5;
        break;
    case 4:
        state = 6;
        break;
    }
    CDriveState driveState;
    driveState.m_state = state;
    driveState.m_temperature = temperature;
    if (trace.isEnabled(8)) {
        trace.info(sUpdateDriveState);
        if (trace.isEnabled(64))
            trace.debug(sDriveState, driveStateName(driveState.m_state));
        if (trace.isEnabled(64))
            trace.debug(sTemperature, driveState.m_temperature);
    }
    updateDriveState(driveState);
}

void CPDriveImpl::handleDriveInformation(const CDriveInfo &info)
{
    CHBTrace trace(&traceDiagnosticInfo);
    if (trace.isEnabled(8)) {
        trace.info(sUpdateDriveInformation);
        if (trace.isEnabled(64))
            trace.debug(sNumberOfSlots, info.m_numberOfSlots);
        if (trace.isEnabled(64))
            trace.debug(sDriveType, driveTypeName(info.m_driveType));
        if (trace.isEnabled(64))
            trace.debug(sProductId, info.m_productId.c_str());
        if (trace.isEnabled(64))
            trace.debug(sProductVersion, info.m_productVersion.c_str());
        if (trace.isEnabled(64))
            trace.debug(sSwDate, info.m_swDate.c_str());
        if (trace.isEnabled(64))
            trace.debug(sSwTime, info.m_swTime.c_str());
        if (trace.isEnabled(64))
            trace.debug(sSwVersion, info.m_swVersion.c_str());
        if (trace.isEnabled(64))
            trace.debug(sVendorId, info.m_vendorId.c_str());
    }
    updateDriveInformation(info);
}

void CPDriveImpl::responseDiscInfo(const int &discType)
{
    CHBTrace trace(&traceDiscInfo);
    CPickupInfo pickupInfo;
    pickupInfo.m_discType = discType;
    pickupInfo.m_slotPos = m_slotPos;
    if (trace.isEnabled(8)) {
        trace.info(sUpdatePickupInformation);
        if (trace.isEnabled(64))
            trace.debug(sPickupSlotPos, pickupInfo.m_slotPos);
        if (trace.isEnabled(64))
            trace.debug(sDiscType, discTypeName(pickupInfo.m_discType));
    }
    updatePickupInformation(pickupInfo);
}

void CPDriveImpl::responseLoaderInfo(const int &status, int, int, const CSlotInfo &info)
{
    CHBTrace trace(&traceLoaderInfo);
    int loaderStatus = 0;
    switch (status) {
    case 2:
        loaderStatus = 3;
        break;
    case 3:
        loaderStatus = 5;
        break;
    case 4:
        loaderStatus = 5;
        break;
    case 5:
        loaderStatus = 1;
        break;
    }
    m_slotPos = info.m_slotPos;
    CLoaderState loaderState;
    loaderState.m_slotPos = info.m_slotPos;
    loaderState.m_status = loaderStatus;
    if (trace.isEnabled(8)) {
        trace.info(sUpdateLoaderState);
        if (trace.isEnabled(64))
            trace.debug(sLoaderSlotPos, loaderState.m_slotPos);
        if (trace.isEnabled(64))
            trace.debug(sLoaderStatus, loaderStatusName(loaderState.m_status));
    }
    updateLoaderState(loaderState);
    const CSlotStates &states = info.m_states;
    const CSlotNames &names = info.m_names;
    if (trace.isEnabled(8)) {
        trace.info(sUpdateSlotInformation);
        if (trace.isEnabled(64))
            trace.debug(sSlotCount, states.count());
        for (int i = 0; i < states.count(); i++) {
            if (trace.isEnabled(64)) {
                const char *state = slotStateName(states[i]);
                trace.debug(sSlotState, i, state, names[i].c_str());
            }
        }
    }
    updateSlotStates(states);
    updateSlotNames(names);
}
