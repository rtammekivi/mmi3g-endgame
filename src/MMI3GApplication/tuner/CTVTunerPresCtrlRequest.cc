/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceTVTuner __asm__("d_09d08544");
extern const char msgStartVideoSource[] __asm__("s_09715f8c");
extern const char msgDelayVideoSource[] __asm__("s_09715fc0");
extern const char msgStopVideoSource[] __asm__("s_09715ff4");
extern const char msgVideoViewportInfo[] __asm__("s_097161a0");
extern const char msgVideoWatchdogInfo[] __asm__("s_097161d8");
extern const char msgVideoWatchdogEventInfo[] __asm__("s_09716210");
extern const char msgErrorVideoWatchdogSet[] __asm__("s_0971624c");
extern const char msgBrightnessInfo[] __asm__("s_09716060");
extern const char msgContrastInfo[] __asm__("s_09716098");
extern const char msgColorInfo[] __asm__("s_097160cc");
extern const char msgTintInfo[] __asm__("s_097160fc");
extern const char msgErrorVideoSource[] __asm__("s_09716028");
extern const char msgErrorBrightnessSet[] __asm__("s_09716288");
extern const char msgErrorContrastSet[] __asm__("s_097162c4");
extern const char msgErrorColorSet[] __asm__("s_097162fc");
extern const char msgErrorTintSet[] __asm__("s_09716330");
extern const char msgErrorVideoStandardSet[] __asm__("s_09716364");
extern const char msgErrorVideoViewportSet[] __asm__("s_097163a0");
const char *errorName(const int &code) __asm__("FUN_08429668");

class CTVTunerPresCtrl {
public:
    void requestStartVideoSource(const unsigned char &a, const unsigned char &b) __asm__("FUN_089b2498");
    void requestDelayVideoSource(const unsigned char &a, const unsigned char &b) __asm__("FUN_089b24f8");
    void requestStopVideoSource(const unsigned char &a, const unsigned char &b) __asm__("FUN_089b2558");
    void requestVideoViewportInfo(const unsigned char &a, const unsigned char &b) __asm__("FUN_089b28a4");
    void requestVideoWatchdogInfo(const unsigned char &a, const unsigned char &b) __asm__("FUN_089b2904");
    void requestVideoWatchdogEventInfo(const unsigned char &a, const unsigned char &b) __asm__("FUN_089b2964");
    void requestErrorVideoWatchdogSet(const unsigned char &a, const unsigned char &b) __asm__("FUN_089b29c4");
    void requestBrightnessInfo(const unsigned char &a, const unsigned char &b, const char &c) __asm__("FUN_089b2644");
    void requestContrastInfo(const unsigned char &a, const unsigned char &b, const char &c) __asm__("FUN_089b26b4");
    void requestColorInfo(const unsigned char &a, const unsigned char &b, const char &c) __asm__("FUN_089b2724");
    void requestTintInfo(const unsigned char &a, const unsigned char &b, const char &c) __asm__("FUN_089b2794");
    void requestErrorVideoSource(const unsigned char &a, const unsigned char &b, const int &c) __asm__("FUN_089b25b8");
    void requestErrorBrightnessSet(const unsigned char &a, const unsigned char &b, const int &c) __asm__("FUN_089b2a24");
    void requestErrorContrastSet(const unsigned char &a, const unsigned char &b, const int &c) __asm__("FUN_089b2ab0");
    void requestErrorColorSet(const unsigned char &a, const unsigned char &b, const int &c) __asm__("FUN_089b2b3c");
    void requestErrorTintSet(const unsigned char &a, const unsigned char &b, const int &c) __asm__("FUN_089b2bc8");
    void requestErrorVideoStandardSet(const unsigned char &a, const unsigned char &b, const int &c) __asm__("FUN_089b2c54");
    void requestErrorVideoViewportSet(const unsigned char &a, const unsigned char &b, const int &c) __asm__("FUN_089b2ce0");
};

void CTVTunerPresCtrl::requestStartVideoSource(const unsigned char &a, const unsigned char &b)
{
    CHBTrace trace(&traceTVTuner);
    trace.info(msgStartVideoSource, a, b);
}

void CTVTunerPresCtrl::requestDelayVideoSource(const unsigned char &a, const unsigned char &b)
{
    CHBTrace trace(&traceTVTuner);
    trace.info(msgDelayVideoSource, a, b);
}

