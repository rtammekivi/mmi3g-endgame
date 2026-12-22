/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZN13CShortPayloadC1Ev=0x08e9f4f0 _ZN12CEnumPayloadC1Ev=0x08e9f570 _ZN20CUnsignedLongPayloadC1Ev=0x08e9f870 _ZN18CSignedLongPayloadC1Ev=0x08e9f8f0 _ZN17CLongitudePayloadC1Ev=0x08e9f970 */
#include "MOSTStream.h"

enum ENavParameterType {
    NAV_NONE,
    NAV_TEXT,
    NAV_BYTE,
    NAV_FLAG,
    NAV_SHORT,
    NAV_SIGNED_SHORT,
    NAV_LONG,
    NAV_SIGNED_LONG,
    NAV_POINT = 18,
    NAV_COORDINATE = 20,
    NAV_BLOCK,
    NAV_ENUM,
    NAV_TYPES
};

class ITextFormatter {
public:
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void v12();
    virtual void v16();
    virtual void v20();
    virtual void v24();
    virtual int appendInt(int value, const char *format);
    virtual int appendUnsigned(unsigned int value, const char *format);
    virtual void v36();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void clear();
};

class CNavParameter {
public:
    int getType() __asm__("FUN_08e9f190");
    int getType(int *type) __asm__("FUN_08e9f1ec");
    int read(const unsigned char *buffer, unsigned int size, const unsigned char **position) __asm__("FUN_08e9f210");

private:
    int m_0;
    unsigned int m_size;
    const unsigned char *m_data;
};

#define PAYLOAD(name, type, valueName) \
    class name { \
    public: \
        name(); \
        const type &getValue() const __asm__(valueName); \
        type m_value; \
    }

PAYLOAD(CShortPayload, unsigned short, "FUN_08e9ea28");
PAYLOAD(CEnumPayload, unsigned short, "FUN_08e9ee78");
PAYLOAD(CUnsignedLongPayload, unsigned int, "FUN_08e9eab8");
PAYLOAD(CSignedLongPayload, int, "FUN_08e9eb00");
PAYLOAD(CLongitudePayload, int, "FUN_08e9edb0");

class CPayloadBuffer {
public:
    void init() __asm__("FUN_0820e148");

private:
    unsigned short m_length;
    const char *m_data __attribute__((packed));
};

class CShortEnumPayload;
class CSignedBytePayload;
class CTextPayload;

#define READ_PARAMETERS const unsigned char *buffer, unsigned int size, const unsigned char **position
#define FORMAT_PARAMETERS READ_PARAMETERS, int target, int option

