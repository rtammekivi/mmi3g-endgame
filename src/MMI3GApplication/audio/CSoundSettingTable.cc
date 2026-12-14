/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const unsigned audioChannelCount __asm__("d_094990e4");
extern const CHBTraceInfo traceSoundSettingTable __asm__("d_09cd94b4");
extern const CHBTraceInfo traceGetValue __asm__("d_09cd94cc");
extern const char msgConfigured[] __asm__("s_094a4874");
extern const char msgNotConfigured[] __asm__("s_094a4890");
extern const char msgFeatureRange[] __asm__("s_094a48ac");
extern const char msgSourceInvalid[] __asm__("s_094a48c8");
extern const CHBTraceInfo traceSetValue __asm__("d_09cd94c0");
extern const char msgSetValue[] __asm__("s_094a48dc");
extern const char msgSetValueUnset[] __asm__("s_094a4914");
extern const char msgSetValueIndex[] __asm__("s_094a4970");
extern const char msgSetValueFeature[] __asm__("s_094a49b8");
extern const char msgSameSettingsBad[] __asm__("s_094a4b44");
extern const char msgClampRangeMin[] __asm__("s_094a49f4");
extern const char msgClampRangeMax[] __asm__("s_094a4a2c");
extern const char msgClampRangeNone[] __asm__("s_094a4a64");
extern const char msgClampLimitMin[] __asm__("s_094a4a9c");
extern const char msgClampLimitMax[] __asm__("s_094a4ad4");
extern const char msgClampLimitNone[] __asm__("s_094a4b0c");

struct SoundSource {
    int id;
    int type;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    char m_28[24];
    int m_52;
    char m_56[64];
    int m_120;
    char m_124[24];
};

extern const SoundSource soundSources[] __asm__("d_0949aac4");
extern const CHBTraceInfo traceAmpFeatureValues __asm__("d_09cd94a8");
extern const char msgInitialize[] __asm__("s_094a45dc");
extern const char msgIndexMin[] __asm__("s_094a4610");
extern const char msgIndexMax[] __asm__("s_094a463c");
extern const char msgInitSetting[] __asm__("s_094a4668");
extern const char msgMultipleSettings[] __asm__("s_094a4690");
extern const char msgNullpointer[] __asm__("s_094a46c4");

class CAmpFeatureValues {
public:
    void initialize(int amplifier, short index) __asm__("FUN_08377988");

    int m_0;
    short *m_values;
    short *m_defaults;
    unsigned short m_count;
};

class CSoundSettingTable {
public:
    int isFeatureConfigured(int source, int feature) __asm__("FUN_08377d28");
    int getAmpValue(int source, int feature) __asm__("FUN_08377eac");
    int getValue(int source, int feature) __asm__("FUN_083780a8");
    void setAmpValue(int source, int feature, int value) __asm__("FUN_08377dd4");
    int clampToRange(int source, int feature) __asm__("FUN_08378108");
    void setValue(int feature, unsigned index, short value) __asm__("FUN_08377f84");
    int sameSettings(int a, int b) __asm__("FUN_08378328");
    int clampToLimits(int source, int feature) __asm__("FUN_08378200");
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int toValue(int value, int feature);
    virtual void initFeature(CAmpFeatureValues *values, short index);
    virtual int convert(int feature, int value);

private:
    CAmpFeatureValues m_features[35];
    char m_234[8];
    int m_23c;
    int m_240;
    short ***m_settings;
    int m_source;
};

int CSoundSettingTable::isFeatureConfigured(int source, int feature)
{
    CHBTrace trace(&traceSoundSettingTable);
    int result = 0;
    if (audioChannelCount > (unsigned)source) {
        if (feature <= 35) {
            if (m_settings[source][feature]) {
                trace.info(msgConfigured);
                result = 1;
            } else {
                trace.info(msgNotConfigured);
            }
        } else {
            trace.error(msgFeatureRange);
        }
    } else {
        trace.error(msgSourceInvalid);
    }
    return result;
}

int CSoundSettingTable::getAmpValue(int source, int feature)
{
    CHBTrace trace(&traceSoundSettingTable);
    int result = 0;
    if (isFeatureConfigured(source, feature)) {
        short *p = m_settings[source][feature];
        if (*p == 0x7fff) {
            short index = p - m_features[feature].m_values;
            m_features[feature].initialize(m_source, index);
            initFeature(&m_features[feature], index);
        }
        result = convert(feature, *m_settings[source][feature]);
    } else {
        trace.warning(msgNotConfigured);
    }
    return result;
}

