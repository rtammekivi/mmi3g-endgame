/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN17CGdbWayAttributesC1Ev=0x08cb3ca4 _ZN18CGdbAreaAttributesC1Ev=0x08cb3cf8 _ZN15CGdbElementTypeC1Ei=0x08caab44 */
#include "CGdbTileElements.h"

class CGdbWayAttributes {
public:
    CGdbWayAttributes();
    void set(unsigned value) __asm__("FUN_08cb3b54");

    unsigned m_value;
};

class CGdbAreaAttributes {
public:
    CGdbAreaAttributes();
    void set(unsigned value) __asm__("FUN_08cb3cb0");

    unsigned m_value;
};

extern const CGnTraceContext traceClass __asm__("d_099f45b4");
extern const char s_false[] __asm__("s_099f4478");
extern const char s_notImplemented[] __asm__("s_099f4480");

unsigned SGdbTileElement::getWayAttributes() const
{
    CGdbWayAttributes attributes;
    if (m_type == GdbWay)
        attributes.set(m_attributes);
    else
        attributes.set(0);
    return attributes.m_value;
}

unsigned SGdbTileElement::getAreaAttributes() const
{
    CGdbAreaAttributes attributes;
    if (m_type == GdbArea)
        attributes.set(m_attributes);
    else
        attributes.set(0);
    return attributes.m_value;
}

CGdbElementType SGdbTileElement::getPointAttributes() const
{
    return m_type == GdbPoint ? CGdbElementType(m_attributes) : CGdbElementType(0);
}

unsigned SGdbTileElement::getClass() const
{
    unsigned result = ~0u;
    switch (m_type) {
    case GdbArea:
        result = getAreaAttributes() & 63;
        break;
    case GdbWay:
        result = getWayAttributes() & 63;
        break;
    case GdbPoint:
        result = getPointAttributes().m_value & 1023;
        break;
    default:
        GN_LIGHT_ASSERT(false, &traceClass, GnWarning, 71, s_false, (s_notImplemented));
        break;
    }
    return result;
}
