/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN16CHBMessageStreamC2Ei=0x0807dcb4 _ZN15CHBLogdevStreamC1Ei=0x08defe44 _ZTV15CHBLogdevStream=0x098598bc memcmp=0x0804b44c */
#include "CHBLogdevStream.h"

extern "C" int memcmp(const void *a, const void *b, unsigned size);

extern const CHBTraceInfo traceWriteSizedStream __asm__("d_09d101bc");
extern const CHBTraceInfo traceWriteStream __asm__("d_09d101c8");
extern const CHBTraceInfo traceReadUInt16 __asm__("d_09d10234");
extern const CHBTraceInfo traceReadUInt8 __asm__("d_09d10240");
extern const CHBTraceInfo traceMemCopy __asm__("d_09d1024c");
extern const char s_file[] __asm__("s_0985990c");
extern const char s_noData[] __asm__("s_09859920");
extern const char s_hexByte[] __asm__("s_09859954");
extern const char s_noUInt8[] __asm__("s_0985995c");
extern const char s_noUInt16[] __asm__("s_0985999c");
extern const char s_badListSize[] __asm__("s_09859a20");
extern const char s_fillBytes[] __asm__("s_09859a68");

enum { TEXT_UNICODE = 0, TEXT_LATIN1 = 1, TEXT_UTF8 = 2 };

static inline int usableCapacity(int capacity)
{
    if (capacity >= 0)
        return capacity;
    return 0;
}

CHBLogdevStream::CHBLogdevStream(int capacity)
    : CHBMessageStream(usableCapacity(capacity)), m_24(0), m_failed(0), m_encoding(TEXT_UTF8)
{
    if (capacity < 0)
        hbAssertFailed(107, s_file);
}

int CHBLogdevStream::store(const void *data, int size)
{
    empty();
    int isValid = data != 0 && size >= 0;
    if (isValid)
        return size == write(data, size);
    return 0;
}

int CHBLogdevStream::store(const CHBMessageStream &stream)
{
    int isStored = 0;
    empty();
    unsigned size = stream.m_size;
    if (size <= 0xffff) {
        if (size == write(streamBytes(&stream), stream.m_size))
            isStored = 1;
    }
    return isStored;
}

int CHBLogdevStream::append(const void *data, int size)
{
    int isAppended = 0;
    int isValid = data != 0 && size >= 0;
    if (isValid) {
        if (size == write(data, size))
            isAppended = 1;
    }
    return isAppended;
}

int CHBLogdevStream::appendBytes(const void *data, int size)
{
    int isAppended = 0;
    int isValid = data != 0 && size >= 0;
    if (isValid) {
        if (size == write(data, size))
            isAppended = 1;
    }
    return isAppended;
}

int CHBLogdevStream::memCopyToBytePtr(void *data, int size, int &copied, unsigned offset) const
{
    CHBTrace trace(&traceMemCopy);
    int isComplete = offset == 0;
    copied = 0;
    if (data) {
        int count = m_size;
        int isValid = count > 0 && size > 0;
        if (isValid)
            if (offset < (unsigned)count) {
            count -= offset;
            if (count > size) {
                count = size;
                isComplete = 0;
            }
            memcpyFWWrap(data, bytes() + offset, count);
            copied = count;
        }
    } else {
        trace.info(s_noData);
        isComplete = 0;
    }
    return isComplete;
}

CHBString &CHBLogdevStream::toHex(CHBString &text, int maxBytes) const
{
    CHBString digits;
    text = digits;
    int count = m_size;
    if (count > maxBytes)
        count = maxBytes;
    for (int i = 0; i < count; i++) {
        digits.format(s_hexByte, bytes()[i]);
        text.append(digits);
    }
    return text;
}

int CHBLogdevStream::writeHex(const CHBString &digits)
{
    int isValid = 0;
    int length = digits.length();
    if (length % 2 == 0) {
        const char *text = digits.c_str();
        unsigned char value = 0;
        isValid = 1;
        for (int i = 0; i < length; i++) {
            unsigned char digit = text[i];
            unsigned char nibble;
            if (digit >= '0' && digit <= '9') {
                nibble = digit - '0';
            } else if (digit >= 'a' && digit <= 'f') {
                nibble = digit - 'a' + 10;
            } else if (digit >= 'A' && digit <= 'F') {
                nibble = digit - 'A' + 10;
            } else {
                isValid = 0;
                break;
            }
            if (i % 2 == 0) {
                value = nibble;
            } else {
                value <<= 4;
                value |= nibble;
                writeVal(value);
            }
        }
    }
    return isValid;
}

void CHBLogdevStream::readVal(unsigned char &val)
{
    CHBTrace trace(&traceReadUInt8);
    val = 0;
    if (!m_failed) {
        if (read(&val, 1) != 1)
            m_failed = 1;
    }
    if (m_failed) {
        val = 0;
        trace.info(s_noUInt8);
    }
}

