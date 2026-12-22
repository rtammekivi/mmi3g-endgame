/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBGWavePlayer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceJob __asm__("d_09cdff00");
extern const char sAllocateDeInitFailed[] __asm__("s_0955892c");
extern const char sInitFailed[] __asm__("s_09558980");
extern const char sInitDeInitFailed[] __asm__("s_095589bc");
extern const char sDeInitFailed[] __asm__("s_09558a0c");
extern const char sNotOpen[] __asm__("s_09558a48");
extern const char sNoSetting[] __asm__("s_09558a8c");

enum { SYNTHESIZER_SAMPLERATE = 44100, SYNTHESIZER_FRAGMENT_SIZE = 1024 };

void CHBGWavePlayer::getSetUp(CWaveSetUp &setUp)
{
    m_setUpMutex.lock();
    setUp = *m_setUp;
    m_setUpMutex.unlock();
}

bool CHBGWavePlayer::allocateDevice()
{
    CHBTrace trace(&traceJob);
    bool done = initDevice(m_config->defaultSamplerate(), 0);
    if (!done && !deallocate())
        trace.error(sAllocateDeInitFailed, m_instanceId);
    return done;
}

void CHBGWavePlayer::setUp(const CWaveSetUp &setUp)
{
    CHBTrace trace(&traceJob);
    if (m_pcm) {
        int samplerate;
        if (setUp.index() != INDEX_SYNTHESIZER)
            samplerate = m_config->samplerate(setUp.index());
        else
            samplerate = m_synthesizer.samplerate();
        if (m_limits.m_samplerate != samplerate) {
            if (deallocate()) {
                if (!initDevice(samplerate, 0)) {
                    trace.error(sInitFailed, m_instanceId);
                    if (!deallocate())
                        trace.error(sInitDeInitFailed, m_instanceId);
                }
            } else {
                trace.error(sDeInitFailed, m_instanceId);
            }
        }
    } else {
        trace.warning(sNotOpen, m_instanceId);
        trace.warning(sNoSetting, m_instanceId);
    }
    m_setUpMutex.lock();
    *m_setUp = setUp;
    m_setUpMutex.unlock();
}

void CHBGWavePlayer::setUp(CWaveSynthesizer &synthesizer)
{
    CHBTrace trace(&traceJob);
    if (m_pcm) {
        synthesizer.setSamplerate(SYNTHESIZER_SAMPLERATE);
        if (m_limits.m_samplerate != SYNTHESIZER_SAMPLERATE ||
            m_limits.m_fragmentSize != SYNTHESIZER_FRAGMENT_SIZE || m_limits.m_fragmentCount != 1) {
            if (deallocate()) {
                if (!initDevice(SYNTHESIZER_SAMPLERATE, 1)) {
                    trace.error(sInitFailed, m_instanceId);
                    if (!deallocate())
                        trace.error(sInitDeInitFailed, m_instanceId);
                }
            } else {
                trace.error(sDeInitFailed, m_instanceId);
            }
        }
    } else {
        trace.warning(sNotOpen, m_instanceId);
        trace.warning(sNoSetting, m_instanceId);
    }
    m_setUpMutex.lock();
    m_synthesizer = synthesizer;
    m_setUpMutex.unlock();
}
