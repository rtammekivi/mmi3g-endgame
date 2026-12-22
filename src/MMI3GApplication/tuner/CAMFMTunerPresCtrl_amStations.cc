/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN8SStationC1Ev=0x0907344c */
#include "CAMFMTunerPresCtrl.h"

extern const CHBTraceInfo traceAMStationList __asm__("d_09cfab20");
extern const char sProcessAMStationListCurrentWaveband[] __asm__("s_0962e16c");
extern const char sMWListReceived[] __asm__("s_0962e198");
extern const char sLWListReceived[] __asm__("s_0962e1ac");
extern const char sMWListIsEmpty[] __asm__("s_0962e1c0");
extern const char sLWListIsEmpty[] __asm__("s_0962e1d4");

void CAMFMTunerPresCtrl::processAMStationList()
{
    CHBTrace trace(&traceAMStationList);
    if (trace.isEnabled(64))
        trace.debug(sProcessAMStationListCurrentWaveband, getWavebandName(m_currentWaveband));
    int received = 1;
    int status = m_tuner->amStationListStatus;
    const SDeviceAMStationList &stations = m_tuner->amStations;
    if (status == 2 && getTunerTestMode() != 3 && getTunerTestMode() != 2) {
        SFrequencyList *list;
        switch (stations.waveband) {
        case 2:
            m_mwListReceived = received;
            list = &mwStations;
            trace.info(sMWListReceived);
            break;
        case 3:
            m_lwListReceived = received;
            list = &lwStations;
            trace.info(sLWListReceived);
            break;
        default:
            int waveband = checkWaveband(m_requestedFrequency, m_requestedPi);
            if (m_currentWaveband == 3 && (waveband == 3 || m_requestedFrequency == 0)) {
                trace.info(sMWListIsEmpty);
                m_mwListReceived = 1;
                clearMWStations();
                return;
            }
            if (m_currentWaveband == 4 && (waveband == 4 || m_requestedFrequency == 0)) {
                trace.info(sLWListIsEmpty);
                m_lwListReceived = 1;
                clearLWStations();
                return;
            }
            list = 0;
        }
        if (list) {
            unsigned short frequencies[64];
            int size = stations.count;
            int count;
            if (size <= 62)
                count = size;
            else
                count = 63;
            unsigned short first = 0;
            for (int i = 0; i < count; i++)
                frequencies[i] = stations[i].frequency;
            if (count > 0)
                first = frequencies[0];
            if (count > 1) {
                for (unsigned char i = 0; i < count - 1; i++) {
                    unsigned char lowest = i;
                    unsigned short value = frequencies[i];
                    for (unsigned char j = i + 1; j < count; j++) {
                        if (frequencies[j] < value) {
                            value = frequencies[j];
                            lowest = j;
                        }
                    }
                    if (lowest != i) {
                        unsigned short swapped = frequencies[i];
                        frequencies[i] = frequencies[lowest];
                        frequencies[lowest] = swapped;
                    }
                }
            }
            list->clear();
            list->append(first);
            if (count > 0)
                list->insert(1, count, frequencies);
            if (stations.waveband == 2) {
                printStationList(3);
                notifyChanged(0xc0000008);
            } else {
                printStationList(4);
                notifyChanged(0xc0000009);
            }
        }
    }
}
