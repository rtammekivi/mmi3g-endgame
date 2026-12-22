/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10SStationHDC1Ev=0x08f6c558 _ZN10SStationHDD1Ev=0x08f6c570 */
#include "CAMFMTunerPresCtrl.h"

extern const CHBTraceInfo traceSetModeHD __asm__("d_09cfabbc");
extern const CHBTraceInfo traceSetBlendingData __asm__("d_09cfabb0");
extern const CHBTraceInfo traceSetHDCalibration __asm__("d_09cfab98");
extern const CHBTraceInfo traceSelectStationHD __asm__("d_09cfabc8");
extern const CHBTraceInfo traceHDMeasurementsReset __asm__("d_09cfab8c");
extern const CHBTraceInfo traceSetHDBERSwitch __asm__("d_09cfab80");
extern const char sOFF[] __asm__("s_0962c730");
extern const char sON[] __asm__("s_0962c734");
extern const char sRequestSetModeHDMode[] __asm__("s_0962ce64");
extern const char sRequestSetBlendingDataHDBlendingExtendedThresholdsSPSMuteSPSDemute[] __asm__("s_0962ce80");
extern const char sRequestSetHDCalibration[] __asm__("s_0962cf08");
extern const char sRequestSelectStationHDFrequencySubChannelPI[] __asm__("s_0962cdd8");
extern const char sRequestSelectStationCallRequestSelectStationOfDeviceController[] __asm__("s_0962ce1c");
extern const char sTriggeringHDMeasurementsReset[] __asm__("s_0962cf24");
extern const char sRequestSetHDBERSwitch[] __asm__("s_0962cf44");

static inline const char *onOff(int on)
{
    return !on ? sOFF : sON;
}

void CAMFMTunerPresCtrl::requestSetModeHD(const int &mode)
{
    CHBTrace trace(&traceSetModeHD);
    trace.info(sRequestSetModeHDMode, mode);
    int deviceMode = 0;
    switch (mode) {
    case 0:
        return;
    case 1:
        deviceMode = 1;
        break;
    case 2:
        deviceMode = 2;
        break;
    case 3:
        deviceMode = 3;
        break;
    }
    m_hdTuner->requestSetMode(deviceMode);
}

void CAMFMTunerPresCtrl::requestSetBlendingData(const SBlendingData &data)
{
    CHBTrace trace(&traceSetBlendingData);
    trace.info(sRequestSetBlendingDataHDBlendingExtendedThresholdsSPSMuteSPSDemute,
               data.spsMute, data.spsDemute, data.mps, data.am);
    m_hdDevice->blending()->setMode(0);
    m_hdDevice->blending()->setSpsMute(data.spsMute);
    m_hdDevice->blending()->setSpsDemute(data.spsDemute);
    m_hdDevice->blending()->setMps(data.mps);
    m_hdDevice->blending()->setAm(data.am);
    m_hdDevice->blending()->request(2);
}

void CAMFMTunerPresCtrl::requestSetHDCalibration(const int &on)
{
    CHBTrace trace(&traceSetHDCalibration);
    trace.info(sRequestSetHDCalibration, onOff(on));
    m_hdDevice->calibration()->setCalibration(on);
    m_hdDevice->calibration()->request(2);
}

void CAMFMTunerPresCtrl::requestSelectStationHD(const int &frequency, const int &subChannel, const unsigned short &pi)
{
    CHBTrace trace(&traceSelectStationHD);
    trace.info(sRequestSelectStationHDFrequencySubChannelPI, frequency,
               (unsigned char)subChannel, pi);
    m_selectHDTimer->stop();
    m_stationHDActive = 1;
    m_sendStationHD = 1;
    m_sendStationInfoHD = 1;
    m_stationHDDone = 0;
    m_seekDone = 0;
    m_requestedFrequencyHD = frequency;
    m_requestedSubChannel = subChannel;
    m_requestedPiHD = pi;
    m_lastFrequencyHD = frequency;
    m_lastSubChannel = subChannel;
    SStationHD station;
    station.frequency = m_requestedFrequencyHD;
    station.pi = m_requestedPiHD;
    station.subChannel = m_requestedSubChannel;
    trace.info(sRequestSelectStationCallRequestSelectStationOfDeviceController);
    m_hdTuner->requestSelectStation(station);
    sendSelectStationResponse(REQUEST_RUNNING);
    m_selectHDTimer->start(1300, 1);
}

void CAMFMTunerPresCtrl::requestHDMeasurementsReset()
{
    CHBTrace trace(&traceHDMeasurementsReset);
    trace.info(sTriggeringHDMeasurementsReset);
    m_hdDevice->measurementsReset()->request(2);
}

void CAMFMTunerPresCtrl::requestSetHDBERSwitch(const int &on)
{
    CHBTrace trace(&traceSetHDBERSwitch);
    trace.info(sRequestSetHDBERSwitch, onOff(on));
    m_hdDevice->berSwitch()->setSwitch(on);
    m_hdDevice->berSwitch()->request(2);
}
