/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAudioManager __asm__("d_09cd9550");
extern unsigned audioChannelCount __asm__("d_094990e4");
extern const char msgHMIVolumeRange[] __asm__("s_094e16a8");
extern const char msgHMIInputGainOffsetRange[] __asm__("s_094e16dc");
extern const char msgVolPlayRange[] __asm__("s_094e1718");
extern const char msgVolEntAPSRange[] __asm__("s_094e1748");
extern const char msgVolEntNAVRange[] __asm__("s_094e177c");

struct CAudioSettings {
    void requestRange(unsigned index, int from, int a, int to, int b) __asm__("FUN_0837cdb4");
};

class CAudioManager {
public:
    void getHMIVolumeRange(unsigned index, int a, int b) __asm__("FUN_083809ec");
    void getHMIInputGainOffsetRange(unsigned index, int a, int b) __asm__("FUN_08380a68");
    void getVolPlayRange(unsigned index, int a, int b) __asm__("FUN_08380ae4");
    void getVolEntAPSRange(unsigned index, int a, int b) __asm__("FUN_08380b60");
    void getVolEntNAVRange(unsigned index, int a, int b) __asm__("FUN_08380bdc");

private:
    char m_0[20];
    CAudioSettings *m_settings;
};

void CAudioManager::getHMIVolumeRange(unsigned index, int a, int b)
{
    CHBTrace trace(&traceAudioManager);
    if (audioChannelCount > index)
        m_settings->requestRange(index, 31, a, 32, b);
    else
        trace.error(msgHMIVolumeRange);
}

void CAudioManager::getHMIInputGainOffsetRange(unsigned index, int a, int b)
{
    CHBTrace trace(&traceAudioManager);
    if (audioChannelCount > index)
        m_settings->requestRange(index, 33, a, 34, b);
    else
        trace.error(msgHMIInputGainOffsetRange);
}

void CAudioManager::getVolPlayRange(unsigned index, int a, int b)
{
    CHBTrace trace(&traceAudioManager);
    if (audioChannelCount > index)
        m_settings->requestRange(index, 24, a, 25, b);
    else
        trace.error(msgVolPlayRange);
}

void CAudioManager::getVolEntAPSRange(unsigned index, int a, int b)
{
    CHBTrace trace(&traceAudioManager);
    if (audioChannelCount > index)
        m_settings->requestRange(index, 26, a, 27, b);
    else
        trace.error(msgVolEntAPSRange);
}

void CAudioManager::getVolEntNAVRange(unsigned index, int a, int b)
{
    CHBTrace trace(&traceAudioManager);
    if (audioChannelCount > index)
        m_settings->requestRange(index, 28, a, 29, b);
    else
        trace.error(msgVolEntNAVRange);
}
