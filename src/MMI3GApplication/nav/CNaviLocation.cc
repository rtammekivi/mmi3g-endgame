/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN13CNaviPositionC1Ev=0x08340410 _ZN13CNaviPositionC1ERKiS1_=0x080c0750 _ZN13CNaviPositionC1ERKS_=0x08340424 _ZN13CNaviPositionD1Ev=0x0834043a _ZN16CLocationElementC1Ev=0x08340884 _ZN16CLocationElementD1Ev=0x08340920 _ZN19CLocationDescriptorC1Ev=0x08343ed8 _ZN19CLocationDescriptorC1ERKS_=0x08343194 _ZN19CLocationDescriptorD1Ev=0x080ff20c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CLocationElement.h"

class CHBStringList {
public:
    void append(const CHBString &text) __asm__("FUN_08064d54");
};

extern const char textMemory[] __asm__("s_0948f1a0");
extern const char textPoiOnRoute[] __asm__("s_0948f1a4");
extern const char textColon[] __asm__("s_0948f1b0");
extern const char textNothing[] __asm__("d_0948f1b4");
extern const char textDetail[] __asm__("s_0948f1b8");
extern const char textGuidable[] __asm__("s_0948f1c4");
extern const char formatName[] __asm__("s_0948f1e8");
extern const char formatPrimary[] __asm__("s_0948f1f4");
extern const char formatDetail[] __asm__("s_0948f204");
extern const char formatGuidable[] __asm__("s_0948f214");

int CNaviLocation::hasDisplayText() const
{
    CHBString detail;
    CHBString primary;
    return m_detail.getDisplayText(detail).length() != 0 || m_primary.getDisplayText(primary).length() != 0;
}

CHBString CNaviLocation::getDisplayText() const
{
    CHBString text;
    if (m_detail.getDisplayText(text).length() == 0)
        m_primary.getDisplayText(text);
    return text;
}

int CNaviLocation::isFromMemory() const
{
    const CLocationDescriptor &detail = m_detail;
    for (int i = detail.getCount() - 1; i >= 0; i--) {
        if (detail[i].getType() == SELCRITDES_MMI_INTERNAL_DATA_PLUS_2 && detail[i].getText() == CHBString(textMemory))
            return 1;
    }
    return 0;
}

int CNaviLocation::getPosition(CNaviPosition &position) const
{
    if (m_guidable.getPosition(SELCRITDES_GEOGRAPHICAL_POSITION, position))
        return 1;
    if (m_detail.getPosition(SELCRITDES_GEOGRAPHICAL_POSITION, position))
        return 1;
    if (m_primary.getPosition(SELCRITDES_GEOGRAPHICAL_POSITION, position))
        return 1;
    return 0;
}

CHBString CNaviLocation::toString() const
{
    return (!m_name.isEmpty() ? m_name + CHBString(textColon) : CHBString(textNothing)) + m_primary.toString() + (m_detail.isEmpty() ? CHBString(textNothing) : CHBString(textDetail) + m_detail.toString()) + (m_guidable.isEmpty() ? CHBString(textNothing) : CHBString(textGuidable) + m_guidable.toString());
}

int CNaviLocation::operator==(const CNaviLocation &other) const
{
    return m_primary == other.m_primary && m_detail == other.m_detail && m_guidable == other.m_guidable && m_name == other.m_name;
}

void CNaviLocation::setOnRoute(const CLocationDescriptor &descriptor)
{
    CLocationDescriptor primary;
    CLocationDescriptor detail(descriptor);
    CLocationDescriptor guidable;
    detail.appendText(SELCRITDES_MMI_INTERNAL_DATA_PLUS_2, textPoiOnRoute);
    CNaviPosition position;
    if (detail.getPosition(SELCRITDES_GEOGRAPHICAL_POSITION, position))
        guidable.insertPosition(0, SELCRITDES_GEOGRAPHICAL_POSITION, position);
    CLocationElement element;
    if (detail.getElement(SELCRITDES_INTERNAL_DATA, element))
        guidable.append(element);
    m_primary = primary;
    m_detail = detail;
    m_guidable = guidable;
    m_name = textNothing;
}

int CNaviLocation::isSamePlace(const CNaviLocation &other) const
{
    if (hasDisplayText() && other.hasDisplayText() && !m_detail.isEmpty() && !other.m_detail.isEmpty()) {
        CLocationDescriptor left(m_detail);
        CLocationDescriptor right(other.m_detail);
        left.removeFirst(SELCRITDES_DIRECTION);
        left.removeFirst(SELCRITDES_AIR_DISTANCE);
        right.removeFirst(SELCRITDES_DIRECTION);
        right.removeFirst(SELCRITDES_AIR_DISTANCE);
        if (getDisplayText() == other.getDisplayText()) {
            CNaviPosition leftPosition;
            CNaviPosition rightPosition;
            if (left.getPosition(SELCRITDES_GEOGRAPHICAL_POSITION, leftPosition) && right.getPosition(SELCRITDES_GEOGRAPHICAL_POSITION, rightPosition) && leftPosition == rightPosition) {
                left.removeFirst(SELCRITDES_INTERNAL_DATA);
                right.removeFirst(SELCRITDES_INTERNAL_DATA);
            }
        }
        return left.isSameTown(right);
    }
    if (!hasDisplayText() && !other.hasDisplayText() && !m_primary.isEmpty() && !other.m_primary.isEmpty())
        return m_primary.isSameTown(other.m_primary);
    if (!m_guidable.isEmpty() && !other.m_guidable.isEmpty() && m_guidable.isSameTown(other.m_guidable))
        return 1;
    if (!m_detail.isEmpty() && !other.m_detail.isEmpty() && m_detail.isSameTown(other.m_detail))
        return 1;
    if (!m_primary.isEmpty() && !other.m_primary.isEmpty() && m_primary.isSameTown(other.m_primary))
        return 1;
    return m_primary.isSameTown(other.m_primary) && m_detail.isSameTown(other.m_detail) && m_guidable.isSameTown(other.m_guidable) && m_name == other.m_name;
}

CHBStringList &CNaviLocation::dump(CHBStringList &lines) const
{
    CHBString line;
    if (m_name.length() != 0) {
        line.format(formatName, m_name.c_str());
        lines.append(line);
    }
    line.format(formatPrimary, primary().toString().c_str());
    lines.append(line);
    line.format(formatDetail, detail().toString().c_str());
    lines.append(line);
    line.format(formatGuidable, guidable().toString().c_str());
    lines.append(line);
    return lines;
}
