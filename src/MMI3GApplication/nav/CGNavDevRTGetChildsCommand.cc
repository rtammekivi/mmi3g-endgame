/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN16CGNavDevByteListC1Ev=0x08085636 _ZN16CGNavDevSegmentsC1Ev=0x080fe408 _ZN26CGNavDevRTGetChildsCommand10limitCountEv=0x08d8d8d0 _ZN26CGNavDevRTGetChildsCommand12processErrorERK15CGNavDevMessage=0x08d8d59c _ZN26CGNavDevRTGetChildsCommand13limitDistanceEv=0x08d8d928 _ZN26CGNavDevRTGetChildsCommand3setEiRK11CGSegmentIdRK16CGNavDevByteListi=0x08d8d9e4 _ZN26CGNavDevRTGetChildsCommand7executeEP15CGNavDevMachine=0x08d8d458 _ZN26CGNavDevRTGetChildsCommandC1EP27CGNavDevRTGetChildsListener=0x08d8d7f0 _ZN26CGNavDevRTGetChildsCommandC1Ev=0x08d8d78c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZTV26CGNavDevRTGetChildsCommand=0x09848198 */
#include "CGNavDevCtrl.h"
#include "CGNavDevRTGetChildsCommand.h"

extern const char s_gETCHILDSCallRTGetChildsCommandWithMaxSegDLevelSegIdHandle[] __asm__("s_09848228");
extern const char s_gETCHILDSReceivedErrorRTUpdateNode[] __asm__("s_09848280");
extern const CHBTraceInfo traceBaseCommandsCGNavDevRTGetChildsCommand __asm__("d_09d0f794");

CGNavDevRTGetChildsCommand::CGNavDevRTGetChildsCommand()
    : m_detailLevel(0), m_isRecursive(0), m_maximumSegments(-1), m_maximumDistance(-1), m_machine(0), m_listener(0), m_senderHandle(0), m_isLimited(0), m_requestHandle(0), m_isActive(0)
{
}

CGNavDevRTGetChildsCommand::CGNavDevRTGetChildsCommand(CGNavDevRTGetChildsListener *listener)
    : m_detailLevel(0), m_isRecursive(0), m_maximumSegments(-1), m_maximumDistance(-1), m_machine(0), m_listener(listener), m_senderHandle(0), m_isLimited(0), m_requestHandle(0), m_isActive(0)
{
}

void CGNavDevRTGetChildsCommand::execute(CGNavDevMachine *machine)
{
    CHBTrace trace(&traceBaseCommandsCGNavDevRTGetChildsCommand);
    CHBString text;
    if (trace.isEnabled(64))
        trace.debug(s_gETCHILDSCallRTGetChildsCommandWithMaxSegDLevelSegIdHandle, m_maximumSegments, m_detailLevel, m_segmentId.toString(text).c_str(), m_requestHandle);
    m_machine = machine;
    if (m_machine) {
        int count = m_maximumSegments;
        if (count > 0)
            count++;
        m_machine->observe(0xf70, 1);
        m_machine->controller()->device().requests().getSections(0, count, m_detailLevel, m_infoIds, m_segmentId, m_isRecursive ? 32 : 0, CGSegmentId());
        int handle;
        m_senderHandle = m_machine->controller()->device().requests().senderHandle(handle);
    }
}

int CGNavDevRTGetChildsCommand::processError(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceBaseCommandsCGNavDevRTGetChildsCommand);
    if (trace.isEnabled(64))
        trace.debug(s_gETCHILDSReceivedErrorRTUpdateNode);
    if (m_machine)
        m_machine->controller()->device().functions()->sections()->removeSession(message.data()->m_senderHandle);
    notifyError();
    return 1;
}

void CGNavDevRTGetChildsCommand::set(int detailLevel, const CGSegmentId &segmentId, const CGNavDevByteList &infoIds, int isRecursive)
{
    m_segmentId = segmentId;
    m_infoIds = infoIds;
    m_detailLevel = detailLevel;
    m_isRecursive = isRecursive;
    m_segments.clear();
    m_isActive = 1;
}

int CGNavDevRTGetChildsCommand::limitCount()
{
    if (m_maximumSegments >= 0 && m_segments.count() > m_maximumSegments) {
        while (m_maximumSegments < m_segments.count()) {
            m_segments.remove(m_segments.count() - 1, m_segments.count() - 1);
            m_isLimited = 1;
        }
        return 0;
    }
    return 1;
}

inline int CGNavDevRTGetChildsCommand::length()
{
    const CGRouteSegment &first = m_segments.at(0);
    const CGRouteSegment &last = m_segments.at(m_segments.count() - 1);
    const int to = last.remainingDistance();
    return first.distance() - to;
}
int CGNavDevRTGetChildsCommand::limitDistance()
{
    if (m_maximumDistance >= 0 && m_segments.count() > 0) {
        if (length() > m_maximumDistance) {
            while (m_segments.count() > 0 && length() > m_maximumDistance) {
                m_segments.remove(m_segments.count() - 1, m_segments.count() - 1);
                m_isLimited = 1;
            }
            return 0;
        } else {
            return 1;
        }
    }
    return 1;
}
