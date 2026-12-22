/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/sms -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#define CHBSTRING_UNSIGNED_AT
#include "CSmsPdu.h"

int smsMessageClass(int coding) __asm__("FUN_08f7b548");

int smsMessageClass(int coding)
{
    int messageClass = 0;
    if ((coding & 0xd0) == 0x10 || (coding & 0xf0) == 0xf0) {
        switch (coding & 3) {
        case 0:
            messageClass = 1;
            break;
        case 1:
            messageClass = 2;
            break;
        case 2:
            messageClass = 3;
            break;
        case 3:
            messageClass = 4;
            break;
        }
    }
    return messageClass;
}

int CSmsTextPdu::setText(const CHBString &text)
{
    int result = SmsOk;
    unsigned space = 140 - m_pdu->m_headerLength;
    m_text.setText(text);
    if (m_text.octets() > space)
        result = SmsTooLong;
    return result;
}

int CSmsTextPdu::text(CHBString &text)
{
    CSmsUserText::Coding coding = m_text.coding();
    if (coding == CSmsUserText::Gsm7 || coding == CSmsUserText::Ucs2) {
        text = m_text.text();
        return SmsOk;
    }
    return SmsNotPresent;
}

int CSmsTextPdu::binary(CHBString &hex)
{
    if (m_text.coding() == CSmsUserText::Binary) {
        hex = m_text.text();
        return SmsOk;
    }
    return SmsNotPresent;
}

int CSmsTextPdu::dataCoding(unsigned char &coding)
{
    switch (m_text.coding()) {
    case CSmsUserText::Gsm7:
        coding = 0;
        break;
    case CSmsUserText::Ucs2:
        coding = 8;
        break;
    case CSmsUserText::Binary:
        coding = 4;
        break;
    default:
        return SmsNotPresent;
    }
    switch (m_messageClass) {
    case 1:
        coding |= 0x10;
        break;
    case 2:
        coding |= 0x11;
        break;
    case 3:
        coding |= 0x12;
        break;
    case 4:
        coding |= 0x13;
        break;
    }
    return SmsOk;
}

int CSmsTextPdu::userDataLength(unsigned char &length)
{
    switch (m_text.coding()) {
    case CSmsUserText::Gsm7:
        if (m_pdu->m_hasHeader)
            length = (m_pdu->m_headerLength * 8u + 14) / 7 + m_text.units();
        else
            length = m_text.units();
        break;
    case CSmsUserText::Ucs2:
        if (m_pdu->m_hasHeader)
            length = m_pdu->m_headerLength + m_text.octets() + 1;
        else
            length = m_text.octets();
        break;
    case CSmsUserText::Binary:
        if (m_pdu->m_hasHeader)
            length = m_pdu->m_headerLength + m_text.octets() + 1;
        else
            length = m_text.octets();
        break;
    default:
        length = 0;
        break;
    }
    return SmsOk;
}

int CSmsTextPdu::decodeUserData(unsigned char coding, unsigned count, unsigned size, const unsigned char *data)
{
    int result = SmsOk;
    int scheme = coding;
    unsigned characters;
    m_messageClass = smsMessageClass(scheme);
    if ((scheme & 0xac) == 0 || (scheme & 0xf4) == 0xf0 || (scheme & 0xe0) == 0xc0) {
        unsigned bit = 0;
        characters = count;
        if (m_pdu->m_hasHeader) {
            unsigned header = m_pdu->m_headerLength;
            unsigned char fill = header % 7;
            bit = 6 - fill;
            characters -= (header * 8 + 14) / 7;
        }
        m_text.decodeGsm7(bit, characters, size, data);
    } else if ((scheme & 0xac) == 8 || (scheme & 0xf0) == 0xe0) {
        if (m_pdu->m_hasHeader)
            characters = (count - m_pdu->m_headerLength - 1) >> 1;
        else
            characters = count >> 1;
        if (!m_text.decodeUcs2(characters, size, data))
            result = SmsMalformed;
    } else if ((scheme & 0xac) == 4 || (scheme & 0xf4) == 0xf4) {
        m_text.decodeBinary(size, data);
    } else {
        result = SmsUnsupported;
    }
    return result;
}

int CSmsTextPdu::encodeUserData(CHBString &hex)
{
    int result = SmsOk;
    unsigned bit = 0;
    unsigned char octets[140];
    switch (m_text.coding()) {
    case CSmsUserText::Gsm7:
        if (m_pdu->m_hasHeader) {
            unsigned char fill = m_pdu->m_headerLength % 7u;
            bit = 6 - fill;
        }
        if (m_text.encodeGsm7(bit, 140 - m_pdu->m_headerLength, octets) != m_text.units())
            result = SmsTooLong;
        else
            smsOctetsToHex(m_text.octets(), octets, hex);
        break;
    case CSmsUserText::Ucs2:
        if (m_text.encodeUcs2(140 - m_pdu->m_headerLength, octets) != m_text.units())
            result = SmsTooLong;
        else
            smsOctetsToHex(m_text.octets(), octets, hex);
        break;
    case CSmsUserText::Binary:
        hex = m_text.text();
        break;
    }
    return result;
}
