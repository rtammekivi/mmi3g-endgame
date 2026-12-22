/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZThn100_N35CEngineeringAccessPresCtrlAmFmRadio12processEventERK30CSPHAMFMTunerNotificationEvent=0x0894d79c */
#include "CEngineeringAccessPresCtrlAmFmRadio.h"

extern const CHBTraceInfo traceProcessTunerEvent __asm__("d_09d04cd8");

class CSPHAMFMTunerNotificationEvent : public CEngineeringNotificationEvent {
};

void CEngineeringAccessPresCtrlAmFmRadio::registerNotifications()
{
    if (mSPHAMFMTunerProxyPtr) {
        mSPHAMFMTunerProxyPtr->requestNotification(0xc0000000, this);
        mSPHAMFMTunerProxyPtr->requestNotification(0xc0000006, this);
        mSPHAMFMTunerProxyPtr->requestNotification(0xc0000002, this);
        mSPHAMFMTunerProxyPtr->requestNotification(0xc000000a, this);
        mSPHAMFMTunerProxyPtr->requestNotification(0xc000000b, this);
    }
    if (mSPHAMFMTunerEngineeringProxyPtr) {
        mSPHAMFMTunerEngineeringProxyPtr->requestNotification(0xc0000005, this);
        mSPHAMFMTunerEngineeringProxyPtr->requestNotification(0xc0000006, this);
        mSPHAMFMTunerEngineeringProxyPtr->requestNotification(0xc0000007, this);
        mSPHAMFMTunerEngineeringProxyPtr->requestNotification(0xc0000008, this);
        mSPHAMFMTunerEngineeringProxyPtr->requestNotification(0xc0000009, this);
        mSPHAMFMTunerEngineeringProxyPtr->requestNotification(0xc000000a, this);
        mSPHAMFMTunerEngineeringProxyPtr->requestNotification(0xc000000b, this);
        mSPHAMFMTunerEngineeringProxyPtr->requestNotification(0xc000000c, this);
        mSPHAMFMTunerEngineeringProxyPtr->requestNotification(0xc000000d, this);
        mSPHAMFMTunerEngineeringProxyPtr->requestNotification(0xc000000e, this);
        mSPHAMFMTunerEngineeringProxyPtr->requestNotification(0xc0000002, this);
        mSPHAMFMTunerEngineeringProxyPtr->requestNotification(0xc000000f, this);
        mSPHAMFMTunerEngineeringProxyPtr->requestNotification(0xc0000011, this);
        mSPHAMFMTunerEngineeringProxyPtr->requestNotification(0xc0000010, this);
        mSPHAMFMTunerEngineeringProxyPtr->requestNotification(0xc0000014, this);
        mSPHAMFMTunerEngineeringProxyPtr->requestNotification(0xc0000013, this);
        mSPHAMFMTunerEngineeringProxyPtr->requestNotification(0xc0000015, this);
        mSPHAMFMTunerEngineeringProxyPtr->requestNotification(0xc0000016, this);
    }
}

void CEngineeringAccessPresCtrlAmFmRadio::processEvent(const CSPHAMFMTunerNotificationEvent &event)
{
    CHBTrace trace(&traceProcessTunerEvent);
    if (event.m_id == 0xc0000000 && m_pendingKey != 0)
        requestWriteInt(m_pendingKey, m_pendingValue);
}

int CEngineeringAccessPresCtrlAmFmRadio::tunerStatus(int tuner)
{
    if (mSPHAMFMTunerProxyPtr) {
        const CHBList<CAmFmTunerInfo> &tuners = mSPHAMFMTunerProxyPtr->getTuners(m_60);
        for (int i = 0; i < tuners.count(); i++) {
            const CAmFmTunerInfo &info = tuners[i];
            if (info.m_id == tuner)
                return info.m_status;
        }
    }
    return 0;
}

int CEngineeringAccessPresCtrlAmFmRadio::tunerHasStations(int tuner)
{
    if (mSPHAMFMTunerProxyPtr) {
        const CHBList<CAmFmTunerInfo> &tuners = mSPHAMFMTunerProxyPtr->getTuners(m_60);
        for (int i = 0; i < tuners.count(); i++) {
            if (tuners[i].m_id == tuner) {
                if (tuners[i].m_stations)
                    return 1;
                break;
            }
        }
    }
    return 0;
}
