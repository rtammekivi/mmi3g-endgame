/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceNextElem __asm__("d_09d03910");
extern const char textNothing[] __asm__("s_096c22cc");
extern const char textOnoffGetMicState[] __asm__("s_096c2310");
extern const char textOnoffGetVoltageActual[] __asm__("s_096c232c");
extern const char textOnoffGetInputsignalsState[] __asm__("s_096c235c");
extern const char textOnoffGetSourceHandles[] __asm__("s_096c1748");
extern const char textOnoffGetOperatingTime[] __asm__("s_096c1778");
extern const char textOnoffEtFblockResetTests[] __asm__("s_096c2390");
extern const char textOnoffGetTeladState[] __asm__("s_096c23c4");
extern const char textOnoffEtFblockGetSuspendMode[] __asm__("s_096c23f4");
extern const char textOnoffGetFotTempActual[] __asm__("s_096c242c");
extern const char textOnoffEtFblockSetSuspendMode[] __asm__("s_096c17dc");
extern const char textOnoffGetOpticalDropDown[] __asm__("s_096c2460");
extern const char textOnoffSetOpticalDropDown[] __asm__("s_096c1814");
extern const char textOnoffStoreOpticalDropDown[] __asm__("s_096c1848");
extern const char textOnoffGetNumberSwResets[] __asm__("s_096c2494");
extern const char textOnoffGetPrioritisedWakeupReason[] __asm__("s_096c24c8");
extern const char textOnoffGetLastWakeupReason[] __asm__("s_096c2504");
extern const char textOnoffGetCurrentUptime[] __asm__("s_096c2538");
extern const char textOnoffGetCurrentWakeupReason[] __asm__("s_096c2568");
extern const char textOnoffGetLastUptime[] __asm__("s_096c25a0");
extern const char textOnoffGetLastShutdownReason[] __asm__("s_096c25d0");
extern const char textOnoffResetFotTempMax[] __asm__("s_096c2608");
extern const char textOnoffResetNumberSwResets[] __asm__("s_096c2638");
extern const char textOnoffGetAdcValue[] __asm__("s_096c266c");
extern const char textUnknown[] __asm__("s_096c2698");

void CIOCPresCtrlOnOff::processNextQueueElem()
{
    CHBTrace trace(&traceNextElem);
    if (m_queue.size() == 0) {
        trace.info(textNothing);
        m_busy = 0;
    } else {
        SIOCRequest &request = m_queue.at(0);
        switch (request.m_id) {
        case 809:
            trace.info(textOnoffGetMicState);
            processReadInt(request.m_key, 1);
            break;
        case 776:
            trace.info(textOnoffGetVoltageActual);
            processReadInt(0x300003, 1);
            break;
        case 793:
            trace.info(textOnoffGetInputsignalsState);
            processReadInt(0x300004, 1);
            break;
        case 810:
            trace.info(textOnoffGetSourceHandles);
            processReadBuffer(0x300005, 1);
            break;
        case 794:
            trace.info(textOnoffGetOperatingTime);
            processReadBuffer(0x300005, 1);
            break;
        case 812:
            trace.info(textOnoffEtFblockResetTests);
            processReadInt(0x300006, 1);
            break;
        case 813:
            trace.info(textOnoffGetTeladState);
            processReadInt(0x300007, 1);
            break;
        case 815:
            trace.info(textOnoffEtFblockGetSuspendMode);
            processReadInt(0x300008, 1);
            break;
        case 774:
            trace.info(textOnoffGetFotTempActual);
            processReadInt(0x30000c, 1);
            break;
        case 814:
            trace.info(textOnoffEtFblockSetSuspendMode);
            processWriteInt(request.key(), request.m_value, 1);
            break;
        case 773:
            trace.info(textOnoffGetOpticalDropDown);
            processReadInt(0x300009, 1);
            break;
        case 800:
            trace.info(textOnoffSetOpticalDropDown);
            processWriteInt(request.key(), request.m_value, 1);
            break;
        case 804:
            trace.info(textOnoffStoreOpticalDropDown);
            processWriteInt(request.key(), request.m_value, 1);
            break;
        case 790:
            trace.info(textOnoffGetNumberSwResets);
            processReadInt(request.key(), 1);
            break;
        case 786:
            trace.info(textOnoffGetPrioritisedWakeupReason);
            processReadInt(request.key(), 1);
            break;
        case 788:
            trace.info(textOnoffGetLastWakeupReason);
            processReadInt(request.key(), 1);
            break;
        case 784:
            trace.info(textOnoffGetCurrentUptime);
            processReadInt(request.key(), 1);
            break;
        case 785:
            trace.info(textOnoffGetCurrentWakeupReason);
            processReadInt(request.key(), 1);
            break;
        case 787:
            trace.info(textOnoffGetLastUptime);
            processReadInt(request.key(), 1);
            break;
        case 789:
            trace.info(textOnoffGetLastShutdownReason);
            processReadInt(request.key(), 1);
            break;
        case 801:
            trace.info(textOnoffResetFotTempMax);
            processReadInt(request.key(), 1);
            break;
        case 791:
            trace.info(textOnoffResetNumberSwResets);
            processReadInt(request.key(), 1);
            break;
        case 772:
            trace.info(textOnoffGetAdcValue);
            processReadInt(request.key(), 1);
            break;
        default:
            trace.warning(textUnknown, request.m_id);
            break;
        }
        m_queue.remove(0, 0);
    }
}
