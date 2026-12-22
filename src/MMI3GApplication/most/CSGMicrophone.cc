/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBObjectC2Ev=0x08075388 _ZN17CSGMicrophoneStubC2Ev=0x08fb55c8 _ZN18CMostEventListenerC2Ev=0x080b44a4 _ZN18CSGMicrophoneLevelC1Ehiit=0x08f73bf6 _ZN18CSGMicrophoneLevelD1Ev=0x08f73be8 _ZTV13CSGMicrophone=0x0971d148 _ZN13CSGMicrophoneC1Ev=0x089c74bc */
#include "CSGMicrophone.h"

CMostLogDevice *createMicrophoneDevice(int instance, CMostEventListener *listener, int flags) __asm__("FUN_089c73b0");

CSGMicrophone::CSGMicrophone()
{
    m_device = createMicrophoneDevice(1, this, 0);
    CHBTrace trace(&microphoneDeviceTrace);
    CSGMicrophoneStub::updateState(1);
    m_device->connect();
    m_device->addListener(this);
    CSGMicrophoneStub::updateState(2);
    CSGMicrophoneStub::updateAttenuation(0);
    CSGMicrophoneStub::updateMatrix(0);
    CSGMicrophoneStub::updatePreProcessingMode(2);
    CSGMicrophoneStub::updateLevel(CSGMicrophoneLevel(0, 0, 0, 0));
}
