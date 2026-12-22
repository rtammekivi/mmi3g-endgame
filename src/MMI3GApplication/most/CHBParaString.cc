/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CHBMessageStreamC1Ei=0x0807dc60 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN12CHBParameterC2Ev=0x0809e198 _ZTV13CHBParaString=0x098015bc _ZN13CHBParaStringC1ERK9CHBStringPFS0_PKciEPFiS2_PcicEc=0x08c56fbc _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN13CHBParaString7recoverEv=0x08c5712c _ZN13CHBParaString14validateStreamEP9CHBStream=0x08c571ac _ZN13CHBParaString13writeToStreamEP9CHBStream=0x08c57820 _ZN13CHBParaString14setValueStringERK9CHBString=0x08c57c08 */
#include "CHBParaString.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
unsigned hbStrlen(const char *s) __asm__("FUN_0804cc08");
int ucs2ToString(const unsigned short *text, CHBString &string, unsigned size) __asm__("FUN_08c79e28");
int stringToUcs2(const CHBString &string, unsigned short *text, unsigned &size) __asm__("FUN_08c79f8c");
void removeInvalid(CHBString &string) __asm__("FUN_086ff8b4");
void truncateString(CHBString &string, unsigned maxLength, int encoding) __asm__("FUN_08c57bf4");

extern const CHBTraceInfo traceValidateStream __asm__("d_09d0a788");
extern const CHBTraceInfo traceWriteToStream __asm__("d_09d0a7a0");
extern const CHBTraceInfo traceSetValue __asm__("d_09d0a7ac");
extern const char msgUnknownEncoding[] __asm__("s_09801644");
extern const char msgValidateError[] __asm__("s_0980165c");
extern const char msgTooLong[] __asm__("s_098016b4");
extern const char msgNotSet[] __asm__("s_098016d8");

static inline int isSingleByte(const CHBString &string)
{
    return (unsigned)string.size() <= (unsigned)string.length();
}

CHBParaString::CHBParaString(const CHBString &value, CHBStringDecoder decoder, CHBStringEncoder encoder, const char replacement)
    : m_setValue(value), m_encoding(ENCODING_UNKNOWN), m_maxLength(value.length()), m_limited(0), m_truncate(0),
      m_decoder(decoder), m_encoder(encoder), m_replacement(replacement)
{
}

CHBParaString::CHBParaString(const CHBString &value, unsigned maxLength, int truncate, CHBStringDecoder decoder,
    CHBStringEncoder encoder, char replacement)
    : m_setValue(value), m_encoding(ENCODING_UNKNOWN), m_maxLength(maxLength), m_limited(1)
{
    m_decoder = decoder;
    m_truncate = truncate;
    m_encoder = encoder;
    m_replacement = replacement;
}

int CHBParaString::recover()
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

int CHBParaString::validateStream(CHBStream *stream)
{
    int finished = 0;
    CHBTrace trace(&traceValidateStream);
    if (stream) {
        char buffer[2];
        unsigned length = 0;
        int failed = 0;
        int count = stream->read(buffer, 1);
        int utf8 = 0;
        if (count == 1) {
            int size = 0;
            switch ((unsigned char)buffer[0]) {
            case ENCODING_UCS2:
                size = 2;
                break;
            case ENCODING_UTF8:
                utf8 = 1;
                size = 1;
                break;
            case ENCODING_LATIN1:
                size = 1;
                break;
            }
            if (size) {
                do {
                    if (stream->read(buffer, size) != size) {
                        failed = 1;
                    } else if (size == 2) {
                        if (!((unsigned char)buffer[1] | (unsigned char)buffer[0] << 8))
                            finished = 1;
                        if (m_limited)
                            if (!finished) {
                                length++;
                                if (m_maxLength < length)
                                    failed = 1;
                            }
                    } else {
                        if ((unsigned char)buffer[0] == 0)
                            finished = 1;
                        if (m_limited)
                            if (!finished) {
                                if (utf8) {
                                    if (buffer[0] >= 0)
                                        length++;
                                } else {
                                    length++;
                                }
                                if (m_maxLength < length) {
                                    m_error = PARAMETER_BAD_LENGTH;
                                    failed = 1;
                                }
                            }
                    }
                } while (!failed && !finished);
            } else {
                trace.error(msgUnknownEncoding);
                finished = 0;
                m_error = PARAMETER_NO_STREAM;
            }
        } else {
            m_error = PARAMETER_BAD_STREAM;
        }
    } else {
        m_error = PARAMETER_NO_STREAM;
    }
    if (!finished && m_error != PARAMETER_BAD_STREAM)
        trace.warning(msgValidateError);
    return finished;
}

