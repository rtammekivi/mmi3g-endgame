/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/sms -Isrc/MMI3GApplication/sms -Isrc/MMI3GApplication/sms -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9CHBStringD1Ev=0x08077774 _ZTV12CSmsUserText=0x09934ea8 */
#pragma interface "CSmsUserText.cc"
#define CHBSTRING_UNSIGNED_AT
#include "CHBString.h"

class CGGSMAlphabet {
public:
    void reset() __asm__("FUN_08f7ab60");
    CHBString decode(unsigned code) __asm__("FUN_08f7ab78");
    int encode(unsigned code, int &value, int &bits) __asm__("FUN_08f7af94");
};

extern CGGSMAlphabet gsmAlphabet __asm__("d_09d76b0c");

int ucs2ToString(const unsigned short *text, CHBString &string, unsigned size) __asm__("FUN_08c79e28");
int stringToUcs2(const CHBString &string, unsigned short *text, unsigned *size) __asm__("FUN_08c79f8c");
unsigned smsHexToOctets(unsigned size, unsigned char *octets, const CHBString &text) __asm__("FUN_08f77c10");

class CSmsUserText {
public:
    enum Coding {
        Gsm7 = 1,
        Ucs2,
        Binary,
    };

    virtual ~CSmsUserText();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void setText(const CHBString &text) __asm__("FUN_08f78fc4");
    void decodeGsm7(unsigned bit, unsigned count, unsigned size, const unsigned char *data) __asm__("FUN_08f78ecc");
    unsigned encodeGsm7(unsigned bits, unsigned size, unsigned char *data) const __asm__("FUN_08f79088");
    int decodeUcs2(unsigned count, unsigned size, const unsigned char *data) __asm__("FUN_08f791d8");
    unsigned encodeUcs2(unsigned size, unsigned char *data) const __asm__("FUN_08f792b4");
    int setBinary(const CHBString &hex) __asm__("FUN_08f7936c");
    unsigned fittingLength(unsigned from, unsigned octets) const __asm__("FUN_08f79428");
    int setCoding(const Coding &coding) __asm__("FUN_08f7947c");

private:
    CHBString m_text;
    Coding m_coding;
    unsigned m_octets;
};

inline int bothSet(int a, int b)
{
    return a & b;
}

inline int eitherSet(int a, int b)
{
    return a | b;
}

void CSmsUserText::decodeGsm7(unsigned bit, unsigned count, unsigned size, const unsigned char *data)
{
    m_text.truncate(0);
    gsmAlphabet.reset();
    if (bothSet(data != 0, size != 0) && bit <= 7) {
        unsigned used = 1;
        unsigned value = data[0] >> bit;
        unsigned bits = 8 - bit;
        unsigned n = 0;
        while (eitherSet(bits > 6, used < size) && n < count) {
            if (bits > 6) {
                m_text.append(gsmAlphabet.decode(value & 0x7f));
                bits -= 7;
                n++;
                value >>= 7;
            } else {
                value |= data[used++] << bits;
                bits += 8;
            }
        }
        m_coding = Gsm7;
        m_octets = used;
    }
}

void CSmsUserText::setText(const CHBString &text)
{
    unsigned length = text.length();
    Coding coding = Gsm7;
    unsigned octets = (length * 7 + 7) / 8;
    for (unsigned i = 0; (i < length) & (coding == Gsm7); i++) {
        int value, bits;
        if (!gsmAlphabet.encode(text.at(i), value, bits)) {
            coding = Ucs2;
            octets = length * 2;
        }
    }
    m_text = text;
    m_coding = coding;
    m_octets = octets;
}

unsigned CSmsUserText::encodeGsm7(unsigned fillBits, unsigned size, unsigned char *data) const
{
    unsigned n = 0;
    unsigned position = 0;
    unsigned length = m_text.length();
    if (data) {
        unsigned value = 0;
        unsigned bits = fillBits;
        if (m_coding == Gsm7) {
            while (n < size && eitherSet(bits > 7, position < length)) {
                if (bits > 7) {
                    data[n++] = value;
                    value >>= 8;
                    bits -= 8;
                } else {
                    int code, width;
                    if (gsmAlphabet.encode(m_text.at(position++), code, width)) {
                        value |= code << bits;
                        bits += width;
                    }
                }
            }
            if (bothSet(n < size, bits != 0))
                data[n++] = value;
        }
    }
    return position;
}

int CSmsUserText::decodeUcs2(unsigned count, unsigned size, const unsigned char *data)
{
    int decoded = 0;
    unsigned short *buffer = new unsigned short[count];
    CHBString text;
    if (data) {
        unsigned i = 0;
        unsigned n = 0;
        for (; (n < count) & (i < size); i++) {
            if (i & 1)
                buffer[n++] |= data[i];
            else
                buffer[n] = data[i] << 8;
        }
        if (n == count && ucs2ToString(buffer, text, count)) {
            setText(text);
            decoded = 1;
        }
    }
    delete[] buffer;
    return decoded;
}

unsigned CSmsUserText::encodeUcs2(unsigned size, unsigned char *data) const
{
    unsigned length = m_text.length();
    unsigned short *buffer = new unsigned short[length];
    unsigned n = 0;
    if (data) {
        stringToUcs2(m_text, buffer, &length);
        for (unsigned i = 0; (n < length) & (i < size); i++) {
            if (i & 1) {
                data[i] = buffer[n];
                n++;
            } else {
                data[i] = (buffer[n] & 0xff00) >> 8;
            }
        }
    }
    delete[] buffer;
    return n;
}

int CSmsUserText::setBinary(const CHBString &hex)
{
    int valid = 0;
    unsigned size = (unsigned)hex.length() / 2;
    unsigned char *buffer = new unsigned char[size];
    if (size == smsHexToOctets(size, buffer, hex)) {
        m_text = hex;
        valid = 1;
        m_octets = size;
        m_coding = Binary;
    }
    delete[] buffer;
    return valid;
}

unsigned CSmsUserText::fittingLength(unsigned from, unsigned octets) const
{
    unsigned n;
    switch (m_coding) {
    case Gsm7:
        n = octets * 8 / 7;
        break;
    case Ucs2:
        n = octets / 2;
        break;
    default:
        n = 0;
        break;
    }
    if (from + n > (unsigned)m_text.length())
        n = m_text.length() - from;
    return n;
}

int CSmsUserText::setCoding(const Coding &coding)
{
    int accepted = 0;
    if (m_coding == coding) {
        accepted = 1;
    } else if (m_coding == Gsm7 && coding == Ucs2) {
        m_coding = coding;
        m_octets = m_text.length() * 2;
        accepted = 1;
    }
    return accepted;
}
