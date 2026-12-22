/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CHBDebugClientC2Ev=0x08075388 _ZN14CHBDebugClientD2Ev=0x080753b4 _ZN13CLogDevClientC2Ev=0x080b44a4 _ZN13CLogDevClientD2Ev=0x080b43a4 _ZN30CSPHInfotainmentRecorderClientC2Ev=0x0917edb4 _ZN30CSPHInfotainmentRecorderClientD2Ev=0x0917edd8 _ZN15CIRCLogFileListC1Ei=0x088f7d60 _ZN15CIRCLogFileListD1Ev=0x088f7b20 _ZN15CIRCLogTransferC1Ev=0x088f78d4 _ZN12CDiagBusDataD1Ev=0x0807d524 _ZN12CIRCPresCtrlC1EP19CSPHPersistenceStub=0x088f88e4 _ZN12CIRCPresCtrlD1Ev=0x088f7c70 _ZN12CIRCPresCtrlD0Ev=0x088f7b60 _ZTV12CIRCPresCtrl=0x096b35c0 _ZdlPv=0x0807e414 */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceConstructor __asm__("d_09d0308c");
extern const char textNoRecorder[] __asm__("s_096b3ae4");
extern const char recorderName[] __asm__("s_096b373c");

CIRCPresCtrl::CIRCPresCtrl(CSPHPersistenceStub *stub)
    : m_stub(stub),
      m_device(CIRCLogDevice::create(1, this, 0)),
      m_recorder(CSPHInfotainmentRecorderBroker::attach(recorderName)),
      m_status(4),
      m_state(0),
      m_files(0),
      m_triggersValid(0)
{
    CHBTrace trace(&traceConstructor);
    if (m_recorder == 0)
        trace.error(textNoRecorder);
    m_deviceId = 0;
    m_functionId = 0;
    requestTriggers();
}
