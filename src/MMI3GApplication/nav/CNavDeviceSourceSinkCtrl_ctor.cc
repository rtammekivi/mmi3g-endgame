/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV24CNavDeviceSourceSinkCtrl=0x0940cf88 _ZN24CNavDeviceSourceSinkCtrlC1Ei=0x081c4a18 _ZN24CNavDeviceSourceSinkCtrlD1Ev=0x081c4984 _ZN24CNavDeviceSourceSinkCtrlD0Ev=0x081c48d0 _ZN24CNavDeviceSourceSinkCtrl12processEventERK10CMostEvent=0x081c3f24 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBObjectC2Ev=0x08075388 _ZN23CMostNotificationClientC2Ev=0x08c55ea4 _ZN16CMostEventClientC2Ev=0x08182f60 _ZN17CNavSyncSourceMapC1ERK9CHBStringhi=0x081c46a4 _ZN20CNavSyncDeviceConfigC1EiPKciRK14CSyncSourceMap=0x081c4e30 _ZN11CSyncDeviceC1ERK17CSyncDeviceConfig=0x081cb2ac */
#include "CNavDeviceSourceSinkCtrl.h"

extern const char proxyName[] __asm__("s_0940d0a8");

CNavDeviceSourceSinkCtrl::CNavDeviceSourceSinkCtrl(int instance)
    : m_sources(CHBString(sourceName()), 1, 2), m_config(instance, proxyName, 0, m_sources), m_device(m_config), m_activeDevice(&m_device), m_state(0), m_fblock(getNavigationFblock(instance, this, 0))
{
    CNavPowerProperty &property = m_fblock->sourceActivity();
    property.setVolume(1);
    property.setMute(0);
    property.send();
}
