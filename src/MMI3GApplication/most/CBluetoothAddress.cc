/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 _ZN11CHBByteListC2Ev=0x08085636 _ZN17CBluetoothAddressC1Ev=0x089d605c _ZN17CBluetoothAddressC1ERKS_=0x089d6094 _ZN17CBluetoothAddressC1ERK12CMostPayload=0x089d6348 _ZN17CBluetoothAddressD1Ev=0x089d6044 _ZN21CBluetoothDeviceClassC1Ev=0x089d5f1c _ZN20CtemicMostDeviceInfoC2Ev=0x089ed5b0 _ZN20CtemicMostDeviceInfoC2EPK12CMostMessage=0x089ed68c _ZTV25CtemicbluetoothDeviceInfo=0x09722e64 _ZN25CtemicbluetoothDeviceInfoC1Ev=0x089d5c40 _ZN25CtemicbluetoothDeviceInfoC1EPK12CMostMessage=0x089d5bdc _Znwj=0x0807e738 _ZN12CMostPayloadC1Ei=0x0807dc60 */
#include "CBluetoothAddress.h"

extern const char byteFormat[] __asm__("s_09722edc");
extern const char lastByteFormat[] __asm__("s_09722ee4");

CMostPayload CBluetoothDeviceClass::payload() const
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

int CBluetoothAddress::isEmpty() const
{
    int n = count();
    for (int i = 0; i < n; i++) {
        if ((*this)[i])
            return 0;
    }
    return 1;
}

CMostPayload CBluetoothAddress::payload() const
{
    CMostPayload payload;
    for (unsigned short i = 0; i < count(); i++)
        payload.append(&(*this)[i], 1);
    return payload;
}

CHBString CBluetoothAddress::toString() const
{
    int i = 0;
    int n = count();
    CHBString text;
    if (n > 0) {
        CHBString part;
        for (int i = 0; i < n - 1; i++) {
            part.format(byteFormat, (*this)[i]);
            text += part;
        }
        part.format(lastByteFormat, (*this)[n - 1]);
        text += part;
    }
    return text;
}

void CBluetoothAddress::clear()
{
    resize(0, 0);
    for (int i = 0; i < 6; i++)
        append(0);
}

void CBluetoothAddress::fromString(const char *text)
{
    unsigned char value = 0;
    int n = 6;
    unsigned char bytes[6];
    if (text) {
        for (; *text; text++) {
            if ((unsigned char)(*text - '0') < 10)
                value = value * 16 + *text - '0';
            else if ((unsigned char)(*text - 'A') < 6)
                value = value * 16 + *text - 'A' + 10;
            else if ((unsigned char)(*text - 'a') < 6)
                value = value * 16 + *text - 'a' + 10;
            else
                bytes[--n] = value;
        }
        bytes[--n] = value;
        resize(0, 0);
        for (n = 1; n < 7; n++)
            append(bytes[6 - n]);
    }
}

CBluetoothAddress::CBluetoothAddress(const CMostPayload &payload)
{
    const unsigned char *data = payload.data();
    for (unsigned i = 0; i < payload.size(); i++)
        append(data[i]);
}