ITextFormatter *getFormatter(int target) __asm__("FUN_0820ed3a");
int readType(READ_PARAMETERS, int *type) __asm__("FUN_08e9eec0");
int readTag(READ_PARAMETERS, int *tag) __asm__("FUN_08e9eefc");
int isEncodingValid(int encoding) __asm__("FUN_08e9f004");
int readPayload(READ_PARAMETERS, CShortPayload *value) __asm__("FUN_08e9ea38");
int readPayload(READ_PARAMETERS, CEnumPayload *value) __asm__("FUN_08e9ee88");
int readPayload(READ_PARAMETERS, CUnsignedLongPayload *value) __asm__("FUN_08e9eac8");
int readPayload(READ_PARAMETERS, CSignedLongPayload *value) __asm__("FUN_08e9eb10");
int readPayload(READ_PARAMETERS, CLongitudePayload *value) __asm__("FUN_08e9edc0");
int formatPoint(ITextFormatter *formatter, const int *point) __asm__("FUN_08e9efb8");
int skipValue(READ_PARAMETERS) __asm__("FUN_08e9f01c");
int formatText(READ_PARAMETERS, int target) __asm__("FUN_08e9f108");
int formatByte(FORMAT_PARAMETERS) __asm__("FUN_08e9f298");
int formatSignedByte(FORMAT_PARAMETERS) __asm__("FUN_08e9f304");
int formatFlag(FORMAT_PARAMETERS) __asm__("FUN_08e9f384");
int formatByteEnum(FORMAT_PARAMETERS) __asm__("FUN_08e9f404");
int formatByteSet(FORMAT_PARAMETERS) __asm__("FUN_08e9f484");
int formatShort(FORMAT_PARAMETERS) __asm__("FUN_08e9f504");
int formatEnum(FORMAT_PARAMETERS) __asm__("FUN_08e9f584");
int formatSignedShort(FORMAT_PARAMETERS) __asm__("FUN_08e9f604");
int formatShortEnum(FORMAT_PARAMETERS) __asm__("FUN_08e9f684");
int formatShortSet(FORMAT_PARAMETERS) __asm__("FUN_08e9f704");
int formatSpeed(FORMAT_PARAMETERS) __asm__("FUN_08e9f784");
int formatHeading(FORMAT_PARAMETERS) __asm__("FUN_08e9f804");
int formatLong(FORMAT_PARAMETERS) __asm__("FUN_08e9f884");
int formatSignedLong(FORMAT_PARAMETERS) __asm__("FUN_08e9f904");
int formatCoordinate(FORMAT_PARAMETERS) __asm__("FUN_08e9f984");
int formatPosition(FORMAT_PARAMETERS) __asm__("FUN_08e9f9f0");
int formatBlock(FORMAT_PARAMETERS) __asm__("FUN_08e9fa58");
int formatValue(const unsigned char *buffer, unsigned int size, int target) __asm__("FUN_08e9fad0");
int getLongType(const unsigned int *value) __asm__("FUN_08e9fd7c");
int getPointType(const int *value) __asm__("FUN_08e9ff50");
int writeLongValue(char *buffer, unsigned int size, unsigned int *position, const unsigned int *value) __asm__("FUN_082044f0");
int writePointValue(char *buffer, unsigned int size, unsigned int *position, const int *value) __asm__("FUN_08204538");
int readTextValue(READ_PARAMETERS, unsigned int *value) __asm__("FUN_08e9fe38");
int readLongValue(READ_PARAMETERS, unsigned int *value) __asm__("FUN_08e9eac8");
int writeLongParameter(char *buffer, unsigned int size, const int *id, const unsigned int *value) __asm__("FUN_08e9fd8c");
int readLongParameter(const unsigned char *buffer, unsigned int size, unsigned int *value) __asm__("FUN_08e9fea4");
int writePointParameter(char *buffer, unsigned int size, const int *id, const int *value) __asm__("FUN_08e9ff60");
int readTextPoint(READ_PARAMETERS, int *value) __asm__("FUN_08ea000c");
int readPointValue(READ_PARAMETERS, int *value) __asm__("FUN_08e9ed78");
int readPointParameter(const unsigned char *buffer, unsigned int size, int *value) __asm__("FUN_08ea0070");
int getShortEnumType(const CShortEnumPayload *value) __asm__("FUN_08ea011c");
int readTextShortEnum(READ_PARAMETERS, CShortEnumPayload *value) __asm__("FUN_08ea012c");
int readShortEnumValue(READ_PARAMETERS, CShortEnumPayload *value) __asm__("FUN_08e9ee08");
int readShortEnumParameter(const unsigned char *buffer, unsigned int size, CShortEnumPayload *value) __asm__("FUN_08ea0190");
int getSignedByteType(const CSignedBytePayload *value) __asm__("FUN_08ea023c");
int readTextSignedByte(READ_PARAMETERS, CSignedBytePayload *value) __asm__("FUN_08ea024c");
int readSignedByteValue(READ_PARAMETERS, CSignedBytePayload *value) __asm__("FUN_08e9ecf8");
int readSignedByteParameter(const unsigned char *buffer, unsigned int size, CSignedBytePayload *value) __asm__("FUN_08ea02b8");
int getBlockType(const CPayloadBuffer *value) __asm__("FUN_08ea0364");
int writeBlockValue(char *buffer, unsigned int size, unsigned int *position, const CPayloadBuffer *value) __asm__("FUN_0820ccb8");
int writeBlockParameter(char *buffer, unsigned int size, const int *id, const CPayloadBuffer *value) __asm__("FUN_08ea0374");
int getTextType(const CTextPayload *value) __asm__("FUN_08ea0420");
int writeTextValue(char *buffer, unsigned int size, unsigned int *position, const CTextPayload *value) __asm__("FUN_0820449c");
int writeTextParameter(char *buffer, unsigned int size, const int *id, const CTextPayload *value) __asm__("FUN_08ea0430");
int readTextBlock(READ_PARAMETERS, CPayloadBuffer *value) __asm__("FUN_08ea04dc");
int readBlockValue(READ_PARAMETERS, CPayloadBuffer *value) __asm__("FUN_08e9ee40");
int readBlockParameter(const unsigned char *buffer, unsigned int size, CPayloadBuffer *value) __asm__("FUN_08ea0540");

extern const char emptyText[] __asm__("s_0987ef30");
extern const char emptyText2[] __asm__("s_0987ef34");
extern const char emptyText3[] __asm__("s_0987ef38");
extern const char emptyText4[] __asm__("s_0987ef3c");
extern const char emptyText5[] __asm__("s_0987ef40");

int formatPoint(ITextFormatter *formatter, const int *point)
{
    return formatter->appendInt(point[0], emptyText) && formatter->appendInt(point[1], emptyText2);
}

