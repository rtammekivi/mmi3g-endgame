/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlIntMapC1Ev=0865defc _ZN12CSwdlCharMapC1Ev=0865deb4 _ZN12CSwdlFileMapC1Ev=0865e154 _ZN12CSwdlFlagMapC1Ev=0865e05c _ZN12CSwdlModeMapC1Ev=0865e0d8 _ZN13CSwdlEventMapC1Ev=0865dd34 _ZN13CSwdlSpeedMapC1Ev=0865dff4 _ZN13CSwdlStateMapC1Ev=0865ddb0 _ZN13CSwdlTimerMapC1Ev=0865e2c8 _ZN14CSwdlBufferMapC1Ev=0865e24c _ZN14CSwdlResultMapC1Ev=0865e4cc _ZN14CSwdlStringMapC1Ev=0865de34 _ZN15CSwdlRequestMapC1Ev=0865e3c0 _ZN16CSwdlProgressMapC1Ev=0865df78 _ZN16CSwdlTransferMapC1Ev=0865e344 _ZN19CSwdlOpenRequestMapC1Ev=0865e1d0 _ZN19CSwdlVersionInfoMapC1Ev=0865e44c _ZN20CASWDLCurrentDevicesC1EP10CSwdlMutex=0865e4e4 _ZN21CSwdlCurrentDeviceMapC1Ev=0865dbc8 _ZN24CSwdlVersionInfoMapEntryC1ERKjRK16CSwdlVersionInfo=0865c010 _ZN24CSwdlVersionInfoMapEntryD1Ev=0865c030 _ZTV20CASWDLCurrentDevices=095b322c memset=0x0804b7cc */
#include "CASWDLCurrentDevices.h"


CASWDLCurrentDevices::CASWDLCurrentDevices(CSwdlMutex *mutex)
    : m_lastNotification(0), m_defaultMode(0), m_mutex(mutex)
{
    m_notificationInterval = CASWDownloadCtrlDataContainer::instance()->mmiControl()->notificationInterval();
}

int CSwdlVersionInfoMap::find(const unsigned &id) const
{
    return search(CSwdlVersionInfoMapEntry(id, CSwdlVersionInfo()));
}
