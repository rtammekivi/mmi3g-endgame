/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec */
#include "CNavRISegmentInfoList.h"

extern const char noPositionText[] __asm__("s_09869b5c");
void writeSignedByte(CNavDataBuffer *buffer, signed char value) __asm__("FUN_08df0460");
void writeSignedShort(CNavDataBuffer *buffer, short value) __asm__("FUN_08df04e8");
void writeRawText(CNavDataBuffer *buffer, const CHBString &text) __asm__("FUN_08df073c");
void readSignedByte(CHBByteReader *reader, signed char &value) __asm__("FUN_08df0da4");
void readSignedShort(CHBByteReader *reader, short &value) __asm__("FUN_08df0e78");

bool CNavLocationDescriptor::writeValue(CNavDataBuffer &buffer, int kind) const
{
    bool isWritten = true;
    if (kind == 18) {
        int longitude = 0;
        int latitude = 0;
        getPosition(longitude, latitude);
        buffer.writeCount(longitude);
        buffer.writeCount(latitude);
    } else if (kind == 12) {
        int stored = 0;
        getValue(stored);
        unsigned value = stored;
        unsigned char first = value >> 16;
        unsigned char second = value >> 8;
        unsigned char third = value;
        buffer.writeByte(first);
        buffer.writeByte(second);
        buffer.writeByte(third);
    } else if (kind == 13) {
        int stored = 0;
        getValue(stored);
        unsigned value = stored;
        unsigned short first = value >> 16;
        unsigned char second = value >> 8;
        unsigned char third = value;
        buffer.writeShort(first);
        buffer.writeByte(second);
        buffer.writeByte(third);
    } else {
        switch (kind) {
        case 0:
            break;
        case 3:
        case 8:
        case 9: {
            int value = 0;
            getValue(value);
            writeSignedByte(&buffer, value);
            break;
        }
        case 2:
        case 16:
        case 17: {
            unsigned value = 0;
            getUnsigned(value);
            buffer.writeByte(value);
            break;
        }
        case 5:
        case 10:
        case 11:
        case 14:
        case 15:
        case 22: {
            int value = 0;
            getValue(value);
            writeSignedShort(&buffer, value);
            break;
        }
        case 4: {
            unsigned value = 0;
            getUnsigned(value);
            buffer.writeShort(value);
            break;
        }
        case 7:
        case 20: {
            int value = 0;
            getValue(value);
            buffer.writeCount(value);
            break;
        }
        case 6: {
            unsigned value = 0;
            getUnsigned(value);
            buffer.writeInt(value);
            break;
        }
        default:
            isWritten = false;
        }
    }
    return isWritten;
}

bool CNavLocationDescriptor::write(CNavDataBuffer &buffer) const
{
    bool isWritten = true;
    buffer.writeShort(m_type);
    buffer.writeByte(m_kind);
    if (m_kind == 1) {
        if (text().length() == 0 && m_type == 124)
            buffer.writeText(CHBString(noPositionText));
        else if (m_type == 121)
            writeRawText(&buffer, text());
        else
            buffer.writeText(text());
    } else if (m_kind == 21)
        container().write(buffer);
    else
        isWritten = writeValue(buffer, m_kind);
    return isWritten;
}

bool CNavLocationDescriptor::readValue(const CMostPayload &payload, int type, int kind)
{
    bool isRead = true;
    CHBByteReader reader(payload);
    if (kind == 18) {
        int longitude = 0;
        int latitude = 0;
        reader.readCount(longitude);
        reader.readCount(latitude);
        setPosition(type, 18, longitude, latitude);
    } else if (kind == 12) {
        unsigned char first = 0;
        unsigned char second = 0;
        unsigned char third = 0;
        reader.read(first);
        reader.read(second);
        reader.read(third);
        setPosition(type, 12, first << 16 | second << 8 | third, 0);
    } else if (kind == 13) {
        unsigned short first = 0;
        unsigned char second = 0;
        unsigned char third = 0;
        reader.read(first);
        reader.read(second);
        reader.read(third);
        setPosition(type, 13, first << 16 | second << 8 | third, 0);
    } else {
        switch (kind) {
        case 3:
        case 8:
        case 9: {
            signed char value = 0;
            readSignedByte(&reader, value);
            setPosition(type, kind, value, 0);
            break;
        }
        case 2:
        case 16:
        case 17: {
            unsigned char value = 0;
            reader.read(value);
            setUnsigned(type, kind, value);
            break;
        }
        case 5:
        case 10:
        case 11:
        case 14:
        case 15:
        case 22: {
            short value = 0;
            readSignedShort(&reader, value);
            setPosition(type, kind, value, 0);
            break;
        }
        case 4: {
            unsigned short value = 0;
            reader.read(value);
            setUnsigned(type, kind, value);
            break;
        }
        case 7:
        case 20: {
            int value = 0;
            reader.readCount(value);
            setPosition(type, kind, value, 0);
            break;
        }
        case 6: {
            int value = 0;
            reader.readInt(value);
            setUnsigned(type, kind, value);
            break;
        }
        case 0:
            setPosition(type, kind, 0, 0);
            break;
        default:
            isRead = false;
        }
    }
    if (isRead)
        convertToText(0);
    return isRead;
}

bool CNavLocationDescriptor::read(const CMostPayload &payload)
{
    bool isRead = true;
    CHBString text;
    unsigned char storedKind = 0;
    unsigned short storedType = 0;
    CHBByteReader reader(payload);
    reader.read(storedType);
    int type = storedType;
    reader.read(storedKind);
    int kind = storedKind;
    if (kind == 23)
        kind = 21;
    if (kind == 1) {
        reader.readText(STREAM_TEXT_MAXIMUM, text);
        setText(type, text);
        if (type == 124)
            convertToPosition();
    } else if (kind == 21) {
        setContainer(type, m_container);
        m_container.readFromStream(payload);
    } else if (m_kind > 22)
        isRead = false;
    else
        isRead = readValue(payload, type, kind);
    return isRead;
}