int skipValue(const unsigned char *buffer, unsigned int size, const unsigned char **position)
{
    int result = 1;
    int type;
    readType(buffer, size, position, &type);
    switch (type) {
    case NAV_TEXT: {
        const char *text = 0;
        int encoding;
        result = 0;
        if (readString(buffer, size, position, &encoding, &text) && text && isEncodingValid(encoding))
            result = 1;
        break;
    }
    case NAV_BYTE:
    case NAV_FLAG:
    case 8:
    case 9:
    case 16:
    case 17:
        *position += 1;
        result = 1;
        break;
    case NAV_SHORT:
    case NAV_SIGNED_SHORT:
    case 10:
    case 11:
    case 14:
    case 15:
    case NAV_ENUM:
        *position += 2;
        result = 1;
        break;
    case NAV_LONG:
    case NAV_SIGNED_LONG:
    case NAV_COORDINATE:
        *position += 4;
        result = 1;
        break;
    case NAV_POINT:
        *position += 8;
        result = 1;
        break;
    case NAV_BLOCK: {
        CPayloadBuffer block;
        block.init();
        result = readBlock(buffer, size, position, (SMostBlock *)&block);
        break;
    }
    case NAV_NONE:
    case 12:
    case 13:
    case 19:
    case NAV_TYPES:
        result = 0;
        break;
    }
    return result;
}

int CNavParameter::getType()
{
    const unsigned char *position = m_data + 2;
    int type = 0;
    readType(m_data, m_size, &position, &type);
    return type;
}

int CNavParameter::getType(int *type)
{
    int value = getType();
    *type = value;
    return value != 0;
}

int CNavParameter::read(const unsigned char *buffer, unsigned int size, const unsigned char **position)
{
    int result = 0;
    const unsigned char *next = m_data = *position;
    int tag = 0;
    readTag(buffer, size, &next, &tag);
    if (tag) {
        result = 1;
        skipValue(buffer, size, &next);
        *position = next;
        m_size = next - m_data;
    } else {
        m_data = 0;
        m_size = 0;
    }
    return result;
}

int formatShort(FORMAT_PARAMETERS)
{
    CShortPayload value;
    readPayload(buffer, size, position, &value);
    ITextFormatter *formatter = getFormatter(target);
    unsigned short number = value.getValue();
    return formatter->appendUnsigned(number, emptyText3);
}

int formatEnum(FORMAT_PARAMETERS)
{
    CEnumPayload value;
    readPayload(buffer, size, position, &value);
    ITextFormatter *formatter = getFormatter(target);
    unsigned short number = value.getValue();
    return formatter->appendUnsigned(number, emptyText3);
}

int formatLong(FORMAT_PARAMETERS)
{
    CUnsignedLongPayload value;
    readPayload(buffer, size, position, &value);
    ITextFormatter *formatter = getFormatter(target);
    unsigned int number = value.getValue();
    return formatter->appendUnsigned(number, emptyText4);
}

int formatSignedLong(FORMAT_PARAMETERS)
{
    CSignedLongPayload value;
    readPayload(buffer, size, position, &value);
    ITextFormatter *formatter = getFormatter(target);
    int number = value.getValue();
    return formatter->appendInt(number, emptyText5);
}

int formatCoordinate(FORMAT_PARAMETERS)
{
    CLongitudePayload value;
    readPayload(buffer, size, position, &value);
    ITextFormatter *formatter = getFormatter(target);
    int number = value.getValue();
    return formatter->appendInt(number, emptyText5);
}

static inline int formatPayload(READ_PARAMETERS, int target, int type)
{
    getFormatter(target)->clear();
    switch (type) {
    case NAV_TEXT:
        return formatText(buffer, size, position, target);
    case NAV_BYTE:
        return formatByte(buffer, size, position, target, 0);
    case 16:
        return formatSignedByte(buffer, size, position, target, 0);
    case 17:
        return formatFlag(buffer, size, position, target, 0);
    case NAV_FLAG:
        return formatFlag(buffer, size, position, target, 0);
    case 8:
        return formatByteEnum(buffer, size, position, target, 0);
    case 9:
        return formatByteSet(buffer, size, position, target, 0);
    case NAV_SHORT:
        return formatShort(buffer, size, position, target, 0);
    case NAV_ENUM:
        return formatEnum(buffer, size, position, target, 0);
    case NAV_SIGNED_SHORT:
        return formatSignedShort(buffer, size, position, target, 0);
    case 10:
        return formatShortEnum(buffer, size, position, target, 0);
    case 11:
        return formatShortSet(buffer, size, position, target, 0);
    case 14:
        return formatSpeed(buffer, size, position, target, 0);
    case 15:
        return formatHeading(buffer, size, position, target, 0);
    case NAV_LONG:
        return formatLong(buffer, size, position, target, 0);
    case NAV_SIGNED_LONG:
        return formatSignedLong(buffer, size, position, target, 0);
    case NAV_COORDINATE:
        return formatCoordinate(buffer, size, position, target, 0);
    case NAV_POINT:
        return formatPosition(buffer, size, position, target, 0);
    case NAV_BLOCK:
        return formatBlock(buffer, size, position, target, 0);
    case NAV_NONE:
    case 12:
    case 13:
    case 19:
    case NAV_TYPES:
        return 0;
    }
    return 1;
}