int CHBParaString::setEncoding(int encoding)
{
    int result = 0;
    if (encoding == m_encoding) {
        result = 1;
    } else {
        switch (encoding) {
        case ENCODING_LATIN1:
            if (isSingleByte(m_value)) {
                result = 1;
                m_encoding = result;
            } else {
                m_encoding = ENCODING_UNKNOWN;
            }
            break;
        case ENCODING_UTF8:
            m_encoding = ENCODING_UTF8;
            result = 1;
            break;
        case ENCODING_UCS2:
            m_encoding = ENCODING_UCS2;
            result = 1;
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        case ENCODING_AUTOMATIC:
            m_encoding = ENCODING_AUTOMATIC;
            result = 1;
            break;
        default:
            m_encoding = ENCODING_UNKNOWN;
            break;
        }
    }
    return result;
}

CHBString CHBParaString::decodeUcs2(const char *data, unsigned count)
{
    unsigned size = count + 1;
    int valid = data && size > count;
    if (valid) {
        unsigned short *text = new unsigned short[size];
        if (!text)
            return CHBString();
        for (unsigned i = 0; i < count; i++)
        {
            unsigned short code = (unsigned char)data[i * 2 + 1] | (unsigned char)data[i * 2] << 8;
            text[i] = code;
        }
        text[size - 1] = 0;
        CHBString string;
        ucs2ToString(text, string, size);
        delete[] text;
        return string;
    } else {
        CHBString string;
        return string;
    }
}

char *CHBParaString::encodeUcs2(CHBString string)
{
    unsigned size = string.size() + 1;
    char *data = new char[size * 2 + 2];
    if (!data)
        return 0;
    unsigned short *text = new unsigned short[size];
    if (!text) {
        delete[] data;
        return 0;
    }
    if (stringToUcs2(string, text, size)) {
        for (unsigned i = 0; i < size; i++) {
            data[i * 2] = text[i] >> 8;
            data[i * 2 + 1] = text[i];
        }
        if (data) {
            data[size * 2] = 0;
            data[size * 2 + 1] = 0;
        }
    } else {
        delete[] data;
        data = 0;
    }
    delete[] text;
    return data;
}

