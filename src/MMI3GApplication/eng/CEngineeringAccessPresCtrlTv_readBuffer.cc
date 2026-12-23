/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListIcEC1Ev=0x0835cd10 _ZN7CHBListIcED1Ev=0x0835cd58 atexit=0x0804bfac __tcf_0=0x08945b14 _ZZN28CEngineeringAccessPresCtrlTv17requestReadBufferERKxE6buffer=0x09d04b70 _ZGVZN28CEngineeringAccessPresCtrlTv17requestReadBufferERKxE6buffer=0x09d04b68 */
#include "CEngineeringAccessPresCtrlTv.h"

extern const CHBTraceInfo traceRequestReadBuffer __asm__("d_09d04b44");
extern const char sRequestReadBufferKey[] __asm__("s_096e1aa4");
extern const char sStation[] __asm__("s_096e1ae0");
extern const char sUndefined[] __asm__("s_096e1b0c");
extern const char sCurrentStation[] __asm__("s_096e1b18");
extern const char sNotInTheSwitch[] __asm__("s_096e1b3c");

static inline bool isValid(int state)
{
    return state == 2;
}

void CEngineeringAccessPresCtrlTv::requestReadBuffer(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadBuffer);
    trace.info(sRequestReadBufferKey, key);
    static CHBList<char> buffer;
    hbBufferResize(&buffer, 0, 0);
    switch (key) {
    case 0x40001:
        if (isValid(mSPHTVTunerProxyPtr->getStationsState())) {
            const CHBList<CTvStation> &stations = mSPHTVTunerProxyPtr->getStations(m_60);
            unsigned char count = stations.count();
            for (unsigned char i = 0; i < count; i++) {
                const CTvStation &station = stations[i];
                int id = station.m_id;
                int tvType = station.m_tvType;
                int area = station.m_area;
                if (trace.isEnabled(64))
                    trace.debug(sStation, station.m_name.c_str(), id, tvType, area);
                hbBufferAppend(&buffer, station.m_name);
                hbBufferAppend(&buffer, id);
                hbBufferAppend(&buffer, tvType);
                hbBufferAppend(&buffer, area);
            }
        } else {
            CHBString undefined(sUndefined);
            hbBufferAppend(&buffer, undefined);
            hbBufferAppend(&buffer, -1);
            hbBufferAppend(&buffer, -1);
            hbBufferAppend(&buffer, -1);
        }
        hbBufferTerminate(&buffer);
        m_listener->responseReadBuffer(1, key, buffer, ENG_OK);
        break;
    case 0x40002:
        if (isValid(mSPHTVTunerProxyPtr->getCurrentStationState())) {
            const CTvCurrentStation &station = mSPHTVTunerProxyPtr->getCurrentStation(m_60);
            int id = station.m_id;
            int tvType = station.m_tvType;
            int area = station.m_area;
            const CHBString &programme = station.m_programme;
            int fieldStrength = -1;
            if (isValid(mSPHTVTunerProxyPtr->getFieldStrengthState()))
                fieldStrength = mSPHTVTunerProxyPtr->getFieldStrength(m_60);
            if (trace.isEnabled(64))
                trace.debug(sCurrentStation, station.m_name.c_str(), id, tvType, area, programme.c_str(), fieldStrength);
            hbBufferAppend(&buffer, station.m_name);
            hbBufferAppend(&buffer, id);
            hbBufferAppend(&buffer, tvType);
            hbBufferAppend(&buffer, area);
            hbBufferAppend(&buffer, programme);
            hbBufferAppend(&buffer, fieldStrength);
        } else {
            CHBString undefined(sUndefined);
            hbBufferAppend(&buffer, undefined);
            hbBufferAppend(&buffer, -1);
            hbBufferAppend(&buffer, -1);
            hbBufferAppend(&buffer, -1);
            hbBufferAppend(&buffer, undefined);
            hbBufferAppend(&buffer, -1);
        }
        hbBufferTerminate(&buffer);
        m_listener->responseReadBuffer(1, key, buffer, ENG_OK);
        break;
    default:
        trace.info(sNotInTheSwitch);
        m_listener->responseReadBuffer(1, key, buffer, ENG_INVALID_KEY);
        break;
    }
}
