/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN30CEngineeringAccessPresCtrlBaseC2EP26CEngineeringAccessListener=0x08953b10 _ZN30CEngineeringAccessPresCtrlBaseD2Ev=0x08953a78 _ZN23CDiagnoseSpeechListenerC2Ev=0x090859e8 _ZN23CDiagnoseSpeechListenerD2Ev=0x09085a0c _ZN23CSGDriveControlListenerC2Ev=0x0844d5b4 _ZN23CSGDriveControlListenerD2Ev=0x0844d5d8 _ZN28CSGVersionInfoClientListenerC2Ev=0x08fba4c4 _ZN28CSGVersionInfoClientListenerD2Ev=0x08fba4e8 _ZN26CSPAudioManagementListenerC2Ev=0x083967d0 _ZN26CSPAudioManagementListenerD2Ev=0x083967f4 _ZN23CSPHBthsHmiCtrlListenerC2Ev=0x09140dfc _ZN23CSPHBthsHmiCtrlListenerD2Ev=0x09140e20 _ZN23CSPHDataDisplayListenerC2Ev=0x09172b48 _ZN23CSPHDataDisplayListenerD2Ev=0x09172b6c _ZN22CSPSwdlDevCtrlListenerC2Ev=0x086c3d20 _ZN22CSPSwdlDevCtrlListenerD2Ev=0x086c3d44 _ZTV38CEngineeringAccessPresCtrlVersionInfos=0x096e5154 _ZN38CEngineeringAccessPresCtrlVersionInfosC1EP26CEngineeringAccessListener=0x0894f9d0 _ZN38CEngineeringAccessPresCtrlVersionInfosD1Ev=0x08951560 _ZN38CEngineeringAccessPresCtrlVersionInfosD0Ev=0x08951408 */
#include "CEngineeringAccessPresCtrlVersionInfos.h"

CEngineeringAccessPresCtrlVersionInfos::CEngineeringAccessPresCtrlVersionInfos(CEngineeringAccessListener *listener)
    : CEngineeringAccessPresCtrlBase(listener),
      mSPHDataDisplayProxyPtr(0),
      mSPSwdlDevCtrlProxyPtr(0),
      mSPAudioManagementProxyPtr(0),
      mSGDriveControlProxyPtr(0),
      mSPHBthsHmiCtrlProxy1Ptr(0),
      mSPHBthsHmiCtrlProxy2Ptr(0),
      mDiagnoseSpeechProxyPtr(0),
      mSGVersionInfoClientProxyPtr(0)
{
}

CEngineeringAccessPresCtrlVersionInfos::~CEngineeringAccessPresCtrlVersionInfos()
{
    removeAllNotifications();
}