void CHBLogdevStream::readVal(unsigned short &val)
{
    CHBTrace trace(&traceReadUInt16);
    unsigned value = 0;
    if (!m_failed) {
        unsigned char data[2] = {0, 0};
        if (read(data, 2) == 2)
            {
                value = data[0];
                value <<= 8;
                value |= data[1];
            }
        else
            m_failed = 1;
    }
    if (m_failed) {
        value = 0;
        trace.info(s_noUInt16);
    }
    val = value;
}

void CHBLogdevStream::writeVal(unsigned val)
{
    unsigned char data[4] = {0, 0, 0, 0};
    data[0] = val >> 24;
    data[1] = val >> 16;
    data[2] = val >> 8;
    data[3] = val;
    if (write(data, 4) != 4)
        m_failed = 1;
}

void CHBLogdevStream::writeUtf8(const CHBString &text)
{
    writeVal((signed char)TEXT_UTF8);
    int size = text.size() + 1;
    if (size > 0)
        append(text.c_str(), size);
    else
        writeVal((signed char)0);
}

void CHBLogdevStream::writeLatin1(const CHBString &text)
{
    writeVal((signed char)TEXT_LATIN1);
    const char *next = text.c_str();
    unsigned length = text.length();
    if (next) {
        for (unsigned i = 0; i < length; i++) {
            unsigned char first = *next++;
            unsigned char character;
            if (first == 0xc2) {
                character = *next++;
                switch (character) {
                case 0xa4:
                case 0xa6:
                case 0xa8:
                case 0xb4:
                case 0xb8:
                case 0xbc:
                case 0xbd:
                case 0xbe:
                    character = ' ';
                    break;
                }
            } else if (first == 0xc3) {
                character = *next++ + 0x40;
            } else if (first == 0xc5) {
                character = *next++;
                switch (character) {
                case 0xa0:
                    character = 0xa6;
                    break;
                case 0xa1:
                    character = 0xa8;
                    break;
                case 0xbd:
                    character = 0xb4;
                    break;
                case 0xbe:
                    character = 0xb8;
                    break;
                case 0x92:
                    character = 0xbc;
                    break;
                case 0x93:
                    character = 0xbd;
                    break;
                case 0xb8:
                    character = 0xbe;
                    break;
                default:
                    character = ' ';
                    break;
                }
            } else if (first == 0xe2) {
                character = ' ';
                if (*next++ == (char)0x82 && *next == (char)0xac)
                    character = 0xa4;
                next++;
            } else if ((signed char)(character = first) < 0) {
                int size = 0;
                for (int bit = 0; bit <= 6; bit++) {
                    if (first >> (7 - bit) & 1)
                        size++;
                    else
                        bit = 8;
                }
                if (size >= 2 && size <= 6) {
                    next += size - 1;
                    character = ' ';
                } else {
                    character = 0;
                }
            }
            if (character == 0)
                i = length;
            else
                writeVal(character);
        }
    }
    writeVal((signed char)0);
}

void CHBLogdevStream::writeAscii(const CHBString &text)
{
    unsigned size = text.size();
    if (text.length() >= size) {
        writeVal((signed char)TEXT_LATIN1);
        int count = text.size() + 1;
        if (count > 0)
            append(text.c_str(), count);
        else
            writeVal((signed char)0);
    } else {
        writeLatin1(text);
    }
}

void CHBLogdevStream::writeVal(const CHBLogdevStream &val, int withSize)
{
    CHBTrace trace(&traceWriteStream);
    int size = val.m_size;
    if (withSize)
        writeVal(size);
    if (size > 0) {
        const unsigned char *data = val.bytes();
        for (int i = 0; i < size; i++)
            writeVal(*data++);
    } else if (size != 0) {
        trace.info(s_badListSize);
    }
}

void CHBLogdevStream::writeVal(unsigned short streamSize, const CHBLogdevStream &val)
{
    CHBTrace trace(&traceWriteSizedStream);
    writeVal(streamSize);
    if (streamSize != 0) {
        unsigned short i = 0;
        unsigned short size = streamSize;
        if (streamSize > (unsigned)val.m_size)
            size = val.m_size;
        const unsigned char *data = val.bytes();
        for (; i < size; i++)
            writeVal(*data++);
        if (size < streamSize) {
            unsigned short fillBytes = streamSize - size;
            for (unsigned short i = 0; i < fillBytes; i++)
                writeVal((unsigned char)0);
            trace.info(s_fillBytes, fillBytes);
        }
    }
}

int CHBLogdevStream::operator==(const CHBLogdevStream &other) const
{
    if (this == &other)
        return 1;
    int size = m_size;
    if (size != other.m_size)
        return 0;
    const unsigned char *data = bytes();
    return memcmp(data, other.bytes(), size) == 0;
}
