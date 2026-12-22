/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-cse-follow-jumps -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGWavePlayerDevImpl.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceWavePlayer __asm__("d_09cdfe90");
extern const char sNoSine[] __asm__("s_095560f0");
extern const char sNoSamplerate[] __asm__("s_09556134");
extern const char sSamplerateFailed[] __asm__("s_09556178");
extern const char sWaveFormFailed[] __asm__("s_095561d8");
extern const char sFrequencyFailed[] __asm__("s_09556238");

void CGWavePlayerDevImpl::sendMOSTWaveSynthSetUp(const CWaveSynthesizer &synthesizer)
{
    int result = 0;
    int invalid = 0;
    CHBTrace trace(&traceWavePlayer);
    if (synthesizer.sine() != 1) {
        trace.error(sNoSine, m_instanceId);
        invalid = 1;
        m_waveSynthesizer->setOpType(6);
        m_waveSynthesizer->setErrorInfo(0);
        m_waveSynthesizer->send();
    } else {
        result = m_waveSynthesizer->setWaveForm(0);
        if (result == 1) {
            switch (synthesizer.samplerate()) {
            case 11025:
                result = m_waveSynthesizer->setSamplerate(0);
                break;
            case 22050:
                result = m_waveSynthesizer->setSamplerate(1);
                break;
            case 44100:
                result = m_waveSynthesizer->setSamplerate(2);
                break;
            default:
                trace.error(sNoSamplerate, m_instanceId);
                invalid = 1;
                m_waveSynthesizer->setOpType(6);
                m_waveSynthesizer->setErrorInfo(1);
                m_waveSynthesizer->send();
                break;
            }
            if (!invalid) {
                if (result == 1)
                    result = m_waveSynthesizer->setFrequency(synthesizer.frequency());
                else
                    trace.error(sSamplerateFailed, m_instanceId);
            }
        } else {
            trace.error(sWaveFormFailed, m_instanceId);
        }
    }
    if ((result == 1) & !invalid)
        m_waveSynthesizer->send();
    else
        trace.error(sFrequencyFailed, m_instanceId);
}
