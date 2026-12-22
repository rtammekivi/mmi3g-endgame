/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CAMFMTunerStationC1Ev=0x08f6ca2c _ZN17CAMFMTunerStationD1Ev=0x08f6cb98 __udivsi3_i4=0x0804a33c */
#include "CHBTrace.h"
#include "CGAMFMTunerStub.h"

extern const CHBTraceInfo traceStationListFM __asm__("d_09cd9070");
extern const char msgStationListDualTuner[] __asm__("s_09493934");
extern const char msgStationListFM[] __asm__("s_09493964");
extern const char nameHD[] __asm__("s_09493958");
extern const char nameNoHD[] __asm__("s_0949395c");

enum { ATTRIBUTE_STATION_LIST_FM = 0xc0000007 };

class CGInformationActionHandler {
public:
    void updateStationListFM() __asm__("FUN_08360c2c");

private:
    int m_0;
    CGAMFMTunerDevice *m_device;
    CGAMFMTunerStub *m_stub;
    int m_12;
    CAMFMTunerFblock *m_fblock;
};

void CGInformationActionHandler::updateStationListFM()
{
    CHBTrace trace(&traceStationListFM);
    m_stub->stationsFM().clear();
    CAMFMTunerStation station;
    if (m_device->configuration().hardware().m_dualTuner) {
        CStationListDualTunerFunction *list = m_fblock->stationListDualTuner();
        for (int i = 0; i < list->count() && list->frequency(i); i++) {
            station.set(list->frequency(i) / m_device->configuration().features().frequencyDivisor(), list->pi(i),
                        list->name(i), list->quality(i), 0, 0, list->hd(i) == 1, 0, list->programType(i), 0, 0);
            trace.info(msgStationListDualTuner, i, station.name().c_str(), station.frequency(), station.pi());
            m_stub->stationsFM().append(station);
        }
    } else {
        CStationListFunction *list = m_fblock->stationList();
        for (int i = 0; i < list->count() && list->frequency(i); i++) {
            station.set(list->frequency(i) / m_device->configuration().features().frequencyDivisor(), list->pi(i),
                        list->name(i), list->quality(i), list->trafficProgram(i), list->trafficAnnouncement(i),
                        list->hd(i) == 1, 0, list->programType(i), 0, list->dynamic(i));
            trace.info(msgStationListFM, i, station.name().c_str(), station.frequency(), station.pi(),
                       station.dynamic() == 1 ? nameHD : nameNoHD);
            m_stub->stationsFM().append(station);
        }
    }
    m_stub->notifyAttribute(ATTRIBUTE_STATION_LIST_FM);
}