int CHBParaString::writeToStream(CHBStream *stream)
{
    CHBTrace trace(&traceWriteToStream);
    int result = 0;
    if (!stream)
        return 0;
    CHBString string(m_setValue);
    removeInvalid(string);
    int length = hbStrlen(string.c_str());
    int size = length + 2;
    int written = 0;
    char *text = 0;
    switch (m_encoding) {
    case ENCODING_UNKNOWN:
        text = new char[size];
        if (text) {
            if (isSingleByte(string)) {
                text[0] = ENCODING_LATIN1;
                if (m_encoder) {
                    written = m_encoder(string, text + 1, length + 1, m_replacement) + 2;
                } else {
                    memcpy(text + 1, string.c_str(), length + 1);
                    written = size;
                }
            } else {
                if (m_encoder) {
                    text[0] = ENCODING_LATIN1;
                    written = m_encoder(string, text + 1, length + 1, m_replacement) + 2;
                } else {
                    text[0] = ENCODING_UTF8;
                    memcpy(text + 1, string.c_str(), length + 1);
                    written = size;
                }
            }
            result = 1;
        }
        break;
    case ENCODING_LATIN1:
        if (isSingleByte(string)) {
            text = new char[size];
            if (text) {
                text[0] = ENCODING_LATIN1;
                if (m_encoder) {
                    written = m_encoder(string, text + 1, length + 1, m_replacement) + 2;
                } else {
                    memcpy(text + 1, string.c_str(), length + 1);
                    written = size;
                }
                result = 1;
                if (m_error == PARAMETER_OUT_OF_RANGE)
                    m_error = PARAMETER_OK;
            }
        } else if (m_encoder) {
            text = new char[size];
            if (text) {
                text[0] = ENCODING_LATIN1;
                written = m_encoder(string, text + 1, length + 1, m_replacement) + 2;
                result = 1;
                if (m_error == PARAMETER_OUT_OF_RANGE)
                    m_error = PARAMETER_OK;
            }
        } else {
            m_error = PARAMETER_OUT_OF_RANGE;
        }
        break;
    case ENCODING_UTF8:
        text = new char[size];
        if (text) {
            text[0] = ENCODING_UTF8;
            memcpy(text + 1, string.c_str(), length + 1);
            written = size;
            result = 1;
            if (m_error == PARAMETER_OUT_OF_RANGE)
                m_error = PARAMETER_OK;
        }
        break;
    case ENCODING_UCS2: {
        int bytes = string.length() * 2;
        size = bytes + 3;
        text = new char[size];
        if (text) {
            text[0] = ENCODING_UCS2;
            char *data = encodeUcs2(string);
            if (data) {
                memcpy(text + 1, data, bytes + 2);
                written = size;
                result = 1;
                if (m_error == PARAMETER_OUT_OF_RANGE)
                    m_error = PARAMETER_OK;
                delete[] data;
            }
        }
        break;
    }
    case ENCODING_AUTOMATIC:
        if (isSingleByte(string)) {
            text = new char[size];
            if (text) {
                text[0] = ENCODING_LATIN1;
                memcpy(text + 1, string.c_str(), length + 1);
                written = size;
                result = 1;
                if (m_error == PARAMETER_OUT_OF_RANGE)
                    m_error = PARAMETER_OK;
            }
        } else {
            int bytes = string.length() * 2;
            size = bytes + 3;
            text = new char[size];
            if (text) {
                text[0] = ENCODING_UCS2;
                char *data = encodeUcs2(string);
                if (data) {
                    memcpy(text + 1, data, bytes + 2);
                    written = size;
                    result = 1;
                    if (m_error == PARAMETER_OUT_OF_RANGE)
                        m_error = PARAMETER_OK;
                    delete[] data;
                }
            }
        }
        break;
    default:
        result = 0;
        break;
    }
    if (text) {
        if (result)
            result = written == stream->write(text, written);
        delete[] text;
    }
    return result;
}

int CHBParaString::setValueString(const CHBString &value)
{
    int result = 0;
    CHBTrace trace(&traceSetValue);
    if (m_limited) {
        if ((unsigned)value.length() <= m_maxLength) {
            if (!(m_setValue == value) || !isValid())
                setChanged(1);
            m_setValue = value;
            result = 1;
        } else if (m_truncate) {
            CHBString string(value);
            truncateString(string, m_maxLength, m_encoding);
            if (!(m_setValue == string) || !isValid())
                setChanged(1);
            m_setValue = string;
            result = 1;
        } else {
            trace.warning(msgTooLong, value.length(), m_maxLength);
            m_error = PARAMETER_BAD_LENGTH;
        }
    } else {
        if (!(m_setValue == value) || !isValid())
            setChanged(1);
        m_setValue = value;
        result = 1;
    }
    if (result) {
        setPending(0);
        setValid(1);
        m_error = PARAMETER_OK;
    } else {
        trace.warning(msgNotSet);
    }
    return result;
}
