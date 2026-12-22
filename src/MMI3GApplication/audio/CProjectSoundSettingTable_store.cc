/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceStorage __asm__("d_09cd9220");
extern const unsigned audioChannelCount __asm__("d_094990e4");
extern const char msgIndex[] __asm__("s_0949a8a4");
extern const char msgInvalidCombination[] __asm__("s_0949a8e0");
extern const char msgInvalidFeature[] __asm__("s_0949a924");

const char *connectionName(const int &connection) __asm__("FUN_0837627c");

class CAudioMngPersistence {
public:
    void storeFeature(const short *values, int feature, unsigned short count) __asm__("FUN_08368b64");
    void storeValue(const short *values, int feature, unsigned short index) __asm__("FUN_08368c18");
};

extern CAudioMngPersistence *audioPersistence __asm__("d_09a3353c");

void traceNotice(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079ae4");

struct CAmpFeatureValues {
    int m_feature;
    const short *m_values;
    const short *m_defaults;
    unsigned short m_count;
};

class CProjectSoundSettingTable {
public:
    void storePersistent(int feature, int connection) __asm__("FUN_08377600");

private:
    int m_0;
    CAmpFeatureValues m_features[36];
    const short ***m_settings;
};

void CProjectSoundSettingTable::storePersistent(int feature, int connection)
{
    CHBTrace trace(&traceStorage);
    if (feature <= 35) {
        if (audioChannelCount > (unsigned)connection) {
            const short *setting = m_settings[connection][feature];
            if (setting) {
                int offset = setting - m_features[feature].m_values;
                unsigned short index = offset;
                trace.info(msgIndex, offset, feature);
                audioPersistence->storeValue(m_features[feature].m_values, feature, index);
            } else if (trace.isEnabled(32)) {
                traceNotice(&trace, msgInvalidCombination, feature, connectionName(connection));
            }
        } else {
            audioPersistence->storeFeature(m_features[feature].m_values, feature, m_features[feature].m_count);
        }
    } else {
        trace.info(msgInvalidFeature);
    }
}
