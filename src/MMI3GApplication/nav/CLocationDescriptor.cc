/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN13CNaviPositionC1Ev=0x08340410 _ZN13CNaviPositionC1ERKiS1_=0x080c0750 _ZN13CNaviPositionC1ERKS_=0x08340424 _ZN13CNaviPositionD1Ev=0x0834043a _ZN16CLocationElementC1Ev=0x08340884 _ZN16CLocationElementD1Ev=0x08340920 _ZN19CLocationDescriptorC1Ev=0x08343ed8 _ZN19CLocationDescriptorC1ERKS_=0x08343194 _ZN19CLocationDescriptorD1Ev=0x080ff20c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CLocationElement.h"

extern const char shortCountrySet[] __asm__("s_0948f0b8");
extern const char shortCountry[] __asm__("d_0948f0bc");
extern const char shortCountryAbbreviation[] __asm__("s_0948f0c0");
extern const char shortTown[] __asm__("d_0948f0c4");
extern const char shortStreet[] __asm__("d_0948f0c8");
extern const char shortJunction[] __asm__("d_0948f0cc");
extern const char shortHouseNumber[] __asm__("d_0948f0d0");
extern const char shortZipCode[] __asm__("d_0948f0d4");
extern const char shortTownCenter[] __asm__("s_0948f0d8");
extern const char shortPosition[] __asm__("s_0948f0dc");
extern const char shortIndexType[] __asm__("s_0948f0e0");
extern const char shortIndexValue[] __asm__("s_0948f0e8");
extern const char shortSegmentId[] __asm__("s_0948f0f4");

extern const char textEmptyDescriptor[] __asm__("s_0948f11c");
extern const char formatType[] __asm__("s_0948f128");
extern const char formatNextBytes[] __asm__("s_0948f130");
extern const char formatBytes[] __asm__("s_0948f140");
extern const char formatNextText[] __asm__("s_0948f150");
extern const char formatText[] __asm__("s_0948f15c");
extern const char formatNextPosition[] __asm__("s_0948f164");
extern const char formatPosition[] __asm__("s_0948f16c");
extern const char formatNextUnknown[] __asm__("s_0948f174");
extern const char formatUnknown[] __asm__("s_0948f184");
extern const char textNone[] __asm__("d_0948f0b4");
extern const char textPercent[] __asm__("d_0948f194");
extern const char textComma[] __asm__("d_0948f198");
extern const char formatPlain[] __asm__("s_0948f19c");

CHBString locationElementShortName(int type)
{
    switch (type) {
    case SELCRITDES_CountrySet:
        return CHBString(shortCountrySet);
    case SELCRITDES_COUNTRY:
        return CHBString(shortCountry);
    case SELCRITDES_CountryAbbreviation:
        return CHBString(shortCountryAbbreviation);
    case SELCRITDES_TOWN:
        return CHBString(shortTown);
    case SELCRITDES_STREET:
        return CHBString(shortStreet);
    case SELCRITDES_JUNCTION:
        return CHBString(shortJunction);
    case SELCRITDES_HOUSENUMBER:
        return CHBString(shortHouseNumber);
    case SELCRITDES_ZIP_CODE:
        return CHBString(shortZipCode);
    case SELCRITDES_TOWNCENTER:
        return CHBString(shortTownCenter);
    case SELCRITDES_GEOGRAPHICAL_POSITION:
        return CHBString(shortPosition);
    case SELCRITDES_IndexType:
        return CHBString(shortIndexType);
    case SELCRITDES_IndexValue:
        return CHBString(shortIndexValue);
    case SELCRITDES_SegmentId:
        return CHBString(shortSegmentId);
    default:
        return CHBString(locationElementTypeText(type));
    }
}

CHBString CLocationDescriptor::toString() const
{
    CHBString text;
    if (m_count == 0)
        return CHBString(textEmptyDescriptor);
    for (int i = 0; i < m_count; i++) {
        CHBString part;
        CHBString name = locationElementShortName(at(i).getType());
        if (name.length() == 0)
            name.format(formatType, at(i).getType());
        if (at(i).getType() == SELCRITDES_INTERNAL_DATA) {
            if (i > 0)
                part.format(formatNextBytes, name.c_str(), at(i).getText().length());
            else
                part.format(formatBytes, name.c_str(), at(i).getText().length());
        } else {
            switch (at(i).getFormat()) {
            case 1:
                if (i > 0)
                    part.format(formatNextText, name.c_str(), at(i).getText().c_str());
                else
                    part.format(formatText, name.c_str(), at(i).getText().c_str());
                break;
            case 18:
                if (i > 0)
                    part.format(formatNextPosition, name.c_str(), at(i).getPosition().toString().c_str());
                else
                    part.format(formatPosition, name.c_str(), at(i).getPosition().toString().c_str());
                break;
            default:
                if (i > 0)
                    part.format(formatNextUnknown, name.c_str());
                else
                    part.format(formatUnknown, name.c_str());
                break;
            }
        }
        text.append(part);
    }
    return text;
}

int CLocationDescriptor::findFrom(int index, int type) const
{
    int found = -1;
    for (int i = index; i < count() && found == -1; i++) {
        if (type == (int)at(i).getType())
            found = i;
    }
    return found;
}

int CLocationDescriptor::findLast(int type) const
{
    int found = -1;
    for (int i = m_count - 1; (i >= 0) & (found == -1); i--) {
        if (type == (int)at(i).getType())
            found = i;
    }
    return found;
}

