/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

extern "C" void *memset(void *s, int c, unsigned int n) __asm__("FUN_0804b7cc");

struct SGuidanceData {
    int m_trip;
    int m_phase;
    int m_jamCount;
    int m_time;
    int m_16[4];
};

extern int tripId __asm__("d_09cb8910");
extern int guidancePhase __asm__("d_09cb8888");
extern const char *const phaseNames[] __asm__("d_0945db60");

extern const char s_clearJam[] __asm__("s_0945da0c");
extern const char s_setFailed[] __asm__("s_0945da2c");
extern const char s_unknownPhase[] __asm__("s_0945da54");
extern const char s_newPhase[] __asm__("s_0945da6c");

int currentTimestamp() __asm__("FUN_082b18d8");
int accessGuidanceData(SGuidanceData *data, int part) __asm__("FUN_0829c170");
void setJamEnd(int position, int offset) __asm__("FUN_082b216c");
void phaseChanged() __asm__("FUN_082b61b8");
void traceText(const char *text) __asm__("FUN_082bacf8");
void set_new_zf_phase(int phase) __asm__("FUN_0829c21c");

void set_new_zf_phase(int phase)
{
    SGuidanceData data;
    int parts = 3;
    memset(&data, 0, sizeof(data));
    data.m_phase = phase;
    data.m_trip = tripId;
    if (phase > 4) {
        rgTrace(&traceInfo, s_clearJam);
        parts = 7;
        data.m_jamCount = 0;
    }
    data.m_time = currentTimestamp();
    parts |= 8;
    if (accessGuidanceData(&data, parts) < 0)
        rgTrace(&traceError, s_setFailed);
    if ((parts >> 2) & 1)
        setJamEnd(0, data.m_jamCount);
    int previous = guidancePhase;
    guidancePhase = phase;
    phaseChanged();
    if ((unsigned int)phase > 6) {
        rgTrace(&traceSpeech, s_unknownPhase, guidancePhase);
    } else {
        rgTrace(&traceInfo, s_newPhase, previous, phaseNames[previous], guidancePhase, phaseNames[guidancePhase]);
        traceText(phaseNames[guidancePhase]);
    }
}