void CTVTunerPresCtrl::requestStopVideoSource(const unsigned char &a, const unsigned char &b)
{
    CHBTrace trace(&traceTVTuner);
    trace.info(msgStopVideoSource, a, b);
}

void CTVTunerPresCtrl::requestVideoViewportInfo(const unsigned char &a, const unsigned char &b)
{
    CHBTrace trace(&traceTVTuner);
    trace.info(msgVideoViewportInfo, a, b);
}

void CTVTunerPresCtrl::requestVideoWatchdogInfo(const unsigned char &a, const unsigned char &b)
{
    CHBTrace trace(&traceTVTuner);
    trace.info(msgVideoWatchdogInfo, a, b);
}

void CTVTunerPresCtrl::requestVideoWatchdogEventInfo(const unsigned char &a, const unsigned char &b)
{
    CHBTrace trace(&traceTVTuner);
    trace.info(msgVideoWatchdogEventInfo, a, b);
}

void CTVTunerPresCtrl::requestErrorVideoWatchdogSet(const unsigned char &a, const unsigned char &b)
{
    CHBTrace trace(&traceTVTuner);
    trace.info(msgErrorVideoWatchdogSet, a, b);
}

void CTVTunerPresCtrl::requestBrightnessInfo(const unsigned char &a, const unsigned char &b, const char &c)
{
    CHBTrace trace(&traceTVTuner);
    trace.info(msgBrightnessInfo, a, b, c);
}

void CTVTunerPresCtrl::requestContrastInfo(const unsigned char &a, const unsigned char &b, const char &c)
{
    CHBTrace trace(&traceTVTuner);
    trace.info(msgContrastInfo, a, b, c);
}

void CTVTunerPresCtrl::requestColorInfo(const unsigned char &a, const unsigned char &b, const char &c)
{
    CHBTrace trace(&traceTVTuner);
    trace.info(msgColorInfo, a, b, c);
}

void CTVTunerPresCtrl::requestTintInfo(const unsigned char &a, const unsigned char &b, const char &c)
{
    CHBTrace trace(&traceTVTuner);
    trace.info(msgTintInfo, a, b, c);
}

void CTVTunerPresCtrl::requestErrorVideoSource(const unsigned char &a, const unsigned char &b, const int &c)
{
    CHBTrace trace(&traceTVTuner);
    if (trace.isEnabled(64))
        trace.debug(msgErrorVideoSource, a, b, errorName(c));
}

void CTVTunerPresCtrl::requestErrorBrightnessSet(const unsigned char &a, const unsigned char &b, const int &c)
{
    CHBTrace trace(&traceTVTuner);
    if (trace.isEnabled(64))
        trace.debug(msgErrorBrightnessSet, a, b, errorName(c));
}

void CTVTunerPresCtrl::requestErrorContrastSet(const unsigned char &a, const unsigned char &b, const int &c)
{
    CHBTrace trace(&traceTVTuner);
    if (trace.isEnabled(64))
        trace.debug(msgErrorContrastSet, a, b, errorName(c));
}

void CTVTunerPresCtrl::requestErrorColorSet(const unsigned char &a, const unsigned char &b, const int &c)
{
    CHBTrace trace(&traceTVTuner);
    if (trace.isEnabled(64))
        trace.debug(msgErrorColorSet, a, b, errorName(c));
}

void CTVTunerPresCtrl::requestErrorTintSet(const unsigned char &a, const unsigned char &b, const int &c)
{
    CHBTrace trace(&traceTVTuner);
    if (trace.isEnabled(64))
        trace.debug(msgErrorTintSet, a, b, errorName(c));
}

void CTVTunerPresCtrl::requestErrorVideoStandardSet(const unsigned char &a, const unsigned char &b, const int &c)
{
    CHBTrace trace(&traceTVTuner);
    if (trace.isEnabled(64))
        trace.debug(msgErrorVideoStandardSet, a, b, errorName(c));
}

void CTVTunerPresCtrl::requestErrorVideoViewportSet(const unsigned char &a, const unsigned char &b, const int &c)
{
    CHBTrace trace(&traceTVTuner);
    if (trace.isEnabled(64))
        trace.debug(msgErrorVideoViewportSet, a, b, errorName(c));
}
