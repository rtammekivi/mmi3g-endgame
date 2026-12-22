/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CWaveSetUpC1Ev=0x0854ebf4 _ZN10CWaveSetUpD1Ev=0x0854ec64 _ZN16CWaveSynthesizerC1Ev=0x0854ead4 _ZN16CWaveSynthesizerD1Ev=0x0854eb24 */
#include "CGWavePlayerDevImpl.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceWavePlayer __asm__("d_09cdfe90");
extern const char sIndexFailed[] __asm__("s_09555de8");
extern const char sRepeatCountFailed[] __asm__("s_09555e30");
extern const char sPulsTimeFailed[] __asm__("s_09555e80");
extern const char sPauseTimeFailed[] __asm__("s_09555ecc");

void CGWavePlayerDevImpl::sendMOSTSetUp(const CWaveSetUp &setUp)
{
    CHBTrace trace(&traceWavePlayer);
    m_nextSetUp = CWaveSetUp();
    int result = m_waveSetUp->setIndex(setUp.index());
    if (result == 1)
        result = m_waveSetUp->setRepeatCount(setUp.repeatCount());
    else
        trace.error(sIndexFailed, m_instanceId);
    if (result == 1)
        result = m_waveSetUp->setPulsTime(setUp.pulsTimeWord());
    else
        trace.error(sRepeatCountFailed, m_instanceId);
    if (result == 1)
        result = m_waveSetUp->setPauseTime(setUp.pauseTime());
    else
        trace.error(sPulsTimeFailed, m_instanceId);
    if (result == 1)
        m_waveSetUp->send();
    else
        trace.error(sPauseTimeFailed, m_instanceId);
}
