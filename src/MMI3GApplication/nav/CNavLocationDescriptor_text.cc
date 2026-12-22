/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN22CNavLocationDescriptor11setPositionEiiii=0x08e395dc _ZN22CNavLocationDescriptorC1ERKS_=0x08e3a690 _ZN13CNavContainerC1ERKS_=0x08e3ef74 _ZN13CNavContainerD1Ev=0x08e3ed6c _ZTV22CNavLocationDescriptor=0x09869a68 */
#include "CNavRISegmentInfoList.h"

int textToInt(const char *text) __asm__("FUN_08defacc");
extern const CHBTraceInfo descriptorDumpTrace __asm__("d_09d11094");
extern const char noText[] __asm__("s_09869ac0");
extern const char positionFormat[] __asm__("s_09869ac4");
extern const char signedFormat[] __asm__("s_09869acc");
extern const char unsignedFormat[] __asm__("s_09869ad0");
extern const char dateFormat[] __asm__("s_09869ad4");
extern const char textFormat[] __asm__("s_09869b60");
extern const char emptyTextFormat[] __asm__("s_09869b6c");

class CNavLocationNames {
public:
    int typeName(int type, CHBString &name) const __asm__("FUN_08e3f66c");
    int kindName(int kind, CHBString &name) const __asm__("FUN_08e3f618");
};

inline int isComplete(const CHBString &text)
{
    return (unsigned)text.length() >= (unsigned)text.size();
}

void CNavLocationDescriptor::setPosition(int type, int kind, int longitude, int latitude)
{
    m_type = type;
    m_kind = kind;
    CHBString text(noText);
    m_text = text;
    m_container.clear();
    m_value = longitude;
    if (kind != 18)
        latitude = 0;
    m_second = latitude;
    m_unsigned = 0;
}

int CNavLocationDescriptor::convertToText(int isFinal)
{
    int isConverted = 0;
    bool isKnown = true;
    if (m_kind != 1) {
        switch (m_kind) {
        case 18:
            m_text.format(positionFormat, m_value, m_second);
            break;
        case 3:
        case 5:
        case 7:
        case 10:
        case 11:
        case 14:
        case 15:
        case 20:
            m_text.format(signedFormat, m_value);
            break;
        case 2:
        case 4:
        case 6:
        case 16:
        case 17:
            m_text.format(unsignedFormat, m_unsigned);
            break;
        case 8:
        case 9:
        case 22:
            m_text.format(signedFormat, m_value);
            break;
        case 12: {
            unsigned value = m_value;
            m_text.format(dateFormat, (value >> 16) & 0xff, (value >> 8) & 0xff, value & 0xff);
            break;
        }
        case 13: {
            unsigned value = m_value;
            m_text.format(dateFormat, value >> 16, (value >> 8) & 0xff, value & 0xff);
            break;
        }
        default:
            isKnown = false;
        }
        if (isFinal && isKnown) {
            m_kind = 1;
            isConverted = 1;
        }
    }
    return isConverted;
}

void CNavLocationDescriptor::convertToPosition()
{
    if (m_type == 124 && m_kind == 1) {
        int length = 0;
        CHBStringIterator at = m_text.begin();
        CHBStringIterator end = m_text.end();
        for (at = m_text.begin(); at != end; ++at) {
            if (*at == ' ' || *at == ',')
                break;
            length++;
        }
        if (length < m_text.length() - 1 && length > 0) {
            CHBString text(m_text);
            CHBString number = m_text.left(length);
            int longitude = textToInt(number.c_str());
            int size = m_text.length() - length - 1;
            CHBString rest = m_text.mid(size);
            number = rest;
            int latitude = textToInt(number.c_str());
            setPosition(m_type, 18, longitude, latitude);
            m_text = text;
        }
    }
}

void CNavLocationDescriptor::dump() const
{
    CHBTrace trace(&descriptorDumpTrace);
    CHBString text;
    CNavLocationNames names;
    names.typeName(m_type, text);
    trace.info(text.c_str());
    names.kindName(m_kind, text);
    trace.info(text.c_str());
    if (m_text.length() != 0) {
        if (!isComplete(m_text))
            text.format(textFormat, m_text.c_str());
        else
            text.format(textFormat, m_text.c_str());
    } else
        text.format(emptyTextFormat);
    trace.info(text.c_str());
}

CNavLocationDescriptor::CNavLocationDescriptor(const CNavLocationDescriptor &other)
    : m_type(other.m_type), m_kind(other.m_kind), m_text(other.m_text), m_container(other.m_container), m_value(other.m_value), m_second(other.m_second), m_unsigned(other.m_unsigned)
{
}
