/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/usb */
/* asmtree-syms: _ZN17CSGMicrophoneBaseD2Ev=0x080753b4 _ZN17CSGMicrophoneStubD2Ev=0x089c7ef4 _ZN24CAudioManagementListenerD2Ev=0x08391aa4 _ZN25CMicrophoneDeviceListenerD2Ev=0x080b43a4 _ZN13CSGMicrophoneD1Ev=0x089c7ac0 _ZN13CSGMicrophoneD0Ev=0x089c7a04 _ZTV13CSGMicrophone=0x0971d44c _ZdlPv=0x0807e414 */
#include "CSGMicrophoneSource.h"

CSGMicrophone::~CSGMicrophone()
{
    CAudioManagementProxy::releaseProxy(audioRoleName);
    m_device->removeListener(this);
}
