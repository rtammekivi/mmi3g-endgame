/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBObjectC2Ev=0x08075388 _ZN15CSGSpeechIOStubC2Ev=0x089c7ec8 _ZN22CAudioManagementClientC2Ev=0x08391a80 _ZN18CMostEventListenerC2Ev=0x080b44a4 _ZTV11CSGSpeechIO=0x0971d44c _ZN11CSGSpeechIOC1Ev=0x089c7d30 */
#include "CSGSpeechIO.h"

int speechIOInstance() __asm__("FUN_0897a61c");
CMostLogDevice *createSpeechIODevice(int instance, CMostEventListener *listener, int flags) __asm__("FUN_089c7c24");
extern const char audioManagementName[] __asm__("s_0971d5fc");

CSGSpeechIO::CSGSpeechIO()
{
    m_audioManagement = CSGAudioManagementProxy::attach(audioManagementName);
    m_device = createSpeechIODevice(speechIOInstance(), this, 0);
    CHBTrace trace(&speechIOTrace);
    m_device->connect();
    m_device->addListener(this);
    m_audioManagement->request(0xc0000005, this);
    m_audioManagement->request(0x80000000, this);
    m_audioManagement->request(0x80000003, this);
    m_audioManagement->request(0x80000001, this);
}
