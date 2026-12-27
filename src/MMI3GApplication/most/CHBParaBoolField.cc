/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN12CHBParameterC2Ev=0x0809e198 _ZTV16CHBParaBoolField=0x098017f0 _ZN16CHBParaBoolFieldC1Ej=0x08c57ec8 _Znaj=0x0807e760 _ZdaPv=0x0807e79c __ashldi3=0x08048cec __lshrdi3=0x093caae0 memcpy=0x08049910 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBParaBoolField7recoverEv=0x08c580b4 _ZN16CHBParaBoolField13writeToStreamEP9CHBStream=0x08c58134 _ZN16CHBParaBoolField14readFromStreamEP9CHBStreami=0x08c58234 _ZN16CHBParaBoolField14validateStreamEP9CHBStream=0x08c583ac */
#include "CHBParaBoolField.h"

extern const char sourceFileParaBoolField[] __asm__("s_09801878");
extern const CHBTraceInfo traceSetValueBool __asm__("d_09d0a7dc");
extern const CHBTraceInfo traceWriteToStream __asm__("d_09d0a7d0");
extern const CHBTraceInfo traceReadFromStream __asm__("d_09d0a7c4");
extern const CHBTraceInfo traceValidateStream __asm__("d_09d0a7b8");
extern const char msgOutOfRange[] __asm__("s_09801890");
extern const char msgIncomplete[] __asm__("s_098018ac");
extern const char msgInvalid[] __asm__("s_098018d4");

CHBParaBoolField::CHBParaBoolField(const unsigned size)
{
    m_value.m_bits = 0;
    m_setValue.m_bits = 0;
    if (size <= 64) {
        m_value.m_size = size;
        m_setValue.m_size = size;
    } else {
        hbAssertFailed(57, sourceFileParaBoolField);
        m_value.m_size = 64;
        m_setValue.m_size = 64;
    }
}

int CHBParaBoolField::setValueBool(int value, unsigned position)
{
    CHBTrace trace(&traceSetValueBool);
    int result = 0;
    unsigned long long old = m_setValue.m_bits;
    if (m_setValue.m_size > position) {
        if (m_error == PARAMETER_BAD_POSITION)
            m_error = PARAMETER_OK;
        unsigned long long mask = 1ULL << position;
        if (value == 1)
            m_setValue.m_bits = old | mask;
        else
            m_setValue.m_bits = old & ~mask;
        if (old != m_setValue.m_bits || !isValid())
            setChanged(1);
        setPending(0);
        setValid(1);
        result = 1;
        m_error = PARAMETER_OK;
    } else {
        trace.warning(msgOutOfRange);
        m_error = PARAMETER_OUT_OF_RANGE;
    }
    return result;
}

int CHBParaBoolField::valueBool(unsigned position) const
{
    int result = 0;
    unsigned long long mask = 1ULL << position;
    if (mask == (m_value.m_bits & mask))
        result = 1;
    return result;
}

int CHBParaBoolField::recover()
{
    int result = 0;
    switch (m_error) {
    case PARAMETER_OK:
        result = 1;
        break;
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
    case PARAMETER_BAD_POSITION:
        m_error = PARAMETER_OK;
        if (isValidValue())
            result = 1;
        break;
    }
    return result;
}

int CHBParaBoolField::writeToStream(CHBStream *stream)
{
    int result = 0;
    CHBTrace trace(&traceWriteToStream);
    if (stream) {
        unsigned char *data = new unsigned char[size()];
        if (data) {
            unsigned char index = 0;
            for (signed char shift = (m_setValue.m_size - 1) / 8 * 8; shift >= 0; shift -= 8) {
                if (index < (unsigned)size()) {
                    data[index] = m_setValue.m_bits >> shift;
                    index++;
                }
            }
            result = stream->write(data, size()) == size();
            if (!result)
                m_error = PARAMETER_BAD_LENGTH;
            delete[] data;
        } else {
            m_error = PARAMETER_NO_STREAM;
        }
    }
    return result;
}

int CHBParaBoolField::readFromStream(CHBStream *stream, int statusOnly)
{
    int result = 0;
    CHBTrace trace(&traceReadFromStream);
    if (stream) {
        unsigned char *data = new unsigned char[size()];
        if (stream->read(data, size()) == size()) {
            unsigned char index = 0;
            unsigned long long value = 0;
            m_value.m_bits = 0;
            for (signed char shift = (m_value.m_size - 1) / 8 * 8; shift >= 0; shift -= 8) {
                if (index < (unsigned)size()) {
                    value = data[index];
                    value <<= shift;
                    m_value.m_bits |= value;
                    index++;
                }
            }
            setPending(1);
            setRequested(1);
            resetError();
            if (statusOnly || !mostConfiguration()->keepsSetValues())
                m_setValue = m_value;
            result = 1;
        } else {
            trace.warning(msgIncomplete);
            m_error = PARAMETER_BAD_STREAM;
        }
        delete[] data;
    } else {
        m_error = PARAMETER_NO_STREAM;
    }
    return result;
}

int CHBParaBoolField::validateStream(CHBStream *stream)
{
    CHBTrace trace(&traceValidateStream);
    int result = 0;
    if (stream) {
        unsigned char *data = new unsigned char[size()];
        if (stream->read(data, size()) == size()) {
            unsigned char index = 0;
            unsigned long long value = 0;
            unsigned long long bits = 0;
            for (signed char shift = (m_value.m_size - 1) / 8 * 8; shift >= 0; shift -= 8) {
                if (index < (unsigned)size()) {
                    value = data[index];
                    value <<= shift;
                    bits |= value;
                    index++;
                }
            }
            if (m_value.m_size < 64)
                value = 1ULL << m_value.m_size;
            if (bits < value)
                result = 1;
            else
                m_error = PARAMETER_BAD_LENGTH;
        } else {
            trace.warning(msgIncomplete);
            m_error = PARAMETER_BAD_STREAM;
        }
        delete[] data;
    } else {
        m_error = PARAMETER_NO_STREAM;
    }
    if (!result && m_error != PARAMETER_BAD_STREAM)
        trace.warning(msgInvalid);
    return result;
}
