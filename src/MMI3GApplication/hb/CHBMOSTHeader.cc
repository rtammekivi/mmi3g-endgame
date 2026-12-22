/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBMOSTHeaderC1Ettthh=0x0808d18c _ZN13CHBMOSTHeaderC1Etttht=0x0808d130 _ZN13CHBMOSTHeaderC1Ethhtht=0x0808d18c _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringD1Ev=0x08077774 */
#define CHBSTRING_CAPACITY_CTOR
#include "CHBMOSTMessage.h"

extern const char eventDataFormat[] __asm__("s_093d7380");
extern const char headerFormat[] __asm__("s_093d73c0");

CHBString &CHBMOSTEventData::toString(CHBString &text) const
{
    text.reserve(*(unsigned *)(*(char **)&text + 4) + 42);
    CHBString part(42u);
    if (part.format(eventDataFormat, m_transferType, m_transferControl))
        text.append(part);
    return m_stream.toString(m_header.toString(text));
}

CHBMOSTHeader::CHBMOSTHeader(unsigned short deviceId, unsigned short fblockKey, unsigned short functionId,
                             unsigned char operation, unsigned short length)
{
    m_deviceId[0] = deviceId >> 8;
    m_deviceId[1] = deviceId;
    m_fblockKey[0] = fblockKey >> 8;
    m_fblockKey[1] = fblockKey;
    m_functionId[0] = functionId >> 8;
    m_functionId[1] = functionId;
    m_operation = operation;
    m_length[0] = length >> 8;
    m_length[1] = length;
    m_10 = 0;
}

static inline void setBigEndian(unsigned char *bytes, unsigned short value)
{
    bytes[0] = value >> 8;
    bytes[1] = value;
}

CHBMOSTHeader::CHBMOSTHeader(unsigned short deviceId, unsigned char fblockId, unsigned char instanceId,
                             unsigned short functionId, unsigned char operation, unsigned short length)
{
    m_deviceId[0] = deviceId >> 8;
    m_deviceId[1] = deviceId;
    m_fblockKey[0] = fblockId;
    m_fblockKey[1] = instanceId;
    setBigEndian(m_functionId, functionId);
    m_operation = operation;
    m_length[0] = length >> 8;
    m_length[1] = length;
    m_10 = 0;
}

CHBString &CHBMOSTHeader::toString(CHBString &text) const
{
    text.reserve(*(unsigned *)(*(char **)&text + 4) + 64);
    CHBString part(64u);
    part.format(headerFormat, deviceId(), fblockKey(), functionId(), operation(), length());
    text.append(part);
    return text;
}
