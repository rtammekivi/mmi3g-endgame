/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CVideoValueC1Ev=0x0807dd08 _ZN11CVideoValueC1Ei=0x0807dc60 _ZN11CVideoValueC1ERKS_=0x0807d454 _ZN11CVideoValueD1Ev=0x0807d524 _ZN17CVideoFeatureListC1Ev=0x0842c7fc _ZN17CVideoFeatureListD1Ev=0x0842c8c8 */
#include "CVideoConnection.h"

struct CVideoFeatureEntry {
    unsigned char m_source;
    unsigned char m_sink;
    CVideoValue m_value;
};

class CVideoFeatureList {
public:
    CVideoFeatureList();
    ~CVideoFeatureList();
    int count() const { return m_count; }
    CVideoFeatureEntry &operator[](int i) __asm__("FUN_0842e1f8");

private:
    int m_count;
    int m_capacity;
    CVideoFeatureEntry *m_data;
    CVideoFeatureEntry m_default;
};

extern const CHBTraceInfo traceVideoPersistency __asm__("d_09cdbf08");
extern const char msgValidFound[] __asm__("s_09512d94");
extern const char msgValidFoundStructure[] __asm__("s_09512e14");
extern const char msgValidNotFound[] __asm__("s_09512e9c");
extern const char msgValidInvalidFeature[] __asm__("s_09512f14");
extern const char msgValidInvalidPair[] __asm__("s_09512f78");
extern const char msgGetFound[] __asm__("s_09512fd8");
extern const char msgGetFoundStructure[] __asm__("s_09513050");
extern const char msgGetNotFound[] __asm__("s_095130d4");
extern const char msgGetInvalidFeature[] __asm__("s_09513148");
extern const char msgGetInvalidPair[] __asm__("s_095131a8");

int loadFeatureList(CVideoPersistency *persistency, const int &feature, CVideoFeatureList &list) __asm__("FUN_0842e230");

int CVideoPersistency::isFeatureValid(unsigned char source, unsigned char sink, const int &feature)
{
    CHBTrace trace(&traceVideoPersistency);
    int result = 0;
    int validSource = source != 0;
    int validSink = sink != 0;
    if (validSource & validSink) {
        CVideoFeatureList list;
        if (loadFeatureList(this, feature, list)) {
            int found = 0;
            for (int i = 0; !found && i < list.count(); i++) {
                if (list[i].m_source == source && list[i].m_sink == sink) {
                    found = 1;
                    result = 1;
                    int notRect = feature != FEATURE_VIDEO_RECT;
                    int notWatchdog = feature != FEATURE_WATCHDOG;
                    if (notRect & notWatchdog)
                        trace.info(msgValidFound, source, sink, featureName(feature));
                    else
                        trace.info(msgValidFoundStructure, source, sink, featureName(feature));
                }
            }
            if (!found)
                trace.info(msgValidNotFound, featureName(feature), source, sink);
        } else {
            trace.error(msgValidInvalidFeature, featureName(feature));
        }
    } else {
        trace.error(msgValidInvalidPair, source, sink);
    }
    return result;
}

CVideoValue CVideoPersistency::get(unsigned char source, unsigned char sink, const int &feature)
{
    CHBTrace trace(&traceVideoPersistency);
    CVideoValue value;
    int validSource = source != 0;
    int validSink = sink != 0;
    if (validSource & validSink) {
        CVideoFeatureList list;
        if (loadFeatureList(this, feature, list)) {
            int found = 0;
            for (int i = 0; !found && i < list.count(); i++) {
                if (list[i].m_source == source && list[i].m_sink == sink) {
                    found = 1;
                    value = list[i].m_value;
                    int notRect = feature != FEATURE_VIDEO_RECT;
                    int notWatchdog = feature != FEATURE_WATCHDOG;
                    if (notRect & notWatchdog)
                        trace.info(msgGetFound, source, sink, *value.data(), featureName(feature));
                    else
                        trace.info(msgGetFoundStructure, source, sink, featureName(feature));
                }
            }
            if (!found)
                trace.error(msgGetNotFound, featureName(feature), source, sink);
        } else {
            trace.error(msgGetInvalidFeature, featureName(feature));
        }
    } else {
        trace.error(msgGetInvalidPair, source, sink);
    }
    return value;
}
