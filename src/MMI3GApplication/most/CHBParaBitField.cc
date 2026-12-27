/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN12CHBParameterC2Ev=0x0809e198 _ZTV15CHBParaBitField=0x09801a00 _ZN15CHBParaBitFieldC1Ehi=0x08c58670 _Znaj=0x0807e760 _ZdaPv=0x0807e79c __ashldi3=0x08048cec __lshrdi3=0x093caae0 memcpy=0x08049910 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBParaBitField12isValidValueEv=0x08c58888 _ZN15CHBParaBitField7recoverEv=0x08c588cc _ZN15CHBParaBitField14validateStreamEP9CHBStream=0x08c58908 _ZN15CHBParaBitField13writeToStreamEP9CHBStream=0x08c589e8 _ZN15CHBParaBitField14readFromStreamEP9CHBStreami=0x08c58bd8 _ZN15CHBParaBitField4sizeEv=0x08c58e58 */
#include "CHBParaBitField.h"

extern const CHBTraceInfo traceSetValueBit __asm__("d_09d0a80c");
extern const CHBTraceInfo traceWriteToStream __asm__("d_09d0a800");
extern const CHBTraceInfo traceReadFromStream __asm__("d_09d0a7f4");
extern const CHBTraceInfo traceValidateStream __asm__("d_09d0a7e8");
extern const char msgOutOfRange[] __asm__("s_09801a88");
extern const char msgInvalid[] __asm__("s_09801aa4");
extern const char msgWriteError[] __asm__("s_09801ac0");
extern const char msgReadError[] __asm__("s_09801ad8");

CHBParaBitField::CHBParaBitField(unsigned char size, int packed)
{
    m_value.m_bits = 0;
    m_value.m_size = size;
    m_setValue.m_bits = 0;
    m_setValue.m_size = size;
    m_packed = packed;
}

int CHBParaBitField::setValueBit(int value, unsigned position)
{
    int result = 0;
    CHBTrace trace(&traceSetValueBit);
    unsigned long long old = m_setValue.m_bits;
    if (m_setValue.m_size > position) {
        unsigned long long mask = 1ULL << position;
        m_setValue.m_mask |= mask;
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
    }
    return result;
}

int CHBParaBitField::valueBit(unsigned position) const
{
    int result = 0;
    if (position < m_value.m_size) {
        unsigned long long mask = 1ULL << position;
        if (mask == (m_value.m_bits & mask))
            result = 1;
    }
    return result;
}

int CHBParaBitField::isInRange(CHBMaskedBits bits) const
{
    int result = 0;
    unsigned long long limit = 1ULL << bits.m_size;
    if (bits.m_bits < limit)
        result = 1;
    return result;
}

int CHBParaBitField::isValidValue()
{
    return isInRange(m_value);
}

int CHBParaBitField::recover()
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
    }
    return result;
}

int CHBParaBitField::validateStream(CHBStream *stream)
{
    int result = 0;
    CHBTrace trace(&traceValidateStream);
    if (stream) {
        if (!size())
            return 0;
        unsigned char *data = new unsigned char[size()];
        int count = stream->read(data, size());
        if (!count)
            m_error = PARAMETER_BAD_STREAM;
        if (count == size())
            result = 1;
        else if (!m_error)
            m_error = PARAMETER_BAD_LENGTH;
        delete[] data;
    }
    if (!result && m_error != PARAMETER_BAD_STREAM)
        trace.warning(msgInvalid);
    return result;
}

int CHBParaBitField::writeToStream(CHBStream *stream)
{
    int result = 0;
    CHBTrace trace(&traceWriteToStream);
    if (stream) {
        unsigned char *data = new unsigned char[size()];
        if (data) {
            if (m_packed) {
                switch ((unsigned)size()) {
                case 1:
                    data[0] = (m_setValue.m_mask << 4 & 0xf0) | (m_setValue.m_bits & 15);
                    break;
                case 2:
                    data[0] = m_setValue.m_mask;
                    data[1] = m_setValue.m_bits;
                    break;
                case 4:
                    data[0] = m_setValue.m_mask >> 8;
                    data[1] = m_setValue.m_mask;
                    data[2] = m_setValue.m_bits >> 8;
                    data[3] = m_setValue.m_bits;
                    break;
                }
            } else {
                unsigned char index = 0;
                for (signed char shift = (m_setValue.m_size - 1) / 8 * 8; shift >= 0; shift -= 8) {
                    if (index < (unsigned)size()) {
                        data[index] = m_setValue.m_mask >> shift;
                        index++;
                    }
                }
                for (signed char shift = (m_setValue.m_size - 1) / 8 * 8; shift >= 0; shift -= 8) {
                    if (index < (unsigned)size()) {
                        data[index] = m_setValue.m_bits >> shift;
                        index++;
                    }
                }
            }
            result = size() == stream->write(data, size());
            if (!result) {
                m_error = PARAMETER_BAD_LENGTH;
                trace.warning(msgWriteError);
            }
            delete[] data;
        }
    }
    return result;
}

int CHBParaBitField::readFromStream(CHBStream *stream, int statusOnly)
{
    int result = 0;
    CHBTrace trace(&traceReadFromStream);
    if (stream) {
        unsigned char *data = new unsigned char[size()];
        if (stream->read(data, size()) == size()) {
            unsigned long long value = 0;
            unsigned char index = 0;
            m_value.m_bits = 0;
            m_value.m_mask = ~0ULL;
            if (m_packed) {
                switch ((unsigned)size()) {
                case 1:
                    m_value.m_mask = data[0] >> 4 & 15;
                    m_value.m_bits = data[0] & 15;
                    break;
                case 2:
                    m_value.m_mask = data[0];
                    m_value.m_bits = data[1];
                    break;
                case 4:
                    m_value.m_mask = data[1];
                    value = data[0];
                    value <<= 8;
                    m_value.m_mask |= value;
                    m_value.m_bits = data[3];
                    value = data[2];
                    value <<= 8;
                    m_value.m_bits |= value;
                    break;
                }
            } else {
                signed char shift;
                for (shift = (m_value.m_size - 1) / 8 * 8; shift >= 0; shift -= 8)
                    index++;
                for (shift = (m_value.m_size - 1) / 8 * 8; shift >= 0; shift -= 8) {
                    if (index < (unsigned)size()) {
                        value = data[index];
                        value <<= shift;
                        m_value.m_bits |= value;
                        index++;
                    }
                }
            }
            setPending(1);
            result = 1;
            setRequested(1);
            if (m_error == PARAMETER_NOT_SET || m_error == PARAMETER_NOT_READ)
                m_error = PARAMETER_OK;
            if (statusOnly || !mostConfiguration()->keepsSetValues()) {
                m_setValue.m_bits = m_value.m_bits;
                m_setValue.m_mask = m_value.m_mask;
                m_setValue.m_size = m_value.m_size;
            }
        } else {
            m_error = PARAMETER_BAD_LENGTH;
            trace.warning(msgReadError);
        }
        delete[] data;
    }
    return result;
}

int CHBParaBitField::size()
{
    unsigned bytes = ((m_value.m_size - 1) / 8 + 1) * 2;
    if (m_packed) {
        bytes = 1;
        if (m_value.m_size > 4)
            bytes = 2;
        if (m_value.m_size > 8)
            bytes = 4;
        if (m_value.m_size > 16)
            bytes = 0;
    }
    return bytes;
}
