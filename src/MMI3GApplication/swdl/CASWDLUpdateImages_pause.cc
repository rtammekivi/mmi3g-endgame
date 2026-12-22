/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo s_pauseTrace __asm__("d_09ce5710");
extern const char s_paused[] __asm__("s_095cc63c");

class CASWDLUpdateProcess {
public:
    void pause() __asm__("FUN_086db000");

private:
    void setStep(int step) __asm__("FUN_086dafb4");

    int m_process[8];
    int m_step;
    int m_pausedStep;
    unsigned m_written;
    int m_state[10];
    unsigned m_flashAddress;
    int m_buffers[4];
    unsigned m_position;
    unsigned m_pending;
};

void CASWDLUpdateProcess::pause()
{
    CHBTrace trace(&s_pauseTrace);
    if (int isRunning = m_step != 0 && m_step != 6) {
        if (m_step != 7) {
            m_pausedStep = m_step;
            setStep(7);
        }
        m_written = m_position - m_pending;
        trace.info(s_paused, m_pausedStep, m_step, m_written, m_pending, m_position, m_flashAddress);
    }
}
