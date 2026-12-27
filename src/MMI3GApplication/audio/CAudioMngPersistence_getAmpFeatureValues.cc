/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo tracePersistence __asm__("d_09cd918c");
extern const char msgAmpFeatureValue[] __asm__("s_09496978");
extern const char msgAmpFeatureNullpointer[] __asm__("s_094969c8");
extern const char msgAmpFeatureUnknown[] __asm__("s_09496a00");
extern const char msgStoreFeature[] __asm__("s_09496a54");
extern const char msgSettingStored[] __asm__("s_09496a88");
extern const char msgFeatureNotConfigured[] __asm__("s_09496aac");

class CHBByteStreamBase {
public:
    void write(const short &value) __asm__("FUN_0810f3ba");
};

class CHBByteStream {
public:
    int m_0;
    CHBByteStreamBase m_base;
};

class CAmpFeatureValues {
public:
    short get(unsigned element) __asm__("FUN_08368cbc") __attribute__((pure));
    int count() __asm__("FUN_08368dd4");
};

class CSoundSettingTable {
public:
    void setValue(int feature, unsigned index, short value) __asm__("FUN_08377f84");
};

class CAudioMngPersistence {
public:
    void getAmpFeatureValues(int feature, unsigned short count, CSoundSettingTable *table, short element) __asm__("FUN_08368ce0");
    void storeSoundSettings(int feature, CHBByteStream &stream) __asm__("FUN_08368de4");

private:
    char m_pad[988];
    CAmpFeatureValues *m_ampFeatures[36];
    short m_version;
};

void CAudioMngPersistence::getAmpFeatureValues(int feature, unsigned short count, CSoundSettingTable *table, short element)
{
    CHBTrace trace(&tracePersistence);
    unsigned short first = 0;
    unsigned short end = count;
    if (element != -1) {
        first = element;
        end = element + 1;
    }
    if (m_ampFeatures[feature]) {
        if (table) {
            for (unsigned short i = first; i < end; i++) {
                trace.info(msgAmpFeatureValue, feature, i, m_ampFeatures[feature]->get(i));
                table->setValue(feature, i, m_ampFeatures[feature]->get(i));
            }
        } else {
            trace.error(msgAmpFeatureNullpointer);
        }
    } else {
        trace.info(msgAmpFeatureUnknown);
    }
}

void CAudioMngPersistence::storeSoundSettings(int feature, CHBByteStream &stream)
{
    CHBTrace trace(&tracePersistence);
    stream.m_base.write(m_version);
    if (m_ampFeatures[feature]) {
        trace.info(msgStoreFeature, feature);
        for (int i = 0; i < m_ampFeatures[feature]->count(); i++) {
            stream.m_base.write(m_ampFeatures[feature]->get(i));
            trace.info(msgSettingStored, i, m_ampFeatures[feature]->get(i));
        }
    } else {
        trace.info(msgFeatureNotConfigured, feature);
    }
}
