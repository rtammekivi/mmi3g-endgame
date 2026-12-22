/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CAMFMTunerStationC1Ev=0x08f6ca2c _ZN17CAMFMTunerStationD1Ev=0x08f6cb98 */
#include "CHBTrace.h"
#include "CGAMFMTunerStub.h"

extern const CHBTraceInfo traceInformationActionHandler __asm__("d_09cd9064");
extern const char noStationName[] __asm__("s_09493918");
extern const char msgStationListAM[] __asm__("s_0949391c");

enum { ATTRIBUTE_STATION_LIST_AM = 0xc0000013 };

class CGAMFMTunerDevCtrl {
public:
    int isStationListAM(const int &frequency) __asm__("FUN_08346cd0");
};

class CGInformationActionHandler {
public:
    void updateStationListAM() __asm__("FUN_08360aec");

private:
    int m_0;
    CGAMFMTunerDevCtrl *m_devCtrl;
    CGAMFMTunerStub *m_stub;
    int m_12;
    CAMFMTunerFblock *m_fblock;
};

void CGInformationActionHandler::updateStationListAM()
{
    CHBTrace trace(&traceInformationActionHandler);
    CAutostoreListFunction *list = m_fblock->autostoreList();
    CAMFMTunerStation station;
    m_stub->stationsAM().clear();
    for (int i = 0; i < list->count() && list->frequency(i); i++) {
        station.set(m_fblock->autostoreList()->frequency(i), 0, noStationName, 0, 0, 0, 0, 0, 0, 0, 0);
        trace.info(msgStationListAM, i, station.frequency());
        m_stub->stationsAM().append(station);
    }
    m_stub->stationsAM().m_stationListAM = m_devCtrl->isStationListAM(list->frequency(0));
    m_stub->notifyAttribute(ATTRIBUTE_STATION_LIST_AM);
}
