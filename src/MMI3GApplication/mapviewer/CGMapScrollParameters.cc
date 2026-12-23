/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CGMapStylePath3setEPKcj=0x08d1c220 */
#include "CHBTrace.h"
#include "CGMapStyleContext.h"

extern const char s_scrollParams[] __asm__("s_099faba0");
extern CHBTraceInfo traceScrollParameters __asm__("d_09d83c20");

struct SGMapScrollSteps {
    int m_words[10];
};

struct SGMapScrollRange {
    unsigned m_from;
    unsigned m_to;
    unsigned m_count;
    SGMapScrollSteps m_steps;
};

unsigned findScrollRanges(const CGMapStyleProperties *properties, const CGMapStylePath &path, const SGMapScrollRange **ranges)
    __asm__("FUN_08d1d0f0");

class CGMapScrollParameters {
public:
    virtual ~CGMapScrollParameters();
    void update(int isStyleChanged) __asm__("FUN_09268928");

private:
    CGMapStyleContext *m_context;
    int m_8;
    const SGMapScrollRange *m_ranges;
    unsigned m_rangeCount;
    const SGMapScrollSteps *m_steps;
    unsigned m_stepCount;
};

void CGMapScrollParameters::update(int isStyleChanged)
{
    CHBTrace trace(&traceScrollParameters);
    if (isStyleChanged == 1) {
        m_ranges = 0;
        m_context->m_path.set(s_scrollParams, 6);
        m_rangeCount = findScrollRanges(&m_context->m_properties, m_context->m_path, &m_ranges);
    }
    if (m_rangeCount && m_ranges) {
        m_steps = 0;
        for (unsigned i = 0; i < m_rangeCount; i++) {
            if (m_context->m_scale >= m_ranges[i].m_from && m_context->m_scale <= m_ranges[i].m_to) {
                m_steps = &m_ranges[i].m_steps;
                m_stepCount = m_ranges[i].m_count;
                break;
            }
        }
    } else {
        m_steps = 0;
    }
}
