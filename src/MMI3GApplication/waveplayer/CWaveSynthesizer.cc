/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CWaveSetUp.h"

CWaveSynthesizer &CWaveSynthesizer::operator=(const CWaveSynthesizer &other)
{
    if (this != &other) {
        m_sine = other.m_sine;
        m_samplerate = other.m_samplerate;
        m_frequency = other.m_frequency;
    }
    return *this;
}
