/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CVideoRectC1Ev=0x0842f0b0 _ZN10CVideoRectD1Ev=0x0842f0da _ZN14CVideoWatchdogC1Ev=0x0842f0e8 _ZN14CVideoWatchdogD1Ev=0x0842f108 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "CVideoChannel.h"

extern const CHBTraceInfo traceVideoControl __asm__("d_09cdbf90");
extern const char msgSetFeatureValue[] __asm__("s_095159f0");
extern const char msgSetFeature[] __asm__("s_09515a3c");
extern const char msgTintForced[] __asm__("s_09515aa8");
extern const char msgTintRestored[] __asm__("s_09515b24");
extern const char msgTintCleared[] __asm__("s_09515b98");
extern const char msgViewport[] __asm__("s_09515c08");
extern const char msgInputDimension[] __asm__("s_09515c64");
extern const char msgWatchdogs[] __asm__("s_09515cd0");
extern const char msgControlResult[] __asm__("s_09515d24");
extern const char sNoStandard[] __asm__("s_09514a84");
extern const char sPal[] __asm__("s_09514aa8");
extern const char sNtsc[] __asm__("s_09514ab4");
extern const int controlTimeout __asm__("d_095d00ac");
extern const int watchdogsSupported __asm__("d_095d00b4");
extern const int ignoreControlErrors __asm__("d_095d00bc");

enum { STANDARD_PAL, STANDARD_NTSC };

struct ViewportValue {
    int viewport;
    int value;
};

struct ViewportStandard {
    int viewport;
    int standard;
};

struct ViewportRect {
    int viewport;
    int x;
    int y;
    int width;
    int height;
};

struct ViewportDimension {
    int viewport;
    int width;
    int height;
};

extern const ViewportStandard defaultStandard __asm__("d_09515a80");
extern const ViewportRect defaultRect __asm__("d_09515a88");
extern const ViewportDimension defaultDimension __asm__("d_09515a9c");

static inline const char *standardName(const int &standard)
{
    const char *name = sNoStandard;
    switch (standard) {
    case STANDARD_PAL:
        name = sPal;
        break;
    case STANDARD_NTSC:
        name = sNtsc;
        break;
    }
    return name;
}

int CVideoControlInterface::setFeatureAtVP(CVideoConnection *connection, const int &feature, unsigned char viewport, int commit)
{
    CHBTrace trace(&traceVideoControl);
    switch (feature) {
    case FEATURE_VIDEO_STANDARD:
        trace.info(msgSetFeatureValue, featureName(feature), connection->getVideoStandard(), viewport);
        break;
    case 6:
        trace.info(msgSetFeature, featureName(feature), viewport);
        break;
    default:
        trace.info(msgSetFeatureValue, featureName(feature), connection->getValue(feature), viewport);
        break;
    }
    int ok = 0;
    ViewportValue value = { 0, 0 };
    ViewportStandard standard = defaultStandard;
    ViewportRect rectangle = defaultRect;
    ViewportDimension dimension = defaultDimension;
    CVideoRect rect;
    CVideoWatchdog watchdog;
    value.viewport = viewport;
    switch (feature) {
    case FEATURE_BRIGHTNESS:
        value.value = connection->getValue(feature);
        control(0x80080502, &value, sizeof value, 0, controlTimeout);
        break;
    case FEATURE_CONTRAST:
        value.value = connection->getValue(feature);
        control(0x80080503, &value, sizeof value, 0, controlTimeout);
        break;
    case FEATURE_COLOR:
        value.value = connection->getValue(feature);
        control(0x80080504, &value, sizeof value, 0, controlTimeout);
        break;
    case FEATURE_TINT: {
        value.value = connection->getValue(feature);
        int current = connection->getVideoStandard();
        if (current != STANDARD_NTSC) {
            trace.info(msgTintForced, standardName(current), value.value);
            value.value = 0;
        }
        control(0x80080505, &value, sizeof value, 0, controlTimeout);
        break;
    }
    case FEATURE_VIDEO_STANDARD: {
        value.value = connection->getValue(feature);
        int current = connection->getVideoStandard();
        if (current == STANDARD_NTSC) {
            value.value = connection->getValue(FEATURE_TINT);
            trace.info(msgTintRestored, value.value);
        } else {
            value.value = 0;
            trace.info(msgTintCleared, standardName(current));
        }
        control(0x80080505, &value, sizeof value, 0, controlTimeout);
        standard.viewport = viewport;
        standard.standard = decoderStandard(connection->getVideoStandard());
        control(0x80080500, &standard, sizeof standard, 0, controlTimeout);
        break;
    }
    case FEATURE_VIDEO_RECT:
        trace.info(msgViewport, connection->getVideoRect().text());
        rect = connection->getVideoRect();
        rectangle.x = rect.m_x;
        rectangle.y = rect.m_y;
        rectangle.width = rect.m_width;
        rectangle.height = rect.m_height;
        rectangle.viewport = viewport;
        control(0x80140509, &rectangle, sizeof rectangle, 0, controlTimeout);
        break;
    case 6:
        trace.info(msgInputDimension, standardName(connection->getVideoStandard()));
        switch (connection->getVideoStandard()) {
        case STANDARD_PAL:
            dimension.width = 720;
            dimension.height = 576;
            break;
        case STANDARD_NTSC:
            dimension.width = 720;
            dimension.height = 480;
            break;
        }
        dimension.viewport = viewport;
        control(0x800c050a, &dimension, sizeof dimension, 0, controlTimeout);
        break;
    case 7:
        break;
    case FEATURE_WATCHDOG:
        trace.info(msgWatchdogs);
        if (watchdogsSupported)
            ok = enableWatchdog(connection);
        break;
    }
    if (feature != FEATURE_WATCHDOG) {
        int result = controlResult();
        trace.info(msgControlResult, result);
        switch (result) {
        case 0:
            ok = 1;
            break;
        case 1:
            ok = 0;
            break;
        case 2:
            ok = 1;
            break;
        case 3:
            ok = 0;
            break;
        }
        if (ignoreControlErrors)
            ok = 1;
    }
    if (feature != FEATURE_WATCHDOG) {
        if (commit) {
            if (ok)
                ok = commitSettings();
        }
    }
    return ok;
}
