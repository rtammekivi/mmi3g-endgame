/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 */
#include "CEngineeringAccessPresCtrlAmFmRadio.h"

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
