/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBObjectC2Ev=0x08075388 _ZN17CSGMicrophoneStubC2Ev=0x08fb55c8 _ZN18CMostEventListenerC2Ev=0x080b44a4 _ZN18CSGMicrophoneLevelC1Ehiit=0x08f73bf6 _ZN18CSGMicrophoneLevelD1Ev=0x08f73be8 _ZTV13CSGMicrophone=0x0971d148 _ZN13CSGMicrophoneC1Ev=0x089c74bc */
#include "CSGMicrophone.h"

CMostLogDevice *createMicrophoneDevice(int instance, CMostEventListener *listener, int flags) __asm__("FUN_089c73b0");

extern const char unknownMode[] __asm__("s_0971d2a0");

CSGMicrophone::CSGMicrophone()
{
    m_device = createMicrophoneDevice(1, this, 0);
    CHBTrace trace(&microphoneDeviceTrace);
    CSGMicrophoneStub::updateState(1);
    m_device->connect();
    m_device->addListener(this);
    CSGMicrophoneStub::updateState(2);
    CSGMicrophoneStub::updateAttenuation(0);
    CSGMicrophoneStub::updatePreProcessingMode(0);
    CSGMicrophoneStub::updateMatrix(2);
    CSGMicrophoneStub::updateLevel(CSGMicrophoneLevel(0, 0, 0, 0));
}

void CSGMicrophone::responseSwitchPreprocMode()
{
    CHBTrace trace(&microphoneDeviceTrace);
    switch (m_device->functions()->preProcessing.value()) {
    case 0:
        updatePreProcessingMode(0);
        break;
    case 1:
        updatePreProcessingMode(1);
        break;
    case 2:
        updatePreProcessingMode(2);
        break;
    case 3:
        updatePreProcessingMode(3);
        break;
    case 4:
        updatePreProcessingMode(4);
        break;
    case 5:
        updatePreProcessingMode(5);
        break;
    case 6:
        updatePreProcessingMode(6);
        break;
    case 7:
        updatePreProcessingMode(7);
        break;
    case 8:
        updatePreProcessingMode(8);
        break;
    case 9:
        updatePreProcessingMode(9);
        break;
    case 10:
        updatePreProcessingMode(10);
        break;
    case 11:
        updatePreProcessingMode(11);
        break;
    case 12:
        updatePreProcessingMode(12);
        break;
    case 13:
        updatePreProcessingMode(13);
        break;
    case 14:
        updatePreProcessingMode(14);
        break;
    case 15:
        updatePreProcessingMode(15);
        break;
    case 16:
        updatePreProcessingMode(16);
        break;
    case 17:
        updatePreProcessingMode(17);
        break;
    case 18:
        updatePreProcessingMode(18);
        break;
    case 19:
        updatePreProcessingMode(19);
        break;
    case 20:
        updatePreProcessingMode(20);
        break;
    case 21:
        updatePreProcessingMode(21);
        break;
    default:
        trace.warning(unknownMode, m_device->functions()->preProcessing.value());
        break;
    }
}

void CSGMicrophone::handleMatrixError()
{
    CHBTrace trace(&microphoneDeviceTrace);
    refreshState();
}

void CSGMicrophone::handleLevelError()
{
    CHBTrace trace(&microphoneDeviceTrace);
    refreshState();
}

void CSGMicrophone::handlePreprocModeError()
{
    CHBTrace trace(&microphoneDeviceTrace);
    refreshState();
}
