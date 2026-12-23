/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: abs=0x0804cdac */
#include "CGdbRouteTileAccessor.h"

int absolute(int value) __asm__("abs");

extern const CGnTraceContext traceForm __asm__("d_099f4208");
extern const CGnTraceContext traceNumberOfPoints __asm__("d_099f422c");
extern const char s_elementInRange[] __asm__("s_099f3e90");
extern const char s_elementOutOfRange[] __asm__("s_099f3eb4");

int CGdbRouteTileAccessor::readForm(unsigned elementIndex) const
{
    CGnTraceScope trace(&traceForm);
    if (elementIndex >= m_numberOfElements)
        GN_ASSERT(&traceForm, GnError, 174, s_elementInRange, (s_elementOutOfRange, elementIndex, m_numberOfElements));
    return 2;
}

unsigned short CGdbRouteTileAccessor::readNumberOfPoints(unsigned elementIndex) const
{
    if (elementIndex < m_numberOfElements) {
        const SGdbRouteLine *line = m_routeTile->getLine(elementIndex);
        if (line->hasElement())
            return absolute(line->m_to - line->m_from) + 1;
        if (line->m_element == SGdbRouteLine::RouteVectors)
            return line->m_last + 1;
        return line->m_to;
    }
    GN_LIGHT_ASSERT(false, &traceNumberOfPoints, GnError, 354, s_elementInRange,
                    (s_elementOutOfRange, elementIndex, m_numberOfElements));
    return 0;
}
