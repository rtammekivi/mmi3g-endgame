/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlIntMapC1Ev=0x0865defc _ZN12CSwdlCharMapC1Ev=0x0865deb4 _ZN12CSwdlFileMapC1Ev=0x0865e154 _ZN12CSwdlFlagMapC1Ev=0x0865e05c _ZN12CSwdlModeMapC1Ev=0x0865e0d8 _ZN13CSwdlEventMapC1Ev=0x0865dd34 _ZN13CSwdlSpeedMapC1Ev=0x0865dff4 _ZN13CSwdlStateMapC1Ev=0x0865ddb0 _ZN13CSwdlTimerMapC1Ev=0x0865e2c8 _ZN14CSwdlBufferMapC1Ev=0x0865e24c _ZN14CSwdlResultMapC1Ev=0x0865e4cc _ZN14CSwdlStringMapC1Ev=0x0865de34 _ZN15CSwdlRequestMapC1Ev=0x0865e3c0 _ZN16CSwdlProgressMapC1Ev=0x0865df78 _ZN16CSwdlTransferMapC1Ev=0x0865e344 _ZN19CSwdlOpenRequestMapC1Ev=0x0865e1d0 _ZN19CSwdlInflateDataMapC1Ev=0x0865e44c _ZN20CASWDLCurrentDevicesC1EP10CSwdlMutex=0x0865e4e4 _ZN21CSwdlCurrentDeviceMapC1Ev=0x0865dbc8 _ZN24CSwdlInflateDataMapEntryC1ERKjRK16CSwdlInflateData=0x0865c010 _ZN24CSwdlInflateDataMapEntryD1Ev=0x0865c030 _ZTV20CASWDLCurrentDevices=0x095b322c memset=0x0804b7cc */
#include "CASWDLCurrentDevices.h"


CASWDLCurrentDevices::CASWDLCurrentDevices(CSwdlMutex *mutex)
    : m_lastNotification(0), m_defaultMode(0), m_mutex(mutex)
{
    m_notificationInterval = CASWDownloadCtrlDataContainer::instance()->mmiControl()->notificationInterval();
}

int CSwdlInflateDataMap::find(const unsigned &id) const
{
    return search(CSwdlInflateDataMapEntry(id, CSwdlInflateData()));
}
