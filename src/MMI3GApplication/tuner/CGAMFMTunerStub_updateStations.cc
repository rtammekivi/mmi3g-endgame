/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CAMFMTunerStationC1Ev=0x08f6ca2c _ZN17CAMFMTunerStationD1Ev=0x08f6cb98 __udivsi3_i4=0x0804a33c */
#include "CHBTrace.h"
#include "CGAMFMTunerStub.h"

extern const CHBTraceInfo traceTunerStations __asm__("d_09cd90dc");
extern const char nameHD[] __asm__("s_09494330");
extern const char nameNoHD[] __asm__("s_09494334");
extern const char msgStation[] __asm__("s_0949433c");
extern const char nameDelete[] __asm__("s_09494350");
extern const char nameAdd[] __asm__("s_09494358");
extern const char msgStationRemoved[] __asm__("s_0949435c");

enum { ATTRIBUTE_STATION_LIST_FM = 0xc0000007 };

void CGAMFMTunerStub::updateStations()
{
    CHBTrace trace(&traceTunerStations);
    m_stationsFM.clear();
    CAMFMTunerStation station;
    CStationUpdateListFunction *list = m_device->m_fblock->stationUpdateList();
    for (int i = 0; i < list->count(); i++) {
        unsigned frequency = list->frequency(i);
        int action = list->action(i);
        int valid = frequency != 0;
        int added = action == 1;
        if (valid & added) {
            station.set(frequency / m_device->features().frequencyDivisor(), list->pi(i), list->name(i),
                        list->quality(i), 0, 0, list->hd(i) == 1, 0, list->programType(i), 0, list->dynamic(i));
            trace.info(msgStation, i, station.name().c_str(), station.frequency(), station.pi(),
                       station.dynamic() == 1 ? nameHD : nameNoHD);
            m_stationsFM.append(station);
        } else {
            trace.info(msgStationRemoved, i, frequency, action == 0 ? nameDelete : nameAdd);
        }
    }
    notifyAttribute(ATTRIBUTE_STATION_LIST_FM);
}
