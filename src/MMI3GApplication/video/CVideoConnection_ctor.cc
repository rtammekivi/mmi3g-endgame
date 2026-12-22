/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CVideoFocusStateC1Ev=0x084334ac _ZN15CVideoClientIdsC1Ev=0x08085636 _ZN10CVideoRectD1Ev=0x0842f0da _ZN19CVideoWatchdogTableD1Ev=0x08431658 _ZN16CVideoConnectionC1EP17CVideoPersistencyRK18CVideoConnectionId=0x08434f2c */
#include "CVideoConnection.h"

extern const char msgConnectionRow[] __asm__("s_09516e7c");
extern const char msgConnectionFailed[] __asm__("s_09516eac");
extern const char videoStandardUnknown[] __asm__("s_09516c20");
extern const char videoStandardPal[] __asm__("s_09516c44");
extern const char videoStandardNtsc[] __asm__("s_09516c50");

static inline const char *videoStandardName(int standard)
{
    const char *name = videoStandardUnknown;
    switch (standard) {
    case 0:
        name = videoStandardPal;
        break;
    case 1:
        name = videoStandardNtsc;
        break;
    }
    return name;
}

void CVideoConnection::print()
{
    CHBTrace trace(&traceVideoConnection);
    trace.info(msgConnectionRow, m_source, m_sink, m_client, getValue(FEATURE_BRIGHTNESS), getValue(FEATURE_CONTRAST), getValue(FEATURE_COLOR), getValue(FEATURE_TINT), videoStandardName(getVideoStandard()), getVideoRect().text(), getVideoWatchdogTable().enabled(), m_focus.state());
    printVideoWatchdogTable(getVideoWatchdogTable());
}

CVideoConnection::CVideoConnection(CVideoPersistency *persistency, const CVideoConnectionId &id)
    : m_persistency(persistency), m_source(id.m_source), m_sink(id.m_sink), m_client(id.m_client), m_deInterlacing(0)
{
    CHBTrace trace(&traceVideoConnection);
    bool brightness = setProperty(FEATURE_BRIGHTNESS) && true;
    bool contrast = brightness && setProperty(FEATURE_CONTRAST);
    bool color = contrast && setProperty(FEATURE_COLOR);
    bool tint = color && setProperty(FEATURE_TINT);
    bool videoStandard = tint && setProperty(FEATURE_VIDEO_STANDARD);
    bool deInterlacing = videoStandard && setProperty(FEATURE_DEINTERLACING);
    bool videoRect = deInterlacing && setProperty(FEATURE_VIDEO_RECT);
    bool watchdog = videoRect && setProperty(FEATURE_WATCHDOG);
    if (watchdog)
        print();
    else
        trace.error(msgConnectionFailed);
}
