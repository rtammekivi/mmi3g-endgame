/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAmpLC __asm__("d_09cd91a4");
extern const CHBTraceInfo traceAmpLCTimer __asm__("d_09cd91b0");
extern const char msgStatusLowPassFilter[] __asm__("s_094973cc");
extern const char msgStatusTreble[] __asm__("s_094973ec");
extern const char msgStatusBass[] __asm__("s_09497404");
extern const char msgStatusChangeVolume[] __asm__("s_09497380");
extern const char msgResultSoundMode[] __asm__("s_09497538");
extern const char msgResultLinearFade[] __asm__("s_09497470");
extern const char msgResultLinearFadeNoMixer[] __asm__("s_0949748c");
extern const char msgTimeoutMissingFadeIn[] __asm__("s_094983e8");
extern const char msgStopMissingFadeIn[] __asm__("s_094983c8");
extern const char msgTransmissionError[] __asm__("s_09498384");

struct CAudioMixer {
    void ResultSoundMode() __asm__("FUN_0837a584");
    void ResultLinearFade() __asm__("FUN_0837a3ec");
    void missingFadeInDetectionTimeout() __asm__("FUN_0837981c");
};

struct CAmpMixerLink {
    int m_0;
    CAudioMixer *m_mixer;
};

struct CHBTimer {
    void stop() __asm__("FUN_08094a38");
};

class CAmpLC {
public:
    void StatusLowPassFilter() __asm__("FUN_0836ddd4");
    void StatusTreble() __asm__("FUN_0836de28");
    void StatusBass() __asm__("FUN_0836de7c");
    void StatusChangeVolume() __asm__("FUN_0836dcd0");
    void ResultSoundMode() __asm__("FUN_0836df84");
    void ResultLinearFade() __asm__("FUN_0836ded0");
    void TimeoutMissingFadeInTimer() __asm__("FUN_0836f608");
    void stopMissingFadeInTimer() __asm__("FUN_0836f5b8");
    void transmissionError() __asm__("FUN_0836f510");
    int update() __asm__("FUN_08382d58");

private:
    char m_pad0[52];
    CHBTimer m_missingFadeInTimer;
    char m_pad35[11];
    CAmpMixerLink m_link;
    char m_pad48[120];
    int m_c0;
    int m_c4;
    int m_c8;
    char m_pad_cc[12];
    int m_d8;
    char m_pad_dc[0x28];
    int m_104;
};

void CAmpLC::StatusLowPassFilter()
{
    CHBTrace trace(&traceAmpLC);
    trace.info(msgStatusLowPassFilter);
    m_d8 = 0;
    update();
}

void CAmpLC::StatusTreble()
{
    CHBTrace trace(&traceAmpLC);
    trace.info(msgStatusTreble);
    m_c8 = 0;
    update();
}

void CAmpLC::StatusBass()
{
    CHBTrace trace(&traceAmpLC);
    trace.info(msgStatusBass);
    m_c4 = 0;
    update();
}

void CAmpLC::StatusChangeVolume()
{
    CHBTrace trace(&traceAmpLC);
    trace.info(msgStatusChangeVolume);
    m_104 = 0;
    m_c0 = 0;
    update();
}

void CAmpLC::ResultSoundMode()
{
    CHBTrace trace(&traceAmpLC);
    trace.info(msgResultSoundMode);
    if (m_link.m_mixer)
        m_link.m_mixer->ResultSoundMode();
}

void CAmpLC::ResultLinearFade()
{
    CHBTrace trace(&traceAmpLC);
    trace.info(msgResultLinearFade);
    if (m_link.m_mixer)
        m_link.m_mixer->ResultLinearFade();
    else
        trace.info(msgResultLinearFadeNoMixer);
}

void CAmpLC::TimeoutMissingFadeInTimer()
{
    CHBTrace trace(&traceAmpLCTimer);
    trace.error(msgTimeoutMissingFadeIn);
    if (m_link.m_mixer)
        m_link.m_mixer->missingFadeInDetectionTimeout();
}

void CAmpLC::stopMissingFadeInTimer()
{
    CHBTrace trace(&traceAmpLCTimer);
    trace.info(msgStopMissingFadeIn);
    m_missingFadeInTimer.stop();
}

void CAmpLC::transmissionError()
{
    CHBTrace trace(&traceAmpLCTimer);
    trace.info(msgTransmissionError);
}
