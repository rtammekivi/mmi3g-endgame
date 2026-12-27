/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBGWavePlayer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceJob __asm__("d_09cdff00");
extern const char sNoContinuousData[] __asm__("s_09558ac4");
extern const char sIncompatibleSamplerate[] __asm__("s_09558b18");
extern const char sNotAllocated[] __asm__("s_09558b64");
extern const char sInvalidIndex[] __asm__("s_09558bbc");

enum { VALID, INVALID_INDEX, INVALID_PAUSE_TIME = 4 };

static inline CHBWaveConfig *configOf(CHBWaveConfig *const &config)
{
    return config;
}

int CHBGWavePlayer::validate(CWaveSetUp &setUp)
{
    CHBTrace trace(&traceJob);
    int result;
    const int index = setUp.index();
    if (isValidIndex(setUp.index())) {
        int samplerate = m_config->samplerate(index);
        if (m_pcm) {
            const SWaveLimits &limits = m_limits;
            if (samplerate <= limits.m_maxRate && samplerate >= limits.m_minRate) {
                setUp.clearPulsTime();
                result = VALID;
                if (setUp.pauseTime() == 0) {
                    if (configOf(m_config)->isContinuous(index) != 1) {
                        trace.error(sNoContinuousData, index);
                        result = INVALID_PAUSE_TIME;
                    }
                }
            } else {
                trace.error(sIncompatibleSamplerate, setUp.index());
                result = INVALID_INDEX;
            }
        } else {
            trace.info(sNotAllocated, m_instanceId);
            setUp.clearPulsTime();
            if (setUp.pauseTime() != 0) {
                result = VALID;
            } else {
                result = VALID;
                if (m_config->isContinuous(index) != 1) {
                    trace.error(sNoContinuousData, index);
                    result = INVALID_PAUSE_TIME;
                }
            }
        }
    } else {
        trace.error(sInvalidIndex, setUp.index());
        result = INVALID_INDEX;
    }
    return result;
}
