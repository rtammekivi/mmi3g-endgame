/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccessPresCtrlRadioUnit.h"

extern const CHBTraceInfo traceFindRemoteAccess __asm__("d_09d04c30");
extern const char sPtrIs0[] __asm__("s_096e41c8");
extern const char sDataOK[] __asm__("s_096e41d4");
extern const char sDevId[] __asm__("s_096e41dc");
extern const char sFoundRadioUnit[] __asm__("s_096e41f8");

void CEngineeringAccessPresCtrlRadioUnit::findRemoteAccess()
{
    CHBTrace trace(&traceFindRemoteAccess);
    if (!m_remoteAccess) {
        trace.info(sPtrIs0);
        int state;
        const CHBList<CMostDevice> &devices = mHBMOSTServiceBrokerProxyPtr->getDevices(state);
        if (state == 2) {
            trace.info(sDataOK);
            unsigned short count = devices.count();
            for (unsigned short i = 0; i < count; i++) {
                const CMostDevice &device = devices[i];
                if (trace.isEnabled(64))
                    trace.debug(sDevId, device.m_deviceId, device.m_fblock >> 8);
                if (device.m_deviceId == 0x556 && (device.m_fblock >> 8) == 0xe3) {
                    trace.info(sFoundRadioUnit, i);
                    unsigned char instance = device.m_fblock;
                    m_remoteAccess = CHBLogDevRemoteAccess::create(instance, listenerOf(this), 0);
                    return;
                }
            }
        }
    }
}
