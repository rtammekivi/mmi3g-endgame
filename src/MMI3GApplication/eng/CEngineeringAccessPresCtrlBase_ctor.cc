/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListIcEC1Ev=0x0835cd10 _ZN30CEngineeringAccessPresCtrlBaseC2EP26CEngineeringAccessListener=0x08953b10 _ZN27CEngineeringPendingRequestsC1Ev=0x08953af8 _ZTV30CEngineeringAccessPresCtrlBase=0x096e6674 */
#include "CEngineeringAccessPresCtrl.h"

CEngineeringAccessPresCtrlBase::CEngineeringAccessPresCtrlBase(CEngineeringAccessListener *listener)
    : m_listener(listener), m_60(0), m_status(ENG_INVALID_KEY)
{
}
