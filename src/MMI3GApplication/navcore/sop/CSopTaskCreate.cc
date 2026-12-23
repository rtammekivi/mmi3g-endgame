/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CSopTaskC1Ev=0x08edeee4 _ZTV8CSopTask=0x094666a8 _ZN12CISPosKernelC1EP14CPosHypothesesP11SPosHistory=0x08edf6a8 _ZN11SPosHistoryC1EP12CISPosKernelP14CPosHypotheses=0x08eecddc _ZN18CPosHypothesesDataC1Ev=0x08ee5124 _ZN12CPosDatabaseC1Ev=0x08ee28b4 _ZN10CPosOutputC1Ev=0x08ee0e70 _ZN11CPosHeadingC1EP14CPosHypotheses=0x08eed9bc _ZN12CPosMessagesC1Ev=0x08ee211a _ZN8CPosDemoC1Ev=0x08ee760c _ZN11CPosSensorsC1Ev=0x08ef05f4 _ZN10CPosWriterC1Ev=0x08ede640 _ZN9CPosTraceC1EP13STraceChannel=0x08edeebc _ZN7CPosLogC1Ev=0x08f33f6c */
#include "CSopTask.h"

CSopTask::CSopTask()
    : m_distance(0), m_debugLevel(0), m_unknown12(0), m_kernel(&m_hypotheses, &m_history),
      m_history(&m_kernel, &m_hypotheses), m_heading(&m_hypotheses), m_isFirst(1), m_isDatabaseClosed(0),
      m_writer(&m_writerData), m_isForced(0), m_trace(&tracePosRestart)
{
}
