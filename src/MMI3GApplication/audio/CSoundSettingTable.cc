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
    int m_c;
};

class CSoundSettingTable {
public:
    int isFeatureConfigured(int source, int feature) __asm__("FUN_08377d28");
    int getAmpValue(int source, int feature) __asm__("FUN_08377eac");
    int getValue(int source, int feature) __asm__("FUN_083780a8");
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
    virtual int convert(int feature, short value);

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
