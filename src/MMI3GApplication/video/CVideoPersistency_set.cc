/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CVideoValueC1ERKS_=0x0807d454 _ZN11CVideoValueD1Ev=0x0807d524 _ZN17CVideoFeatureListC1Ev=0x0842c7fc _ZN17CVideoFeatureListC1ERKS_=0x0842d10c _ZN17CVideoFeatureListD1Ev=0x0842c8c8 _ZN18CVideoFeatureEntryC1Ehh11CVideoValue=0x0842e064 _ZN18CVideoFeatureEntryD1Ev=0x0842c784 */
#include "CVideoConnection.h"

struct CVideoFeatureEntry {
    CVideoFeatureEntry(unsigned char source, unsigned char sink, CVideoValue value);
    ~CVideoFeatureEntry();

    unsigned char m_source;
    unsigned char m_sink;
    CVideoValue m_value;
};

class CVideoFeatureList {
public:
    CVideoFeatureList();
    CVideoFeatureList(const CVideoFeatureList &other);
    ~CVideoFeatureList();
    int count() const { return m_count; }
    CVideoFeatureEntry &operator[](int i) __asm__("FUN_0842e1f8");
    void append(const CVideoFeatureEntry &entry) __asm__("FUN_0842e7fc");

private:
    int m_count;
    int m_capacity;
    CVideoFeatureEntry *m_data;
    char m_default[28];
};

class CProfileBrightnessTable {
public:
    void set(CVideoFeatureList list) __asm__("FUN_0842d408");
};

class CProfileContrastTable {
public:
    void set(CVideoFeatureList list) __asm__("FUN_0842d3f0");
};

class CProfileColorTable {
public:
    void set(CVideoFeatureList list) __asm__("FUN_0842d3d8");
};

class CProfileTintTable {
public:
    void set(CVideoFeatureList list) __asm__("FUN_0842d3c0");
};

class CProfileVideoStandardTable {
public:
    void set(CVideoFeatureList list) __asm__("FUN_0842d3a8");
};

class CProfileVideoViewportTable {
public:
    void set(CVideoFeatureList list) __asm__("FUN_0842d390");
};

class CProfileVideoWatchdogTable {
public:
    void set(CVideoFeatureList list) __asm__("FUN_0842d378");
};

class CVideoDataMapper {
public:
    CProfileBrightnessTable *profileBrightnessTable() __asm__("FUN_0842e0b0");
    CProfileContrastTable *profileContrastTable() __asm__("FUN_0842e0c2");
    CProfileColorTable *profileColorTable() __asm__("FUN_0842e0d4");
    CProfileTintTable *profileTintTable() __asm__("FUN_0842e0e8");
    CProfileVideoStandardTable *profileVideoStandardTable() __asm__("FUN_0842e0fc");
    CProfileVideoViewportTable *profileVideoViewportTable() __asm__("FUN_0842e110");
    CProfileVideoWatchdogTable *profileVideoWatchdogTable() __asm__("FUN_0842e124");
};

extern const CHBTraceInfo traceVideoPersistency __asm__("d_09cdbf08");
extern const char msgSetUpdate[] __asm__("s_09513204");
extern const char msgSetUpdateStructure[] __asm__("s_0951327c");
extern const char msgSetAdd[] __asm__("s_095132ec");
extern const char msgSetMapper[] __asm__("s_09513364");
extern const char msgSetUnknownFeature[] __asm__("s_095133d8");
extern const char msgSetInvalidFeature[] __asm__("s_09513448");
extern const char msgSetInvalidPair[] __asm__("s_095134a8");

int loadFeatureList(CVideoPersistency *persistency, const int &feature, CVideoFeatureList &list) __asm__("FUN_0842e230");

int CVideoPersistency::set(unsigned char source, unsigned char sink, const int &feature, CVideoValue value)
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
                    if (value.size() == 1)
                        trace.info(msgSetUpdate, source, sink, *value.data(), featureName(feature));
                    else
                        trace.info(msgSetUpdateStructure, source, sink, featureName(feature));
                    found = 1;
                    result = 1;
                    list[i].m_value = value;
                }
            }
            if (!found) {
                trace.info(msgSetAdd, source, sink, *value.data(), featureName(feature));
                result = 1;
                list.append(CVideoFeatureEntry(source, sink, value));
            }
            if (m_mapper) {
                trace.info(msgSetMapper, featureName(feature), list.count());
                switch (feature) {
                case FEATURE_BRIGHTNESS:
                    m_mapper->profileBrightnessTable()->set(list);
                    break;
                case FEATURE_CONTRAST:
                    m_mapper->profileContrastTable()->set(list);
                    break;
                case FEATURE_COLOR:
                    m_mapper->profileColorTable()->set(list);
                    break;
                case FEATURE_TINT:
                    m_mapper->profileTintTable()->set(list);
                    break;
                case FEATURE_VIDEO_STANDARD:
                    m_mapper->profileVideoStandardTable()->set(list);
                    break;
                case FEATURE_VIDEO_RECT:
                    m_mapper->profileVideoViewportTable()->set(list);
                    break;
                case FEATURE_WATCHDOG:
                    m_mapper->profileVideoWatchdogTable()->set(list);
                    break;
                default:
                    trace.error(msgSetUnknownFeature, featureName(feature));
                    break;
                }
            }
        } else {
            trace.error(msgSetInvalidFeature, featureName(feature));
        }
    } else {
        trace.error(msgSetInvalidPair, source, sink);
    }
    return result;
}
