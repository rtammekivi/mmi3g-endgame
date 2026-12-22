/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN8SStationC1Ev=0x0907344c */
#include "CAMFMTunerPresCtrl.h"

extern const CHBTraceInfo traceActiveHDStation __asm__("d_09cfaa00");
extern const char sStationNameReplaced[] __asm__("s_0962db10");
extern const char sNot[] __asm__("s_0962d400");
extern const char sEmpty[] __asm__("s_0962d120");
extern const char sHandleActiveHDStationSendNoUpdate[] __asm__("s_0962db4c");
extern const char sHandleActiveHDStationSendUpdate[] __asm__("s_0962db74");

extern const CHBString emptyText __asm__("d_09a6b4c0");
int trimText(CHBString &text) __asm__("FUN_08078b58");
int CAMFMTunerPresCtrl::handleActiveHDStation()
{
    CHBTrace trace(&traceActiveHDStation);
    int frequency = m_hdDevice->activeStation()->frequency.value();
    if ((getHDMode() == 1 || getHDMode() == 3) && !m_selectHDTimer->isRunning()
        && (frequency == m_lastFrequencyHD || m_lastFrequencyHD == 0)) {
        unsigned short pi = m_hdDevice->activeStation()->pi.value();
        int hd = m_hdDevice->activeStation()->signalState.value() != 0
                 && m_hdDevice->activeStation()->signalState.value() != 5;
        int traffic = isTrafficName(m_hdDevice->activeStation()->name.value(), hd);
        int waveband = checkWaveband(frequency, pi);
        SStation &active = getActiveStation();
        SStation station;
        const CHBString &name = traffic == 1 ? emptyText : m_hdDevice->activeStation()->name.value();
        unsigned char subChannel = m_hdDevice->activeStation()->subChannel.value();
        int tp = m_hdDevice->activeStation()->traffic.value(0);
        int ta = m_hdDevice->activeStation()->traffic.value(1);
        int music = m_hdDevice->activeStation()->contentType.value() == 1;
        int scrolling = m_hdDevice->activeStation()->signalState.value() == 2;
        int digital = m_hdDevice->activeStation()->digital.value();
        station.set(name, frequency, pi, subChannel, waveband, hd, tp, ta, music, scrolling, digital);
        trimText(station.name);
        m_currentPi = pi;
        if (m_hdDevice->activeStation()->signalState.value() == 0 && waveband == 1 && m_currentPi != 0) {
            int replaced = replaceStationName(m_currentPi, station);
            if (trace.isEnabled(64))
                trace.debug(sStationNameReplaced, station.name.c_str(), !replaced ? sNot : sEmpty);
            if (!replaced)
                station.getFlags().rds = 0;
            else
                station.getFlags().rds = 1;
        }
        if ((station == active) == 1 && m_sendStationHD == 0 && m_seekDone == 0) {
            if (trace.isEnabled(64))
                trace.debug(sHandleActiveHDStationSendNoUpdate);
        } else {
            active = station;
            if (trace.isEnabled(64))
                trace.debug(sHandleActiveHDStationSendUpdate, stationToString(active));
            m_sendStationHD = 0;
            notifyChanged(0xc0000000);
        }
        return 1;
    }
    return 0;
}
