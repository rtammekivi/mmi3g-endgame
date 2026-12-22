/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBGWavePlayer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceData __asm__("d_09cdfee8");
extern const char sNoBuffer[] __asm__("s_095576ac");
extern const char sSilenceShort[] __asm__("s_095576dc");

void *hbMemcpy(void *dst, const void *src, unsigned size) __asm__("FUN_08049910");
double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");

inline double sin(double angle)
{
    return _Sin(angle, 0);
}

void CHBGWavePlayer::synthesizer(short *buffer, int size, unsigned frequency, unsigned samplerate)
{
    CHBTrace trace(&traceData);
    if (buffer) {
        double rate = samplerate / 100.0;
        double period = (int)frequency / 100.0 / rate;
        double amplitude = 32765.0;
        short sample = 0;
        hbMemcpy(buffer, &sample, 2);
        buffer++;
        for (int i = 2; i < size; i += 2) {
            sample = (int)(sin(2.0 * period * (i >> 1) * 3.14159265358979323846) * amplitude);
            hbMemcpy(buffer, &sample, 2);
            buffer++;
        }
    } else {
        trace.error(sNoBuffer, m_instanceId);
    }
}

void CHBGWavePlayer::createSilence(unsigned short pauseTime)
{
    CHBTrace trace(&traceData);
    unsigned size = pauseTime * m_limits.m_samplerate / 1000u * 2;
    m_silence.clear();
    unsigned written = m_silence.fill(0, size);
    if (written < size)
        trace.error(sSilenceShort, m_instanceId);
    m_silence.setSize(written);
    m_silenceTime = pauseTime;
}
