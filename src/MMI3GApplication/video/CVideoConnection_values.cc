/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CVideoValueC1Ev=0x0807dd08 _ZN11CVideoValueC1Ei=0x0807dc60 _ZN11CVideoValueC1ERKS_=0x0807d454 _ZN11CVideoValueD1Ev=0x0807d524 */
#include "CVideoConnection.h"

extern const char msgGetValueUnhandled[] __asm__("s_09516670");
extern const char msgGetValueNoPersistency[] __asm__("s_095166a4");
extern const char msgSetFeatureDone[] __asm__("s_09516d24");
extern const char msgSetFeatureFailed[] __asm__("s_09516d64");
extern const char msgSetFeatureNoPersistency[] __asm__("s_09516da0");
extern const char msgSetFeatureUnhandled[] __asm__("s_09516de0");

int CVideoConnection::getValue(const int &feature)
{
    CHBTrace trace(&traceVideoConnection);
    int result = 0;
    if (m_persistency) {
        CVideoValue value(0);
        switch (feature) {
        case FEATURE_BRIGHTNESS:
            value = m_persistency->get(m_source, m_sink, FEATURE_BRIGHTNESS);
            break;
        case FEATURE_CONTRAST:
            value = m_persistency->get(m_source, m_sink, FEATURE_CONTRAST);
            break;
        case FEATURE_COLOR:
            value = m_persistency->get(m_source, m_sink, FEATURE_COLOR);
            break;
        case FEATURE_TINT:
            value = m_persistency->get(m_source, m_sink, FEATURE_TINT);
            break;
        case FEATURE_VIDEO_STANDARD:
        case FEATURE_VIDEO_RECT:
        case FEATURE_WATCHDOG:
            break;
        default:
            trace.error(msgGetValueUnhandled, featureName(feature));
            break;
        }
        const signed char *data = value.data();
        if (data)
            result = *data;
    } else {
        trace.error(msgGetValueNoPersistency);
    }
    return result;
}

void CVideoConnection::setFeature(const int &feature, const signed char &value)
{
    CHBTrace trace(&traceVideoConnection);
    switch ((unsigned)feature) {
    case FEATURE_BRIGHTNESS:
    case FEATURE_CONTRAST:
    case FEATURE_COLOR:
    case FEATURE_TINT:
        if (m_persistency) {
            CVideoValue stored;
            writeValue(stored.stream(), value);
            if (m_persistency->set(m_source, m_sink, feature, stored)) {
                trace.info(msgSetFeatureDone, m_source, m_sink, featureName(feature), value);
                applyProperty(feature);
            } else {
                trace.error(msgSetFeatureFailed, m_source, m_sink, featureName(feature), value);
            }
        } else {
            trace.error(msgSetFeatureNoPersistency);
        }
        break;
    default:
        trace.error(msgSetFeatureUnhandled, featureName(feature));
        break;
    }
}
