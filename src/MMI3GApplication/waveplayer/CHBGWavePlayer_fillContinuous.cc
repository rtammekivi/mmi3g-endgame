/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBGWavePlayer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceJob __asm__("d_09cdff00");
extern const char sLoopEndFailed[] __asm__("s_0955792c");
extern const char sLoopBodyFailed[] __asm__("s_09557984");
extern const char sLoopBeginFailed[] __asm__("s_095579dc");
extern const char sNoBuffer[] __asm__("s_09557a38");
extern const char sShortWrite[] __asm__("s_09557a74");
void *hbAlloc(unsigned size) __asm__("FUN_0807e3b0");
void hbFree(void *p, unsigned size) __asm__("FUN_0807e428");
void *hbMemset(void *p, int value, unsigned size) __asm__("FUN_0804b7cc");

int CHBGWavePlayer::fillContinous(int index)
{
    CHBTrace trace(&traceJob);
    int result = 0;
    if (index != INDEX_SYNTHESIZER) {
        result = m_config->isContinuous(index);
        if (result == 1) {
            result = fillStreamH(m_config->openLoopBegin(index), &m_loopBegin);
            if (result == 1) {
                result = fillStreamH(m_config->openLoopBody(index), &m_loopBody);
                if (result == 1) {
                    result = fillStreamH(m_config->openLoopEnd(index), &m_loopEnd);
                    if (!result)
                        trace.error(sLoopEndFailed, m_instanceId, index);
                } else {
                    trace.error(sLoopBodyFailed, m_instanceId, index);
                }
            } else {
                trace.error(sLoopBeginFailed, m_instanceId, index);
            }
        }
    } else {
        int size = m_synthesizer.samplerate() + m_synthesizer.samplerate();
        void *buffer = hbAlloc(size + 4);
        hbMemset(buffer, 0, size + 4);
        if (!buffer) {
            trace.error(sNoBuffer, m_instanceId);
        } else {
            synthesizer((short *)buffer, size, m_synthesizer.frequency(), m_synthesizer.samplerate());
            m_loopBody.rewind();
            m_loopBody.setSize(size);
            m_loopBody.m_position = 0;
            m_loopBody.m_writePos = 0;
            int count = m_loopBody.write(buffer, size + 1);
            if (count != size + 1) {
                trace.error(sShortWrite, m_instanceId, size + 1);
            } else {
                m_loopBody.rewind();
                result = 1;
            }
            if (buffer)
                hbFree(buffer, size + 4);
        }
    }
    return result;
}
