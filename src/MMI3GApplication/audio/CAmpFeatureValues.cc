/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN17CAmpFeatureValuesC1EiPKst=0x0837785c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAmpFeatureValues __asm__("d_09cd94a8");
extern const char msgInvalidSize[] __asm__("s_094a4590");

enum { UNDEFINED_VALUE = 0x7fff };

class CAmpFeatureValues {
public:
    CAmpFeatureValues(int feature, const short *defaults, unsigned short count);
    CAmpFeatureValues &operator=(const CAmpFeatureValues &values) __asm__("FUN_083778f8");

private:
    int m_feature;
    short *m_values;
    const short *m_defaults;
    unsigned short m_count;
};

CAmpFeatureValues::CAmpFeatureValues(int feature, const short *defaults, unsigned short count)
    : m_feature(feature), m_values(0), m_defaults(defaults), m_count(count)
{
    CHBTrace trace(&traceAmpFeatureValues);
    int invalid = m_count == 0 || defaults == 0;
    if (invalid) {
        trace.error(msgInvalidSize);
    } else {
        m_values = new short[m_count];
        for (unsigned i = 0; i < m_count; i++)
            m_values[i] = UNDEFINED_VALUE;
    }
}

CAmpFeatureValues &CAmpFeatureValues::operator=(const CAmpFeatureValues &values)
{
    if (&values != this) {
        if (m_count < values.m_count) {
            if (m_values)
                delete[] m_values;
            m_values = new short[values.m_count];
            m_count = values.m_count;
            m_feature = values.m_feature;
        }
        if (m_values) {
            for (unsigned i = 0; i < m_count; i++)
                m_values[i] = UNDEFINED_VALUE;
        }
        m_defaults = values.m_defaults;
    }
    return *this;
}
