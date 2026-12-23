/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN13CTileAccessorC2Ev=0x092467d8 _ZTV16CGdbTileAccessor=0x099f3358 _ZN16CGdbTileAccessorC1EPKvPK16CGdbTileElements=0x0924b6b4 strchr=0x0804ce00 */
#include "CGdbTileAccessor.h"

extern "C" char *strchr(const char *text, int character);

extern const CGnTraceContext traceFormDefault __asm__("d_099f3bd0");
extern const CGnTraceContext traceForm __asm__("d_099f3bdc");
extern const CGnTraceContext traceAttribute __asm__("d_099f3c00");
extern const CGnTraceContext traceBoundings __asm__("d_099f3c0c");
extern const CGnTraceContext traceNumberOfPoints __asm__("d_099f3c18");
extern const CGnTraceContext traceNoString __asm__("d_099f3c6c");
extern const CGnTraceContext traceNumberOfNames __asm__("d_099f3c78");
extern const char s_false[] __asm__("s_099f351c");
extern const char s_notImplemented[] __asm__("s_099f3524");
extern const char s_elementInRange[] __asm__("s_099f3644");
extern const char s_elementOutOfRange[] __asm__("s_099f3668");
extern const char s_string[] __asm__("s_099f39b0");
extern const char s_noString[] __asm__("s_099f39b4");
extern const char s_indexBehindMaximum[] __asm__("s_099f39c8");

CGdbTileAccessor::CGdbTileAccessor(const void *tile, const CGdbTileElements *elements)
    : m_tile(static_cast<const SGdbTileHeader *>(tile)), m_elements(elements), m_numberOfElements(elements->m_numberOfElements)
{
}

int CGdbTileAccessor::readForm(unsigned elementIndex) const
{
    if (elementIndex < m_numberOfElements) {
        const SGdbTileElement *element = m_elements->getElement(elementIndex);
        switch (element->m_type) {
        case GdbArea:
            return element->getAreaAttributes() & 64 ? 5 : 4;
        case GdbWay:
            return 2;
        case GdbPoint:
            return 1;
        default:
            GN_LIGHT_ASSERT(false, &traceFormDefault, GnWarning, 210, s_false, (s_notImplemented));
            return 0;
        }
    }
    GN_LIGHT_ASSERT(false, &traceForm, GnError, 216, s_elementInRange,
                    (s_elementOutOfRange, elementIndex, m_numberOfElements));
    return 0;
}

unsigned CGdbTileAccessor::readAttribute(unsigned elementIndex, int attribute) const
{
    unsigned result = 0;
    if (elementIndex < m_numberOfElements) {
        const SGdbTileElement *element = m_elements->getElement(elementIndex);
        switch (element->m_type) {
        case GdbWay: {
            unsigned attributes = element->getWayAttributes();
            switch (attribute) {
            case 1:
                result = attributes >> 20 & 7;
                break;
            case 2:
                result = attributes >> 9 & 3;
                break;
            case 3:
                result = attributes >> 29 & 1;
                break;
            default:
                result = 0;
                break;
            }
            break;
        }
        case GdbArea: {
            unsigned attributes = element->getAreaAttributes();
            if (attribute == 4)
                result = attributes >> 8 & 4095;
            break;
        }
        }
    } else {
        GN_LIGHT_ASSERT(false, &traceAttribute, GnError, 419, s_elementInRange,
                        (s_elementOutOfRange, elementIndex, m_numberOfElements));
    }
    return result;
}

void CGdbTileAccessor::readBoundings(unsigned elementIndex, STileRect &rect) const
{
    if (elementIndex < m_numberOfElements) {
        const SGdbTileElement *element = m_elements->getElement(elementIndex);
        rect.m_left = element->left();
        rect.m_top = element->bottom();
        rect.m_right = element->right();
        rect.m_bottom = element->top();
    } else {
        GN_LIGHT_ASSERT(false, &traceBoundings, GnError, 442, s_elementInRange,
                        (s_elementOutOfRange, elementIndex, m_numberOfElements));
        rect.clear();
    }
}

unsigned CGdbTileAccessor::readNumberOfPoints(unsigned elementIndex) const
{
    if (elementIndex < m_numberOfElements) {
        const SGdbTileElement *element = m_elements->getElement(elementIndex);
        if (element->m_type == GdbPoint)
            return 1;
        return element->m_numberOfPoints;
    }
    GN_LIGHT_ASSERT(false, &traceNumberOfPoints, GnError, 464, s_elementInRange,
                    (s_elementOutOfRange, elementIndex, m_numberOfElements));
    return 0;
}

unsigned CGdbTileAccessor::readNumberOfNames(unsigned elementIndex) const
{
    if (elementIndex < m_numberOfElements) {
        const SGdbTileElement *element = m_elements->getElement(elementIndex);
        unsigned short name = element->m_nameIndex;
        if (name == 0xffff)
            return 0;
        unsigned kind = element->m_nameKind;
        if (kind)
            return kind;
        const char *text = m_elements->getString(name + 0x3ff40000);
        if (!text) {
            GN_LIGHT_ASSERT(text, &traceNoString, GnError, 956, s_string, (s_noString));
            return 0;
        }
        unsigned short count = 1;
        for (text = strchr(text, '~'); text; text = strchr(text + 1, '~'))
            count++;
        return count;
    }
    GN_LIGHT_ASSERT(false, &traceNumberOfNames, GnError, 975, s_elementInRange, (s_indexBehindMaximum));
    return 0;
}

int compareNameReferences(const SGdbNameReference &first, const SGdbNameReference &second)
{
    const CGdbTileAccessor *accessor = first.m_accessor;
    const CGdbTileAccessor *otherAccessor = second.m_accessor;
    return accessor->m_elements->compareNames(accessor->m_elements->getElement(first.m_element), first.m_name,
                                              otherAccessor->m_elements,
                                              otherAccessor->m_elements->getElement(second.m_element), second.m_name);
}