int formatValue(const unsigned char *buffer, unsigned int size, int target)
{
    const unsigned char *position = buffer + 2;
    int type = 0;
    int result = 0;
    if (readType(buffer, size, &position, &type))
        result = formatPayload(buffer, size, &position, target, type);
    return result;
}

int writeLongParameter(char *buffer, unsigned int size, const int *id, const unsigned int *value)
{
    unsigned int position = 0;
    bool result = true;
    result = result && writeShort(buffer, size, &position, (unsigned short)*id);
    result = result && writeChar(buffer, size, &position, (unsigned char)getLongType(value));
    result = result && writeLongValue(buffer, size, &position, value);
    return result;
}

int readLongParameter(const unsigned char *buffer, unsigned int size, unsigned int *value)
{
    const unsigned char *position = buffer + 2;
    int result = 1;
    int expected = getLongType(value);
    int type = 0;
    if (readType(buffer, size, &position, &type)) {
        if (type == NAV_TEXT)
            result = readTextValue(buffer, size, &position, value);
        else if (type == expected)
            result = readLongValue(buffer, size, &position, value);
        else
            result = 0;
    }
    return result;
}

int writePointParameter(char *buffer, unsigned int size, const int *id, const int *value)
{
    unsigned int position = 0;
    bool result = true;
    result = result && writeShort(buffer, size, &position, (unsigned short)*id);
    result = result && writeChar(buffer, size, &position, (unsigned char)getPointType(value));
    result = result && writePointValue(buffer, size, &position, value);
    return result;
}

int readPointParameter(const unsigned char *buffer, unsigned int size, int *value)
{
    const unsigned char *position = buffer + 2;
    int result = 1;
    int expected = getPointType(value);
    int type = 0;
    if (readType(buffer, size, &position, &type)) {
        if (type == NAV_TEXT)
            result = readTextPoint(buffer, size, &position, value);
        else if (type == expected)
            result = readPointValue(buffer, size, &position, value);
        else
            result = 0;
    }
    return result;
}

int readShortEnumParameter(const unsigned char *buffer, unsigned int size, CShortEnumPayload *value)
{
    const unsigned char *position = buffer + 2;
    int result = 1;
    int expected = getShortEnumType(value);
    int type = 0;
    if (readType(buffer, size, &position, &type)) {
        if (type == NAV_TEXT)
            result = readTextShortEnum(buffer, size, &position, value);
        else if (type == expected)
            result = readShortEnumValue(buffer, size, &position, value);
        else
            result = 0;
    }
    return result;
}

int readSignedByteParameter(const unsigned char *buffer, unsigned int size, CSignedBytePayload *value)
{
    const unsigned char *position = buffer + 2;
    int result = 1;
    int expected = getSignedByteType(value);
    int type = 0;
    if (readType(buffer, size, &position, &type)) {
        if (type == NAV_TEXT)
            result = readTextSignedByte(buffer, size, &position, value);
        else if (type == expected)
            result = readSignedByteValue(buffer, size, &position, value);
        else
            result = 0;
    }
    return result;
}

int writeBlockParameter(char *buffer, unsigned int size, const int *id, const CPayloadBuffer *value)
{
    unsigned int position = 0;
    bool result = true;
    result = result && writeShort(buffer, size, &position, (unsigned short)*id);
    result = result && writeChar(buffer, size, &position, (unsigned char)getBlockType(value));
    result = result && writeBlockValue(buffer, size, &position, value);
    return result;
}

int writeTextParameter(char *buffer, unsigned int size, const int *id, const CTextPayload *value)
{
    unsigned int position = 0;
    bool result = true;
    result = result && writeShort(buffer, size, &position, (unsigned short)*id);
    result = result && writeChar(buffer, size, &position, (unsigned char)getTextType(value));
    result = result && writeTextValue(buffer, size, &position, value);
    return result;
}

int readBlockParameter(const unsigned char *buffer, unsigned int size, CPayloadBuffer *value)
{
    const unsigned char *position = buffer + 2;
    int result = 1;
    int expected = getBlockType(value);
    int type = 0;
    if (readType(buffer, size, &position, &type)) {
        if (type == NAV_TEXT)
            result = readTextBlock(buffer, size, &position, value);
        else if (type == expected)
            result = readBlockValue(buffer, size, &position, value);
        else
            result = 0;
    }
    return result;
}
