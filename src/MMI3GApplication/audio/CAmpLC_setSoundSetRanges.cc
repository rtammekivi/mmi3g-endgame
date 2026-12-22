/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAmplifier __asm__("d_09cd91b0");
extern const char msgValidRanges[] __asm__("s_0949840c");
extern const char msgNoMixer[] __asm__("s_09498578");
extern const char msgVolume[] __asm__("s_09498444");
extern const char msgBalance[] __asm__("s_09498464");
extern const char msgBass[] __asm__("s_09498484");
extern const char msgTreble[] __asm__("s_094984a0");
extern const char msgFader[] __asm__("s_094984bc");
extern const char msgSubwoofer[] __asm__("s_094984d8");
extern const char msgSurroundLevel[] __asm__("s_094984f8");
extern const char msgInputGainOffset[] __asm__("s_0949851c");
extern const char msgLevelCompensation[] __asm__("s_09498544");

enum { TRACE_DEBUG = 64 };

class CWordLevel {
public:
    int value() const __asm__("FUN_0809d3e4");

private:
    int m_0[6];
};

class CByteLevel {
public:
    int value() const __asm__("FUN_0809d178");

private:
    int m_0[6];
};

class CSoundRanges {
public:
    short volumeDefault() const { return m_volumeDefault.value(); }
    short volumeMinimum() const { return m_volumeMinimum.value(); }
    short volumeMaximum() const { return m_volumeMaximum.value(); }
    signed char balanceDefault() const { return m_balanceDefault.value(); }
    signed char balanceMinimum() const { return m_balanceMinimum.value(); }
    signed char balanceMaximum() const { return m_balanceMaximum.value(); }
    signed char bassDefault() const { return m_bassDefault.value(); }
    signed char bassMinimum() const { return m_bassMinimum.value(); }
    signed char bassMaximum() const { return m_bassMaximum.value(); }
    signed char trebleDefault() const { return m_trebleDefault.value(); }
    signed char trebleMinimum() const { return m_trebleMinimum.value(); }
    signed char trebleMaximum() const { return m_trebleMaximum.value(); }
    signed char faderDefault() const { return m_faderDefault.value(); }
    signed char faderMinimum() const { return m_faderMinimum.value(); }
    signed char faderMaximum() const { return m_faderMaximum.value(); }
    signed char subwooferDefault() const { return m_subwooferDefault.value(); }
    signed char subwooferMinimum() const { return m_subwooferMinimum.value(); }
    signed char subwooferMaximum() const { return m_subwooferMaximum.value(); }
    signed char surroundLevelDefault() const { return m_surroundLevelDefault.value(); }
    signed char surroundLevelMinimum() const { return m_surroundLevelMinimum.value(); }
    signed char surroundLevelMaximum() const { return m_surroundLevelMaximum.value(); }
    signed char inputGainOffsetDefault() const { return m_inputGainOffsetDefault.value(); }
    signed char inputGainOffsetMinimum() const { return m_inputGainOffsetMinimum.value(); }
    signed char inputGainOffsetMaximum() const { return m_inputGainOffsetMaximum.value(); }
    signed char levelCompensationDefault() const { return m_levelCompensationDefault.value(); }
    signed char levelCompensationMinimum() const { return m_levelCompensationMinimum.value(); }
    signed char levelCompensationMaximum() const { return m_levelCompensationMaximum.value(); }

private:
    int m_0[107];
    CWordLevel m_volumeDefault;
    CWordLevel m_volumeMinimum;
    CWordLevel m_volumeMaximum;
    CByteLevel m_balanceDefault;
    CByteLevel m_balanceMinimum;
    CByteLevel m_balanceMaximum;
    CByteLevel m_bassDefault;
    CByteLevel m_bassMinimum;
    CByteLevel m_bassMaximum;
    CByteLevel m_trebleDefault;
    CByteLevel m_trebleMinimum;
    CByteLevel m_trebleMaximum;
    CByteLevel m_faderDefault;
    CByteLevel m_faderMinimum;
    CByteLevel m_faderMaximum;
    CByteLevel m_subwooferDefault;
    CByteLevel m_subwooferMinimum;
    CByteLevel m_subwooferMaximum;
    CByteLevel m_surroundLevelDefault;
    CByteLevel m_surroundLevelMinimum;
    CByteLevel m_surroundLevelMaximum;
    CByteLevel m_inputGainOffsetDefault;
    CByteLevel m_inputGainOffsetMinimum;
    CByteLevel m_inputGainOffsetMaximum;
    CByteLevel m_levelCompensationDefault;
    CByteLevel m_levelCompensationMinimum;
    CByteLevel m_levelCompensationMaximum;
};

