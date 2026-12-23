#ifndef CGMAPSTYLECONTEXT_H
#define CGMAPSTYLECONTEXT_H

#pragma interface
#include "CGMapStyleProperties.h"

inline void *operator new(unsigned, void *memory) throw()
{
    return memory;
}

struct SGMapStyleShadow {
    int m_words[3];
};

struct SGMapStyleShadowRange {
    unsigned m_from;
    unsigned m_to;
    SGMapStyleShadow m_shadow;
};

class CGMapStyleContext {
public:
    int shadowRanges(const SGMapStyleShadowRange **ranges) { return findShadowRanges(&m_properties, m_path, ranges); }

    static int findShadowRanges(const CGMapStyleProperties *properties, const CGMapStylePath &path,
                                const SGMapStyleShadowRange **ranges) __asm__("FUN_08d1d0a4");

    int m_reserved[7];
    CGMapStyleProperties m_properties;
    CGMapStylePath m_path;
    unsigned m_scale;
};

#endif
