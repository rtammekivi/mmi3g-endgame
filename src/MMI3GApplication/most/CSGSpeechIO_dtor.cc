/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN9CHBObjectD2Ev=0x080753b4 _ZN15CSGSpeechIOStubD2Ev=0x089c7ef4 _ZN22CAudioManagementClientD2Ev=0x08391aa4 _ZN18CMostEventListenerD2Ev=0x080b43a4 _ZTV11CSGSpeechIO=0x0971d44c _ZN11CSGSpeechIOD1Ev=0x089c7ac0 _ZN11CSGSpeechIOD0Ev=0x089c7a04 */
#include "CSGSpeechIO.h"

extern const char audioManagementName[] __asm__("s_0971d5fc");
extern const char registerSourceText[] __asm__("s_0971d4ac");
extern const char registerSinkText[] __asm__("s_0971d4e4");

void CSGSpeechIO::registerDevices()
{
    CHBTrace trace(&speechIOTrace);
    int source = -2;
    int sink = -2;
    if (m_device->isConnected() == 1) {
        if (m_audioManagement->isReady()) {
            unsigned char i = 1;
            while (i <= speechIOSourceCount()) {
                source = speechIOSource(i);
                int number = speechIOSourceNumber(source);
                trace.info(registerSourceText, source, number);
                m_audioManagement->registerSource(source, m_device->block(), m_device->instance(), number);
                i++;
            }
            i = 1;
            while (i <= speechIOSinkCount()) {
                sink = speechIOSink(i);
                int number = speechIOSinkNumber(sink);
                trace.info(registerSinkText, sink, number);
                m_audioManagement->registerSink(sink, m_device->block(), m_device->instance(), number);
                i++;
            }
        }
    }
}

CSGSpeechIO::~CSGSpeechIO()
{
    CSGAudioManagementProxy::detach(audioManagementName);
    m_device->release(this);
}
