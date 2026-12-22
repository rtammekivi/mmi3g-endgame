/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _Znwj=0x0807e738 _ZN9CHBObjectC2Ev=0x08075388 _ZN17CHBMOSTDeviceStubC2Ev=0x08c55ea4 _ZN12CMostSessionC1EPvS0_=0x089eda80 _ZN17CMicrophoneWriterC1EPKc=0x089d825c _ZN28CtemicmicrophoneserviceProxyC1EPKc=0x08fe384c _ZTV27Ctemicmicrophoneserviceimpl=0x097230d8 _ZN27CtemicmicrophoneserviceimplC1Ev=0x089d73cc */
#include "Ctemicmicrophoneserviceimpl.h"

const char *microphoneConnectionType() __asm__("FUN_0897a52c");
unsigned microphoneReaderPriority() __asm__("FUN_0897a540");
extern const char writerThread[] __asm__("s_09723108");
extern const char readerThread[] __asm__("s_0972311c");

Ctemicmicrophoneserviceimpl::Ctemicmicrophoneserviceimpl()
    : m_writer(0), m_reader(0)
{
    m_writer = new CMicrophoneWriter(writerThread);
    m_reader = new CtemicmicrophoneserviceProxy(readerThread);
    m_reader->setConnectionType(microphoneConnectionType());
    m_reader->setPriority(microphoneReaderPriority());
    m_session = new CMostSession(m_reader, m_writer);
}
