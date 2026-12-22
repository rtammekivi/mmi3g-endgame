/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SIOCRequestC1Ev=0x09078d98 _ZN11SIOCRequestD1Ev=0x09078d6c _ZN12CDiagBusDataC1Ev=0x0807dd08 _ZN12CDiagBusDataD1Ev=0x0807d524 */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceReadBuffer __asm__("d_09d038ec");
extern const CHBTraceInfo traceReadInt __asm__("d_09d038f8");
extern const char textWrongBuffer[] __asm__("s_096c1924");
extern const char textSendBuffer[] __asm__("s_096c1984");
extern const char textTimerBuffer[] __asm__("s_096c19c8");
extern const char textBusyBuffer[] __asm__("s_096c1a00");
extern const char textWrongInt[] __asm__("s_096c1fc8");
extern const char textSend[] __asm__("s_096c2028");
extern const char textTimer[] __asm__("s_096c2068");
extern const char textBusy[] __asm__("s_096c209c");
extern const char textMicInfo[] __asm__("s_096c1a64");
extern const char textOnoffVoltage[] __asm__("s_096c1a94");
extern const char textOnoffInputSignalState[] __asm__("s_096c1acc");
extern const char textOnoffEtFblockResetTests[] __asm__("s_096c1b0c");
extern const char textOnoffConnectedHucBths[] __asm__("s_096c1b50");
extern const char textOnoffEtFblockGetSuspendMode[] __asm__("s_096c1b90");
extern const char textOnoffGetOpticalDropDown[] __asm__("s_096c1bd8");
extern const char textOnoffGetFotTempActual[] __asm__("s_096c1c1c");
extern const char textOnoffGetNumberSwResets[] __asm__("s_096c1c60");
extern const char textOnoffGetPrioritisedWakeupReason[] __asm__("s_096c1ca4");
extern const char textOnoffGetLastWakeupReason[] __asm__("s_096c1cf0");
extern const char textOnoffGetCurrentUptime[] __asm__("s_096c1d38");
extern const char textOnoffGetCurrentWakeupReason[] __asm__("s_096c1d7c");
extern const char textOnoffGetLastUptime[] __asm__("s_096c1dc4");
extern const char textOnoffGetLastShutdownReason[] __asm__("s_096c1e04");
extern const char textOnoffResetFotTempMax[] __asm__("s_096c1e4c");
extern const char textOnoffResetNumberSwResets[] __asm__("s_096c1e8c");
extern const char textOnoffAdcGiro[] __asm__("s_096c1ed0");
extern const char textOnoffAdcAcceleratorX[] __asm__("s_096c1f08");
extern const char textOnoffAdcAcceleratorY[] __asm__("s_096c1f48");
extern const char textOnoffAdcAcceleratorZ[] __asm__("s_096c1f88");
extern const char adcGiro __asm__("s_096c0fef");
extern const char adcAcceleratorX __asm__("s_096c0fee");
extern const char adcAcceleratorY __asm__("s_096c0fed");
extern const char adcAcceleratorZ __asm__("s_096c0fec");

void CIOCPresCtrlOnOff::processReadBuffer(const long long &key, int queued)
{
    CHBTrace trace(&traceReadBuffer);
    SIOCRequest request;
    CDiagBusData data;
    int id;
    switch (key) {
    case 0x300005:
        id = 810;
        break;
    case 0x30000b:
        id = 794;
        break;
    default:
        trace.warning(textWrongBuffer, key);
        return;
    }
    if ((!isBusy() || queued) && isConnected()) {
        trace.info(textSendBuffer, id);
        m_key = key;
        m_operation = READ_BUFFER;
        m_busy = 1;
        trace.info(textTimerBuffer);
        startTimer(10000);
        m_device->access()->setId(id);
        m_device->access()->setData(data);
        m_device->access()->send(1);
    } else {
        trace.info(textBusyBuffer);
        request.m_key = key;
        request.m_id = id;
        request.m_type = READ_REQUEST;
        enqueue(request);
    }
}

void CIOCPresCtrlOnOff::processReadInt(const long long &key, int queued)
{
    CHBTrace trace(&traceReadInt);
    SIOCRequest request;
    CDiagBusData data;
    int id;
    switch (key) {
    case 0x300001:
    case 0x300002: {
        trace.info(textMicInfo);
        char microphone = 0;
        if (key == 0x300002)
            microphone = 1;
        data.stream().write(&microphone, 1);
        id = 809;
        break;
    }
    case 0x300003:
        trace.info(textOnoffVoltage);
        id = 776;
        break;
    case 0x300004:
        trace.info(textOnoffInputSignalState);
        id = 793;
        break;
    case 0x300006:
        trace.info(textOnoffEtFblockResetTests);
        id = 812;
        break;
    case 0x300007:
        trace.info(textOnoffConnectedHucBths);
        id = 813;
        break;
    case 0x300008:
        trace.info(textOnoffEtFblockGetSuspendMode);
        id = 815;
        break;
    case 0x300009:
        trace.info(textOnoffGetOpticalDropDown);
        id = 773;
        break;
    case 0x30000c:
        trace.info(textOnoffGetFotTempActual);
        id = 774;
        break;
    case 0x30000d:
        trace.info(textOnoffGetNumberSwResets);
        id = 790;
        break;
    case 0x30000e:
        trace.info(textOnoffGetPrioritisedWakeupReason);
        id = 786;
        break;
    case 0x30000f:
        trace.info(textOnoffGetLastWakeupReason);
        id = 788;
        break;
    case 0x300010:
        trace.info(textOnoffGetCurrentUptime);
        id = 784;
        break;
    case 0x300011:
        trace.info(textOnoffGetCurrentWakeupReason);
        id = 785;
        break;
    case 0x300012:
        trace.info(textOnoffGetLastUptime);
        id = 787;
        break;
    case 0x300013:
        trace.info(textOnoffGetLastShutdownReason);
        id = 789;
        break;
    case 0x300014:
        trace.info(textOnoffResetFotTempMax);
        id = 801;
        break;
    case 0x300015:
        trace.info(textOnoffResetNumberSwResets);
        id = 791;
        break;
    case 0x300016:
        trace.info(textOnoffAdcGiro);
        id = 772;
        data.stream().write(&adcGiro, 1);
        break;
    case 0x300017:
        trace.info(textOnoffAdcAcceleratorX);
        id = 772;
        data.stream().write(&adcAcceleratorX, 1);
        break;
    case 0x300018:
        trace.info(textOnoffAdcAcceleratorY);
        id = 772;
        data.stream().write(&adcAcceleratorY, 1);
        break;
    case 0x300019:
        trace.info(textOnoffAdcAcceleratorZ);
        id = 772;
        data.stream().write(&adcAcceleratorZ, 1);
        break;
    default:
        trace.warning(textWrongInt, key);
        return;
    }
    if ((!isBusy() || queued) && isConnected()) {
        trace.info(textSend, id);
        m_key = key;
        m_operation = READ_INT;
        m_busy = 1;
        trace.info(textTimer);
        startTimer(10000);
        m_device->access()->setId(id);
        m_device->access()->setData(data);
        m_device->access()->send(1);
    } else {
        trace.info(textBusy);
        request.m_key = key;
        request.m_id = id;
        request.m_type = READ_REQUEST;
        enqueue(request);
    }
}
