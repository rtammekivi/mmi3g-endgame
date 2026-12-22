/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 memset=0x0804b7cc */
#include "CHBTrace.h"

extern const CHBTraceInfo traceLoadMapping __asm__("d_09cd94cc");
extern const char msgSourceMismatch[] __asm__("s_094a4708");
extern const unsigned audioChannelCount __asm__("d_094990e4");

extern "C" void *memset(void *data, int value, unsigned size);

enum { FEATURE_COUNT = 36, NOT_CONFIGURED = 0x3ff };

struct SSoundSource {
    int m_source;
    int m_index[FEATURE_COUNT];
};

extern const SSoundSource soundSources[] __asm__("d_0949aac4");

struct CAmpFeatureValues {
    int m_feature;
    short *m_values;
    const short *m_defaults;
    unsigned short m_count;
};

class CSoundSettingTable {
public:
    void loadMappingTable() __asm__("FUN_08377a70");

private:
    int m_0;
    CAmpFeatureValues m_features[FEATURE_COUNT];
    short ***m_settings;
};

void CSoundSettingTable::loadMappingTable()
{
    CHBTrace trace(&traceLoadMapping);
    m_settings = new short **[audioChannelCount];
    m_settings[0] = new short *[audioChannelCount * FEATURE_COUNT];
    unsigned short i;
    for (i = 1; i < audioChannelCount; i++)
        m_settings[i] = m_settings[0] + i * FEATURE_COUNT;
    short **settings = m_settings[0];
    memset(settings, 0, audioChannelCount * FEATURE_COUNT * sizeof(short *));
    for (i = 0; i < audioChannelCount; i++) {
        int source = soundSources[i].m_source;
        if (source != i)
            trace.error(msgSourceMismatch, source, i);
        for (unsigned short feature = 1; feature <= FEATURE_COUNT; feature++) {
            int index = soundSources[i].m_index[feature - 1];
            if (index != NOT_CONFIGURED)
                m_settings[source][feature - 1] = m_features[feature - 1].m_values + index;
        }
    }
}