CHBString &CLocationDescriptor::getDisplayText(CHBString &text) const
{
    text = textNone;
    int i = getCount();
    if (i != 0) {
        while (--i >= 0) {
            if ((*this)[i].getType() == SELCRITDES_IndexValue) {
                text = (*this)[i].getText();
                break;
            }
        }
    }
    if (text.length() == 0) {
        for (i = 0; i < getCount(); i++) {
            if ((*this)[i].getType() > SELCRITDES_POINTOFINTEREST && (*this)[i].getType() <= SELCRITDES_XAC_XacPoiLastItem) {
                text = (*this)[i].getText();
                break;
            }
        }
    }
    return text;
}

CHBString &CLocationDescriptor::getAssociatedText(int type, CHBString &text) const
{
    int index = find(type);
    if (index != -1) {
        int i = index + 1;
        if (i < getCount() && (*this)[i].getType() == SELCRITDES_REFINEBYASSOCIATION)
            text = (*this)[i].getText();
    }
    return text;
}

bool CLocationDescriptor::hasAssociatedText(int type) const
{
    int index = find(type);
    if (index != -1) {
        int i = index + 1;
        if (i < getCount())
            return (*this)[i].getType() == SELCRITDES_REFINEBYASSOCIATION;
    }
    return false;
}

int CLocationDescriptor::getCountrySetAbbreviation(CHBString &text) const
{
    int index = find(SELCRITDES_CountrySet);
    if (index >= 0) {
        int i = index + 1;
        if (i < getCount() && (*this)[i].getType() == SELCRITDES_CountryAbbreviation) {
            text = (*this)[i].getText();
            return 1;
        }
    }
    return 0;
}

int CLocationDescriptor::getCountryAbbreviation(CHBString &text) const
{
    int index = find(SELCRITDES_COUNTRY);
    if (index >= 0) {
        int i = index + 1;
        if (i < getCount() && (*this)[i].getType() == SELCRITDES_CountryAbbreviation) {
            text = (*this)[i].getText();
            return 1;
        }
    }
    return 0;
}

int CLocationDescriptor::getElement(int type, CLocationElement &element) const
{
    for (int i = 0; i < m_count; i++) {
        if (type == (int)at(i).getType()) {
            element = at(i);
            return 1;
        }
    }
    return 0;
}

int CLocationDescriptor::getPosition(int type, CNaviPosition &position) const
{
    CLocationElement element;
    if (getElement(type, element)) {
        position = element.getPosition();
        return 1;
    }
    return 0;
}

CHBString &CLocationDescriptor::getText(int type, CHBString &text) const
{
    CLocationElement element;
    if (getElement(type, element))
        text = element.getText();
    else
        text = textNone;
    return text;
}

int CLocationDescriptor::readText(int type, CHBString &text) const
{
    CLocationElement element;
    if (getElement(type, element)) {
        text = element.getText();
        return 1;
    }
    return 0;
}

CLocationDescriptor CLocationDescriptor::withoutPercent() const
{
    CLocationDescriptor result(*this);
    for (int i = 0; i < getCount(); i++) {
        CHBString text = result[i].getText();
        CHBStringIterator at = text.find(textPercent);
        if (at != text.end()) {
            text = text.replace(at, 1, textComma);
            result[i].setText(text);
        }
    }
    return result;
}

void CLocationDescriptor::setText(int type, const CHBString &text)
{
    for (int i = 0; i < getCount(); i++) {
        if ((int)(*this)[i].getType() == type) {
            (*this)[i].setText(text);
            break;
        }
    }
}

int CLocationDescriptor::extract(int type, CLocationDescriptor &target)
{
    int i = find(type);
    target.clear();
    if (i >= 0) {
        target.append((*this)[i++]);
        if (getCount() > i && (*this)[i].getType() == SELCRITDES_REFINEBYASSOCIATION)
            target.append((*this)[i]);
        return 1;
    }
    return 0;
}

void CLocationDescriptor::assign(const SLocationEntry *entries)
{
    reset();
    clear();
    for (int i = 0; entries && entries[i].m_type != -1; i++) {
        if (entries[i].m_text) {
            CHBString text;
            text.format(formatPlain, entries[i].m_text);
            appendText(entries[i].m_type, text);
        } else {
            CNaviPosition position(entries[i].m_longitude, entries[i].m_latitude);
            appendPosition(entries[i].m_type, position);
        }
    }
}

void CLocationDescriptor::truncateAt(int type)
{
    if (has(type)) {
        int index = find(type);
        for (int i = getCount() - index; i != 0; i--)
            removeAt(index);
    }
}

void CLocationDescriptor::removeWithAssociation(int type)
{
    int removed = 0;
    for (int i = 0; i < m_count; i++) {
        if (type == (int)at(i).getType() && !removed) {
            int next = i + 1;
            if (next < m_count && at(next).getType() == SELCRITDES_REFINEBYASSOCIATION)
                remove(next, next);
            remove(i, i);
            removed = 1;
        }
    }
}

void CLocationDescriptor::removeFirst(int type)
{
    int removed = 0;
    for (int i = 0; i < count() && !removed; i++) {
        if (type == (int)at(i).getType()) {
            remove(i, i);
            removed = 1;
        }
    }
}

int CLocationDescriptor::isSameTown(const CLocationDescriptor &other) const
{
    if (elements() == other.elements())
        return 1;
    if (contains(SELCRITDES_CountryAbbreviation) && other.contains(SELCRITDES_CountryAbbreviation)) {
        CLocationDescriptor left(*this);
        CLocationDescriptor right(other);
        left.removeFirst(SELCRITDES_COUNTRY);
        right.removeFirst(SELCRITDES_COUNTRY);
        return left == right;
    }
    return 0;
}
