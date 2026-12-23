/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
#include "CGdbTileAccessor.h"

extern const CGnTraceContext traceKind __asm__("d_099f3be8");
extern const CGnTraceContext traceAttributes __asm__("d_099f3bf4");
extern const char s_false[] __asm__("s_099f351c");
extern const char s_notImplemented[] __asm__("s_099f36e0");
extern const char s_elementInRange[] __asm__("s_099f3644");
extern const char s_elementOutOfRange[] __asm__("s_099f3668");

inline unsigned hasFlag(unsigned value, unsigned flag)
{
    return value & flag;
}

void CGdbTileAccessor::readBasicAttributes(unsigned elementIndex, STileBasicAttributes &attributes) const
{
    attributes.m_29 = -1;
    attributes.m_26 = 0;
    attributes.m_27 = 0;
    if (elementIndex < m_numberOfElements) {
        const SGdbTileElement *element = m_elements->getElement(elementIndex);
        attributes.m_19 = element->m_3;
        attributes.m_20 = element->m_order;
        attributes.m_22 = ~-(element->m_nameIndex == -1);
        attributes.m_23 = element->m_rangeOffset != -1;
        attributes.m_25 = 0;
        attributes.m_8 = m_elements->getScale(element->m_maximumScale);
        attributes.m_12 = m_elements->getScale(element->m_minimumScale);
        attributes.m_30 = attributes.m_25;
        switch (element->m_type) {
        case GdbArea: {
            unsigned value = element->getAreaAttributes();
            attributes.m_18 = hasFlag(value, 64) ? 5 : 4;
            attributes.m_codes[STileBasicAttributes::CodeType] = 3;
            attributes.m_codes[STileBasicAttributes::CodeClass] = value & 63;
            attributes.m_codes[STileBasicAttributes::CodeLevel] = 0;
            attributes.m_codes[STileBasicAttributes::CodeKind] = 0;
            attributes.m_16 = element->m_numberOfPoints;
            attributes.m_24 = 0;
            attributes.m_28 = 0;
            break;
        }
        case GdbWay: {
            unsigned value = element->getWayAttributes();
            attributes.m_18 = 2;
            attributes.m_16 = element->m_numberOfPoints;
            unsigned roadClass = value & 63;
            if (roadClass <= 7) {
                attributes.m_codes[STileBasicAttributes::CodeType] = 1;
                attributes.m_codes[STileBasicAttributes::CodeClass] = roadClass << 2;
                attributes.m_codes[STileBasicAttributes::CodeLevel] = value >> 20 & 7;
                attributes.m_codes[STileBasicAttributes::CodeKind] = 0;
                attributes.m_25 = value >> 24 & 1;
                attributes.m_30 = attributes.m_25;
                if (hasFlag(value, 0x4000))
                    attributes.m_27 = 3;
                if (hasFlag(value, 0x2000))
                    attributes.m_26 = 4;
                else if (hasFlag(value, 0x800))
                    attributes.m_26 = 3;
                else if (hasFlag(value, 0x1000))
                    attributes.m_26 = 2;
                else
                    attributes.m_26 = 1;
            } else {
                attributes.m_codes[STileBasicAttributes::CodeType] = 3;
                attributes.m_codes[STileBasicAttributes::CodeClass] = roadClass;
                attributes.m_codes[STileBasicAttributes::CodeLevel] = 0;
                attributes.m_codes[STileBasicAttributes::CodeKind] = 0;
            }
            attributes.m_24 = value >> 9 & 3;
            attributes.m_28 = hasFlag(value, 0x40000000) ? 2 : hasFlag(value, 0x18000) != 0;
            break;
        }
        case GdbPoint: {
            unsigned value = element->getPointAttributes().m_value;
            attributes.m_18 = 1;
            attributes.m_16 = 1;
            if (!attributes.m_12)
                attributes.m_12 = m_elements->getDefaultScale(value >> 11 & 15);
            unsigned pointClass = value & 1023;
            if (pointClass - 67 <= 17) {
                attributes.m_codes[STileBasicAttributes::CodeType] = 5;
                attributes.m_codes[STileBasicAttributes::CodeClass] = pointClass;
                attributes.m_codes[STileBasicAttributes::CodeLevel] = 0;
                attributes.m_codes[STileBasicAttributes::CodeKind] = 0;
                attributes.m_29 = hasFlag(value, 1024) ? 0 : -1;
            } else {
                attributes.m_codes[STileBasicAttributes::CodeType] = 4;
                attributes.m_codes[STileBasicAttributes::CodeClass] = pointClass;
                attributes.m_codes[STileBasicAttributes::CodeLevel] = 0;
                attributes.m_codes[STileBasicAttributes::CodeKind] = 0;
            }
            attributes.m_24 = 0;
            attributes.m_28 = 0;
            break;
        }
        default:
            GN_LIGHT_ASSERT(false, &traceKind, GnWarning, 343, s_false, (s_notImplemented));
            attributes.m_18 = 0;
            attributes.m_codes[STileBasicAttributes::CodeType] = 0;
            attributes.m_16 = 0;
            break;
        }
    } else {
        GN_LIGHT_ASSERT(false, &traceAttributes, GnError, 353, s_elementInRange,
                        (s_elementOutOfRange, elementIndex, m_numberOfElements));
        attributes.m_codes[STileBasicAttributes::CodeType] = 0;
        attributes.m_18 = 0;
        attributes.m_22 = 0;
        attributes.m_23 = 0;
    }
}
