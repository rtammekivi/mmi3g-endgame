/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/usb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CSGMicrophoneSource.h"

extern const CHBTraceInfo traceRegisterAudio __asm__("d_09d08c70");
extern const char registerSourceText[] __asm__("s_0971d4ac");
extern const char registerSinkText[] __asm__("s_0971d4e4");
unsigned speechSourceTotal() __asm__("FUN_0897a682");
int speechSourceAt(unsigned char index) __asm__("FUN_0897a694");
unsigned speechSourceNumber(int source) __asm__("FUN_0897a6fc");
unsigned speechSinkTotal() __asm__("FUN_0897a634");
int speechSinkAt(unsigned char index) __asm__("FUN_0897a644");
unsigned speechSinkNumber(int sink) __asm__("FUN_0897a664");

void CSGMicrophone::registerAudio()
{
    CHBTrace trace(&traceRegisterAudio);
    int source = -2;
    int sink = -2;
    unsigned char i;
    if (m_device->isConnected() == 1) {
        int validity = m_audioManagement->getAvailableValidity();
        int available = m_audioManagement->getAvailable();
        int valid = validity == 2;
        int ready = available == 1;
        if (valid & ready) {
            i = 1;
            while (i <= speechSourceTotal()) {
                source = speechSourceAt(i);
                unsigned number = speechSourceNumber(source);
                trace.info(registerSourceText, source, number);
                m_audioManagement->registerSource(source, m_device->getFBlockId(), m_device->getInstanceId(), number);
                i++;
            }
            i = 1;
            while (i <= speechSinkTotal()) {
                sink = speechSinkAt(i);
                unsigned number = speechSinkNumber(sink);
                trace.info(registerSinkText, sink, number);
                m_audioManagement->registerSink(sink, m_device->getFBlockId(), m_device->getInstanceId(), number);
                i++;
            }
        }
    }
}
