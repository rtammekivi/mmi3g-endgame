/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN20CMapTimeSettingsBaseD2Ev=0x00000000 _ZN20CMapTimeSettingsBaseC2Ev=0x0905fdd0 _ZN24CMapTimeSettingsObserverD2Ev=0x00000000 _ZN24CMapTimeSettingsObserverC2Ev=0x085690b4 _ZN22CMapTimeSettingsMapperD1Ev=0x00000001 _ZN22CMapTimeSettingsClientD1Ev=0x00000002 _ZTV19MapPresTimeSettings=0x09561748 _ZN19MapPresTimeSettingsC1EP24CMapTimeSettingsListenerRK9CHBString=0x0856916c _ZN22CMapTimeSettingsMapperC1ERK9CHBStringP24CMapTimeSettingsObserver=0x0856dd5c _ZN22CMapTimeSettingsClientC1ERK9CHBStringP22CMapTimeSettingsMapper=0x08523eb4 */
#include "MapPresTimeSettings.h"

MapPresTimeSettings::MapPresTimeSettings(CMapTimeSettingsListener *listener, const CHBString &name)
    : m_mapper(name, this), m_client(name, &m_mapper), m_listener(listener)
{
    setReady(0);
}
