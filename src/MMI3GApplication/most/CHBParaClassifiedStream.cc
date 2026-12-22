/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1Ei=0x0807dc60 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN23CHBParaClassifiedStream7recoverEv=0x08c7d678 _ZN23CHBParaClassifiedStream13writeToStreamEP9CHBStream=0x08c7d0b8 _ZN23CHBParaClassifiedStream14readFromStreamEP9CHBStreami=0x08c7d564 _ZN23CHBParaClassifiedStream14validateStreamEP9CHBStream=0x08c7d428 _ZN23CHBParaClassifiedStream14setValueStreamEPK16CHBMessageStream=0x08c7d258 */
#include "CHBParaClassifiedStream.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
unsigned hbStrlen(const char *s) __asm__("FUN_0804cc08");
const void *streamData(const CHBMessageStream *stream) __asm__("FUN_0807d964");
void appendStream(CHBMessageStream *to, CHBStream *from, unsigned length) __asm__("FUN_0807db64");
int isEqual(const CHBMessageStream &first, const CHBMessageStream &second) __asm__("FUN_0807d8e4");

extern const CHBTraceInfo traceSetValue __asm__("d_09d0ae4c");
extern const CHBTraceInfo traceValidateStream __asm__("d_09d0ae40");
extern const char msgSetError[] __asm__("s_09808378");
extern const char noType[] __asm__("s_09808398");
extern const char msgValidateError[] __asm__("s_0980839c");

static inline int isSingleByte(const CHBString &string)
{
    return (unsigned)string.size() <= (unsigned)string.length();
}

int CHBParaClassifiedStream::recover()
{
    int result = 0;
    switch (m_error) {
    case PARAMETER_OK:
        result = 1;
        break;
    case PARAMETER_BAD_LENGTH:
    case PARAMETER_OUT_OF_RANGE:
        m_error = PARAMETER_OK;
        if (isValidValue())
            result = 1;
        break;
    case PARAMETER_NOT_SET:
        m_error = PARAMETER_OK;
        if (isValidValue())
            result = 1;
        break;
    }
    return result;
}

int CHBParaClassifiedStream::writeToStream(CHBStream *stream)
{
    unsigned short length = m_setValue.m_size;
    unsigned char high = length >> 8;
    unsigned char low = length;
    if (!stream)
        return 0;
    int count = stream->write(&high, 1);
    count += stream->write(&low, 1);
    if (count != 2)
        return 0;
    if (!isSingleByte(m_setType))
        return 0;
    int size = hbStrlen(m_setType.c_str()) + 1;
    char *text = new char[size];
    if (!text)
        return 0;
    memcpy(text, m_setType.c_str(), size);
    int written = size == stream->write(text, size);
    delete[] text;
    if (!written)
        return 0;
    const void *data = streamData(&m_setValue);
    int valueSize = m_setValue.m_size;
    int result = valueSize == stream->write(data, valueSize);
    if (!result)
        m_error = PARAMETER_BAD_LENGTH;
    return result;
}

int CHBParaClassifiedStream::readLength(CHBStream *stream, unsigned short &length)
{
    int result = 0;
    unsigned char high = 0;
    unsigned char low = 0;
    if (stream && stream->read(&high, 1) == 1 && stream->read(&low, 1) == 1) {
        length = low | high << 8;
        result = 1;
    }
    return result;
}

int CHBParaClassifiedStream::setValueStream(const CHBMessageStream *stream)
{
    int result = 0;
    CHBTrace trace(&traceSetValue);
    if (stream) {
        if ((unsigned)stream->m_size > m_maxLength)
            return 0;
        if (!isEqual(m_setValue, *stream) || !isValid())
            setChanged(1);
        m_setValue = *stream;
        setPending(0);
        setValid(1);
        m_error = PARAMETER_OK;
        result = 1;
    } else {
        m_error = PARAMETER_OUT_OF_RANGE;
        trace.warning(msgSetError);
    }
    return result;
}

CHBString CHBParaClassifiedStream::readType(CHBStream *stream)
{
    CHBString type;
    if (stream) {
        int finished = 0;
        int failed = 0;
        CHBMessageStream buffer(stream->m_size);
        char character[1];
        do {
            int count = stream->read(character, 1);
            if (count != 1)
                failed = 1;
            else if (!character[0])
                finished = 1;
            buffer.write(character, count);
        } while (!failed && !finished);
        buffer.rewind();
        if (finished) {
            char *text = new char[buffer.m_size];
            if (text) {
                if (buffer.read(text, buffer.m_size) == buffer.m_size)
                    type = CHBString(text);
                delete[] text;
            }
        }
    }
    return type;
}

int CHBParaClassifiedStream::validateStream(CHBStream *stream)
{
    int result = 0;
    CHBTrace trace(&traceValidateStream);
    if (stream) {
        unsigned short length = 0;
        if (!readLength(stream, length)) {
            m_error = PARAMETER_BAD_STREAM;
            return 0;
        }
        if (length > m_maxLength) {
            m_error = PARAMETER_BAD_LENGTH;
            return 0;
        }
        CHBString type(noType);
        type = readType(stream);
        CHBMessageStream value;
        if (length)
            appendStream(&value, stream, length);
        result = value.m_size == length;
        if (!result)
            m_error = PARAMETER_BAD_LENGTH;
    } else {
        m_error = PARAMETER_NO_STREAM;
    }
    if (!result && m_error != PARAMETER_BAD_STREAM)
        trace.warning(msgValidateError);
    return result;
}

int CHBParaClassifiedStream::readFromStream(CHBStream *stream, int statusOnly)
{
    int result = 0;
    unsigned short length = 0;
    if (stream) {
        if (!readLength(stream, length))
            return 0;
        m_type = readType(stream);
        CHBMessageStream value;
        if (length) {
            m_value = value;
            appendStream(&m_value, stream, length);
        } else {
            m_value = value;
        }
        if (statusOnly || !mostConfiguration()->keepsSetValues()) {
            m_setValue = m_value;
            m_setType = m_type;
        }
        setPending(1);
        setRequested(1);
        resetError();
        result = 1;
    }
    return result;
}
