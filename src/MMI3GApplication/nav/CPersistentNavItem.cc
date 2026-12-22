/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN17CInterfaceVersionC1Eii=0x08084d62 _ZN17CInterfaceVersionD1Ev=0x08084da2 _ZN18CPersistentNavItemC2EiRK17CInterfaceVersioniiPv=0x085236bc _ZTV22CPersistentNavSettings=0x09562cdc _ZN22CPersistentNavSettingsC1EPv=0x0856d734 _ZTV21CPersistentNavOptions=0x09562cec _ZN21CPersistentNavOptionsC1EPv=0x0856d83c _ZTV19CPersistentNavVoice=0x09562cfc _ZN19CPersistentNavVoiceC1EPv=0x0856d944 _ZTV21CPersistentNavDisplay=0x09562d0c _ZN21CPersistentNavDisplayC1EPv=0x0856da4c _ZTV21CPersistentNavTraffic=0x09562d1c _ZN21CPersistentNavTrafficC1EPv=0x0856db54 _ZTV19CPersistentNavState=0x09562d2c _ZN19CPersistentNavStateC1EPv=0x0856dc5c */
#include "CPersistentNavItem.h"

CPersistentNavSettings::CPersistentNavSettings(void *storage) : CPersistentNavItem(1, CInterfaceVersion(1, 0), 0, 3, storage), m_value(0) {}

CPersistentNavOptions::CPersistentNavOptions(void *storage) : CPersistentNavItem(2, CInterfaceVersion(1, 0), 0, 3, storage), m_value(0) {}

CPersistentNavVoice::CPersistentNavVoice(void *storage) : CPersistentNavItem(3, CInterfaceVersion(1, 0), 0, 3, storage), m_value(0) {}

CPersistentNavDisplay::CPersistentNavDisplay(void *storage) : CPersistentNavItem(4, CInterfaceVersion(1, 0), 0, 3, storage), m_value(0) {}

CPersistentNavTraffic::CPersistentNavTraffic(void *storage) : CPersistentNavItem(5, CInterfaceVersion(1, 0), 0, 3, storage), m_value(0) {}

CPersistentNavState::CPersistentNavState(void *storage) : CPersistentNavItem(6, CInterfaceVersion(1, 0), 0, 3, storage), m_value(0) {}