void CSoundSettingTable::setAmpValue(int source, int feature, int value)
{
    CHBTrace trace(&traceSoundSettingTable);
    if (isFeatureConfigured(source, feature)) {
        short *p = m_settings[source][feature];
        if (*p == 0x7fff) {
            short index = p - m_features[feature].m_values;
            m_features[feature].initialize(m_source, index);
            initFeature(&m_features[feature], index);
        }
        short v = convert(feature, value);
        *m_settings[source][feature] = v;
    } else {
        trace.warning(msgNotConfigured);
    }
}

int CSoundSettingTable::clampToRange(int source, int feature)
{
    CHBTrace trace(&traceSoundSettingTable);
    int changed = 0;
    int value = getAmpValue(source, feature);
    if (isFeatureConfigured(source, 21) && isFeatureConfigured(source, 22)) {
        int min = getAmpValue(source, 21);
        int max = getAmpValue(source, 22);
        if (min > value) {
            changed = 1;
            setAmpValue(source, feature, min);
            trace.info(msgClampRangeMin, min);
        } else if (max < value) {
            changed = 1;
            setAmpValue(source, feature, max);
            trace.info(msgClampRangeMax, max);
        }
    } else {
        trace.warning(msgClampRangeNone);
    }
    return changed;
}

int CSoundSettingTable::clampToLimits(int source, int feature)
{
    CHBTrace trace(&traceSoundSettingTable);
    int changed = 0;
    switch (soundSources[source].type) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 11:
    case 12:
        clampToRange(source, feature);
    }
    int value = getAmpValue(source, feature);
    if (isFeatureConfigured(source, 24) && isFeatureConfigured(source, 25)) {
        int min = getAmpValue(source, 24);
        int max = getAmpValue(source, 25);
        if (min > value) {
            changed = 1;
            setAmpValue(source, feature, min);
            trace.info(msgClampLimitMin, min);
        } else if (max < value) {
            changed = 1;
            setAmpValue(source, feature, max);
            trace.info(msgClampLimitMax, max);
        }
    } else {
        trace.warning(msgClampLimitNone);
    }
    return changed;
}

void CSoundSettingTable::setValue(int feature, unsigned index, short value)
{
    CHBTrace trace(&traceSetValue);
    trace.info(msgSetValue, feature, index, value);
    if (feature <= 35) {
        if (m_features[feature].m_count > index) {
            if (value == 0x7fff) {
                trace.info(msgSetValueUnset, feature, index);
                return;
            }
            m_features[feature].m_values[index] = value;
        } else {
            trace.error(msgSetValueIndex);
        }
    } else {
        trace.error(msgSetValueFeature);
    }
}

int CSoundSettingTable::sameSettings(int a, int b)
{
    CHBTrace trace(&traceSoundSettingTable);
    int same = 0;
    if (audioChannelCount > (unsigned)a && audioChannelCount > (unsigned)b) {
        if (soundSources[a].m_20 == soundSources[b].m_20 && soundSources[a].m_24 == soundSources[b].m_24 &&
            soundSources[a].m_16 == soundSources[b].m_16 && soundSources[a].m_12 == soundSources[b].m_12 &&
            soundSources[a].m_52 == soundSources[b].m_52 && soundSources[a].m_120 == soundSources[b].m_120)
            same = 1;
    } else {
        trace.error(msgSameSettingsBad);
    }
    return same;
}

int CSoundSettingTable::getValue(int source, int feature)
{
    CHBTrace trace(&traceGetValue);
    int value = getAmpValue(source, feature);
    return toValue(value, feature);
}

void CAmpFeatureValues::initialize(int amplifier, short index)
{
    CHBTrace trace(&traceAmpFeatureValues);
    trace.info(msgInitialize, amplifier, index);
    if (m_defaults && m_values) {
        if (amplifier < 0) {
            amplifier = 0;
            trace.warning(msgIndexMin);
        } else if (amplifier > 12) {
            amplifier = 0;
            trace.warning(msgIndexMax);
        }
        if (index >= 0) {
            unsigned short i = index * 13 + amplifier;
            m_values[index] = m_defaults[i];
            trace.info(msgInitSetting, index, m_defaults[i]);
        } else {
            trace.error(msgMultipleSettings);
        }
    } else {
        trace.error(msgNullpointer);
    }
}