class CSoundSettingTable {
public:
    void setRange(int setting, short minimum, short maximum) __asm__("FUN_0837cd7c");
};

class CAmpLC {
public:
    void setSoundSetRanges() __asm__("FUN_0836f6a0");

private:
    int m_0[17];
    CSoundSettingTable *m_settings;
    int m_72[14];
    CSoundRanges *m_ranges;
    int m_132[34];
    int m_rangesReceived;
};

void CAmpLC::setSoundSetRanges()
{
    CHBTrace trace(&traceAmplifier);
    if (m_settings && m_rangesReceived == 1) {
        trace.info(msgValidRanges);
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgVolume, m_ranges->volumeDefault(), m_ranges->volumeMinimum(),
                        m_ranges->volumeMaximum());
        m_settings->setRange(0, m_ranges->volumeMinimum(), m_ranges->volumeMaximum());
        m_settings->setRange(1, m_ranges->volumeMinimum(), m_ranges->volumeMaximum());
        m_settings->setRange(2, m_ranges->volumeMinimum(), m_ranges->volumeMaximum());
        m_settings->setRange(21, m_ranges->volumeMinimum(), m_ranges->volumeMaximum());
        m_settings->setRange(22, m_ranges->volumeMinimum(), m_ranges->volumeMaximum());
        m_settings->setRange(31, m_ranges->volumeMinimum(), m_ranges->volumeMaximum());
        m_settings->setRange(32, m_ranges->volumeMinimum(), m_ranges->volumeMaximum());
        m_settings->setRange(26, m_ranges->volumeMinimum(), m_ranges->volumeMaximum());
        m_settings->setRange(27, m_ranges->volumeMinimum(), m_ranges->volumeMaximum());
        m_settings->setRange(28, m_ranges->volumeMinimum(), m_ranges->volumeMaximum());
        m_settings->setRange(29, m_ranges->volumeMinimum(), m_ranges->volumeMaximum());
        m_settings->setRange(25, m_ranges->volumeMinimum(), m_ranges->volumeMaximum());
        m_settings->setRange(24, m_ranges->volumeMinimum(), m_ranges->volumeMaximum());
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgBalance, m_ranges->balanceDefault(), m_ranges->balanceMinimum(),
                        m_ranges->balanceMaximum());
        m_settings->setRange(3, m_ranges->balanceMinimum(), m_ranges->balanceMaximum());
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgBass, m_ranges->bassDefault(), m_ranges->bassMinimum(),
                        m_ranges->bassMaximum());
        m_settings->setRange(5, m_ranges->bassMinimum(), m_ranges->bassMaximum());
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgTreble, m_ranges->trebleDefault(), m_ranges->trebleMinimum(),
                        m_ranges->trebleMaximum());
        m_settings->setRange(6, m_ranges->trebleMinimum(), m_ranges->trebleMaximum());
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgFader, m_ranges->faderDefault(), m_ranges->faderMinimum(),
                        m_ranges->faderMaximum());
        m_settings->setRange(4, m_ranges->faderMinimum(), m_ranges->faderMaximum());
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgSubwoofer, m_ranges->subwooferDefault(), m_ranges->subwooferMinimum(),
                        m_ranges->subwooferMaximum());
        m_settings->setRange(7, m_ranges->subwooferMinimum(), m_ranges->subwooferMaximum());
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgSurroundLevel, m_ranges->surroundLevelDefault(), m_ranges->surroundLevelMinimum(),
                        m_ranges->surroundLevelMaximum());
        m_settings->setRange(8, m_ranges->surroundLevelMinimum(),
                             m_ranges->surroundLevelMaximum());
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgInputGainOffset, m_ranges->inputGainOffsetDefault(), m_ranges->inputGainOffsetMinimum(),
                        m_ranges->inputGainOffsetMaximum());
        m_settings->setRange(13, m_ranges->inputGainOffsetMinimum(),
                             m_ranges->inputGainOffsetMaximum());
        m_settings->setRange(33, m_ranges->inputGainOffsetMinimum(),
                             m_ranges->inputGainOffsetMaximum());
        m_settings->setRange(34, m_ranges->inputGainOffsetMinimum(),
                             m_ranges->inputGainOffsetMaximum());
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgLevelCompensation, m_ranges->levelCompensationDefault(), m_ranges->levelCompensationMinimum(),
                        m_ranges->levelCompensationMaximum());
        m_settings->setRange(9, m_ranges->levelCompensationMinimum(),
                             m_ranges->levelCompensationMaximum());
    } else {
        trace.info(msgNoMixer);
    }
}
