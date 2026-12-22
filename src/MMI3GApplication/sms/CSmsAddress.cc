/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/sms -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CSmsUserTextC1Ev=0x08f78e58 _ZN12CSmsUserTextD1Ev=0x08f78e7c memcpy=0x08049910 */
#define CHBSTRING_UNSIGNED_AT
#include "CSmsPdu.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);

extern const char internationalPrefix[] __asm__("s_099355b0");

unsigned smsTextToDigits(unsigned size, unsigned char *digits, const CHBString &text) __asm__("FUN_08f7cf9c");
unsigned smsDigitsToText(unsigned count, const unsigned char *digits, CHBString &text) __asm__("FUN_08f7d040");

unsigned smsTextToDigits(unsigned size, unsigned char *digits, const CHBString &text)
{
    unsigned i = 0;
    unsigned n = 0;
    unsigned length = text.length();
    if (digits) {
        for (; (n < size) & (i < length); i++) {
            unsigned c = text.at(i);
            unsigned char digit;
            if (c >= '0' && c <= '9')
                digit = c - '0';
            else if (c == '*')
                digit = 10;
            else if (c == '#')
                digit = 11;
            else
                break;
            if (i & 1) {
                digits[n] = (digits[n] & 0xf) | (digit << 4);
                n++;
            } else {
                digits[n] = digit | 0xf0;
            }
        }
    }
    return i;
}

unsigned smsDigitsToText(unsigned count, const unsigned char *digits, CHBString &text)
{
    unsigned i = 0;
    if (digits) {
        unsigned n = 0;
        for (; i < count; i++) {
            unsigned digit;
            if (i & 1) {
                digit = (digits[n] & 0xf0) >> 4;
                n++;
            } else {
                digit = digits[n] & 0xf;
            }
            char c;
            if (digit <= 9)
                c = digit + '0';
            else if (digit == 10)
                c = '*';
            else if (digit == 11)
                c = '#';
            else
                break;
            char piece[2];
            piece[0] = c;
            piece[1] = 0;
            text += piece;
        }
    }
    return i;
}

unsigned CSmsAddress::decode(unsigned size, const unsigned char *data, unsigned count)
{
    unsigned used = 0;
    if (count > 40)
        m_length = 40;
    else
        m_length = count;
    unsigned char octets = (m_length + 1) >> 1;
    if (size > octets + 1u) {
        if (data) {
            unsigned char type = *data++;
            m_type = type & 0x70;
            m_plan = type & 0xf;
            memcpy(m_digits.m_digits, data, octets);
            used = octets + 1;
        }
    }
    return used;
}

int CSmsAddress::setText(const CHBString &text)
{
    CHBStringIterator from = text.begin();
    unsigned length = text.length();
    if (length != 0) {
        if (text.at(0) == '+') {
            m_type = International;
            m_plan = 1;
            from++;
            length--;
        } else {
            m_type = UnknownType;
            m_plan = 1;
        }
    }
    m_length = smsTextToDigits(20, m_digits.m_digits, text.mid(from));
    return m_length == length;
}

CHBString CSmsAddress::text() const
{
    CHBString digits;
    CSmsUserText userText;
    CHBString result;
    switch (m_type) {
    case International:
        smsDigitsToText(m_length, m_digits.m_digits, digits);
        result = CHBString(internationalPrefix) + digits;
        break;
    case Alphanumeric:
        userText.decodeGsm7(0, m_length * 4 / 7, (m_length + 1) >> 1, m_digits.m_digits);
        result = userText.text();
        break;
    default:
        smsDigitsToText(m_length, m_digits.m_digits, digits);
        result = digits;
        break;
    }
    return result;
}

unsigned CSmsAddress::decodeServiceCentre(unsigned size, const unsigned char *data)
{
    unsigned used = 0;
    if (bothSet(size != 0, data != 0)) {
        unsigned octets = *data;
        used = 1;
        if (octets != 0) {
            unsigned index = decode(size - 1, data + 1, octets * 2 - 2);
            used = index + 1;
            if (data[index] >> 4 == 15)
                m_length--;
        }
    }
    return used;
}

unsigned CSmsAddress::decode(unsigned size, const unsigned char *data)
{
    unsigned used = 0;
    if (bothSet(size != 0, data != 0)) {
        unsigned count = *data++;
        used = decode(size - 1, data, count) + 1;
    }
    return used;
}
