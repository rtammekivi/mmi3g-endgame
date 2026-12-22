/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/bt -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZTV16CBTDeviceAddress=0x09931384 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN11CBTByteListC1Ev=0x08085636 _ZN16CBTDeviceAddressC1ERK9CHBString=0x08f6e968 _ZN16CBTDeviceAddressC1ERK12CMostPayload=0x08f6eb00 */
#define CHBSTRING_UNSIGNED_AT
#include "CBTDeviceAddress.h"

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");

extern const char byteFormat[] __asm__("s_099313b0");
extern const char lastByteFormat[] __asm__("s_099313b8");
extern const char hexFormat[] __asm__("s_099313c0");

CMostPayload CBTDeviceAddress::payload() const
{
    CMostPayload payload;
    for (unsigned short i = 0; i < m_bytes.count(); i++)
        payload.append(&m_bytes[i], 1);
    return payload;
}

CHBString CBTDeviceAddress::toString() const
{
    int n = m_bytes.count();
    CHBString text;
    if (n > 0) {
        CHBString part;
        for (int i = 0; i < n - 1; i++) {
            part.format(byteFormat, m_bytes[i]);
            text += part;
        }
        part.format(lastByteFormat, m_bytes[n - 1]);
        text += part;
    }
    return text;
}

CBTDeviceAddress &CBTDeviceAddress::operator=(const CMostPayload &payload)
{
    const unsigned char *data = payload.data();
    unsigned i = 0;
    m_bytes.resize(0, i);
    for (; i < payload.size(); i++)
        m_bytes.append(data[i]);
    return *this;
}

CBTDeviceAddress::CBTDeviceAddress(const CHBString &text)
{
    int digit = 0;
    char digits[3] = {0};
    CHBString part;
    int value = 0;
    for (unsigned i = 0; i < (unsigned)text.length(); i++) {
        if (text.at(i) == ':' || text.at(i) == ' ')
            continue;
        if ((text.at(i) >= '0' && text.at(i) <= '9') || (text.at(i) >= 'a' && text.at(i) <= 'f')
            || (text.at(i) >= 'A' && text.at(i) <= 'F')) {
            digits[digit] = text.at(i);
            if (digit == 0) {
                digit = 1;
            } else {
                digit = 0;
                if (scanText(digits, hexFormat, &value) == 1 && value >= 0 && value <= 255) {
                    m_bytes.append(value);
                } else {
                    m_bytes.resize(0, 0);
                    break;
                }
            }
        } else {
            m_bytes.resize(0, 0);
            break;
        }
    }
}

CBTDeviceAddress::CBTDeviceAddress(const CMostPayload &payload)
{
    const unsigned char *data = payload.data();
    for (unsigned i = 0; i < payload.size(); i++)
        m_bytes.append(data[i]);
}

CMostPayload CBTDeviceClass::payload() const
{
    CMostPayload payload;
    unsigned char bytes[3];
    unsigned value = m_value;
    bytes[2] = value;
    value >>= 8;
    bytes[1] = value;
    value >>= 8;
    bytes[0] = value;
    payload.append(bytes, sizeof(bytes));
    return payload;
}

CMostPayload CBTServiceUuid::payload() const
{
    CMostPayload payload;
    unsigned char bytes[2];
    bytes[0] = m_value >> 8;
    bytes[1] = m_value;
    payload.append(bytes, sizeof(bytes));
    return payload;
}
