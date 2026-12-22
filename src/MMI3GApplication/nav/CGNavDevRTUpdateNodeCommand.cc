/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN16CNavSectionInfosC1Ev=0x08e37294 _ZN16CNavSectionInfosD1Ev=0x08e37938 _ZN27CGNavDevRTUpdateNodeCommand14processMessageERK15CGNavDevMessage=0x08d8defc _ZN27CGNavDevRTUpdateNodeCommand7executeEP15CGNavDevMachine=0x08d8dde0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevRTUpdateNodeCommand.h"

extern const char s_uPDTNODECallRTUpdateNodeWithSegIdHandle[] __asm__("s_098483e8");
extern const char s_uPDTNODEReceivedNode[] __asm__("s_09848420");
extern const CHBTraceInfo traceBaseCommandsCGNavDevRTUpdateNodeCommand __asm__("d_09d0f7a0");

void CGNavDevRTUpdateNodeCommand::execute(CGNavDevMachine *machine)
{
    CHBTrace trace(&traceBaseCommandsCGNavDevRTUpdateNodeCommand);
    CHBString text;
    if (trace.isEnabled(64))
        trace.debug(s_uPDTNODECallRTUpdateNodeWithSegIdHandle, m_segmentId.toString(text).c_str(), m_requestHandle);
    m_machine = machine;
    if (m_machine) {
        m_machine->observe(0xf70, 1);
        m_machine->controller()->device().requests().getSections(0, 1, 16, m_infoIds, m_segmentId, 0, CGSegmentId());
        int handle;
        m_senderHandle = m_machine->controller()->device().requests().senderHandle(handle);
    }
}

int CGNavDevRTUpdateNodeCommand::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceBaseCommandsCGNavDevRTUpdateNodeCommand);
    int result = 0;
    int options = 0;
    CNavSectionInfos sections;
    if (m_machine) {
        m_machine->controller()->device().requests().sections(m_senderHandle, result, options, sections, 1);
        extractSectionInfo(sections.at(0), m_infoIds, m_segment);
        m_machine = 0;
    }
    if (trace.isEnabled(64))
        trace.debug(s_uPDTNODEReceivedNode, m_segment.toString().c_str());
    notify();
    return 1;
}
