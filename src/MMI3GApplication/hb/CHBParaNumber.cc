/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN13CHBParaNumber14validateStreamEP9CHBStream=0x0809dd24 _ZN13CHBParaNumberC1E17CHBParaNumberType=0x0809c734 _ZN13CHBParaNumberC1Ea=0x0809c80c _ZN13CHBParaNumberC1EaRK17CHBParaNumberInfo=0x0809c8cc _ZN13CHBParaNumberC1Eh=0x0809c988 _ZN13CHBParaNumberC1EhRK17CHBParaNumberInfo=0x0809ca50 _ZN13CHBParaNumberC1EsRK17CHBParaNumberInfo=0x0809cb14 _ZN13CHBParaNumberC1Et=0x0809cbd0 _ZN13CHBParaNumberC1EtRK17CHBParaNumberInfo=0x0809cc98 _ZN13CHBParaNumberC1Ei=0x0809cd5c _ZN13CHBParaNumberC1EiRK17CHBParaNumberInfo=0x0809cdf4 _ZN13CHBParaNumberC1Ej=0x0809ce88 _ZN13CHBParaNumberC1EjRK17CHBParaNumberInfo=0x0809cf20 _ZN12CHBParameterC2Ev=0x0809e198 _ZTV13CHBParaNumber=0x093d87c0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBParaNumber.h"

extern const CHBTraceInfo traceParaNumber __asm__("d_09a6ba34");
extern const CHBParaNumberInfo uint8Info __asm__("d_09a6ba18");
extern const CHBParaNumberInfo int8Info __asm__("d_09a6ba08");
extern const CHBParaNumberInfo uint16Info __asm__("d_09a6b9f8");
extern const CHBParaNumberInfo int16Info __asm__("d_09a6b9e8");
extern const CHBParaNumberInfo uint32Info __asm__("d_09a6b9d8");
extern const CHBParaNumberInfo int32Info __asm__("d_09a6b9c8");
extern const char initShortOutOfRange[] __asm__("s_093d884c");
extern const char initUnsignedShortOutOfRange[] __asm__("s_093d8880");
extern const char initLongOutOfRange[] __asm__("s_093d88b4");
extern const char initUnsignedLongOutOfRange[] __asm__("s_093d88e8");
extern const char setUnsignedShortOutOfRange[] __asm__("s_093d891c");
extern const char setShortOutOfRange[] __asm__("s_093d8950");
extern const char setUnsignedLongOutOfRange[] __asm__("s_093d8984");
extern const char setLongOutOfRange[] __asm__("s_093d89b4");

static inline const CHBParaNumberInfo *defaultInfo(CHBParaNumberType type)
{
    if (type == NUMBER_UINT8)
        return &uint8Info;
    if (type == NUMBER_INT8)
        return &int8Info;
    if (type == NUMBER_UINT16)
        return &uint16Info;
    if (type == NUMBER_INT16)
        return &int16Info;
    if (type == NUMBER_UINT32)
        return &uint32Info;
    if (type == NUMBER_INT32)
        return &int32Info;
    return &uint8Info;
}

CHBParaNumber::CHBParaNumber(CHBParaNumberType type)
    : m_info(defaultInfo(type))
{
    setLocked(0);
    switch (type) {
    case NUMBER_UINT8:
        m_requested.m_uint8 = 0;
        m_current.m_uint8 = 0;
        break;
    case NUMBER_INT8:
        m_requested.m_int8 = 0;
        m_current.m_int8 = 0;
        break;
    case NUMBER_UINT16:
        m_requested.m_uint16 = 0;
        m_current.m_uint16 = 0;
        break;
    case NUMBER_INT16:
        m_requested.m_int16 = 0;
        m_current.m_int16 = 0;
        break;
    case NUMBER_UINT32:
        m_requested.m_uint32 = 0;
        m_current.m_uint32 = 0;
        break;
    case NUMBER_INT32:
        m_requested.m_int32 = 0;
        m_current.m_int32 = 0;
        break;
    }
}

CHBParaNumber::CHBParaNumber(signed char value)
    : m_info(&int8Info)
{
    int inRange = 0;
    CHBTrace trace(&traceParaNumber);
    setLocked(0);
    if (m_info->m_min.m_int8 <= value && m_info->m_max.m_int8 >= value)
        inRange = 1;
    if (inRange) {
        m_requested.m_int8 = value;
        m_current.m_int8 = value;
    } else {
        trace.warning(initShortOutOfRange, m_info->m_min.m_int8, m_info->m_max.m_int8, value);
        setError(PARAMETER_OUT_OF_RANGE);
        m_requested.m_int8 = 0;
        m_current.m_int8 = 0;
    }
}

CHBParaNumber::CHBParaNumber(signed char value, const CHBParaNumberInfo &info)
    : m_info(&info)
{
    int inRange = 0;
    CHBTrace trace(&traceParaNumber);
    setLocked(0);
    if (m_info->m_min.m_int8 <= value && m_info->m_max.m_int8 >= value)
        inRange = 1;
    if (inRange) {
        m_requested.m_int8 = value;
        m_current.m_int8 = value;
    } else {
        trace.warning(initShortOutOfRange, m_info->m_min.m_int8, m_info->m_max.m_int8, value);
        setError(PARAMETER_OUT_OF_RANGE);
        m_requested.m_int8 = 0;
        m_current.m_int8 = 0;
    }
}

CHBParaNumber::CHBParaNumber(unsigned char value)
    : m_info(&uint8Info)
{
    int inRange = 0;
    CHBTrace trace(&traceParaNumber);
    setLocked(0);
    if (m_info->m_min.m_uint8 <= value && m_info->m_max.m_uint8 >= value)
        inRange = 1;
    if (inRange) {
        m_requested.m_uint8 = value;
        m_current.m_uint8 = value;
    } else {
        trace.warning(initUnsignedShortOutOfRange, m_info->m_min.m_uint8, m_info->m_max.m_uint8, value);
        setError(PARAMETER_OUT_OF_RANGE);
        m_requested.m_uint8 = 0;
        m_current.m_uint8 = 0;
    }
}

CHBParaNumber::CHBParaNumber(unsigned char value, const CHBParaNumberInfo &info)
    : m_info(&info)
{
    int inRange = 0;
    CHBTrace trace(&traceParaNumber);
    setLocked(0);
    if (m_info->m_min.m_uint8 <= value && m_info->m_max.m_uint8 >= value)
        inRange = 1;
    if (inRange) {
        m_requested.m_uint8 = value;
        m_current.m_uint8 = value;
    } else {
        trace.warning(initUnsignedShortOutOfRange, m_info->m_min.m_uint8, m_info->m_max.m_uint8, value);
        setError(PARAMETER_OUT_OF_RANGE);
        m_requested.m_uint8 = 0;
        m_current.m_uint8 = 0;
    }
}

CHBParaNumber::CHBParaNumber(short value, const CHBParaNumberInfo &info)
    : m_info(&info)
{
    int inRange = 0;
    CHBTrace trace(&traceParaNumber);
    setLocked(0);
    if (m_info->m_min.m_int16 <= value && m_info->m_max.m_int16 >= value)
        inRange = 1;
    if (inRange) {
        m_requested.m_int16 = value;
        m_current.m_int16 = value;
    } else {
        trace.warning(initShortOutOfRange, m_info->m_min.m_int16, m_info->m_max.m_int16, value);
        setError(PARAMETER_OUT_OF_RANGE);
        m_requested.m_int16 = 0;
        m_current.m_int16 = 0;
    }
}

CHBParaNumber::CHBParaNumber(unsigned short value)
    : m_info(&uint16Info)
{
    int inRange = 0;
    CHBTrace trace(&traceParaNumber);
    setLocked(0);
    if (m_info->m_min.m_uint16 <= value && m_info->m_max.m_uint16 >= value)
        inRange = 1;
    if (inRange) {
        m_requested.m_uint16 = value;
        m_current.m_uint16 = value;
    } else {
        trace.warning(initUnsignedShortOutOfRange, m_info->m_min.m_uint16, m_info->m_max.m_uint16, value);
        setError(PARAMETER_OUT_OF_RANGE);
        m_requested.m_uint16 = 0;
        m_current.m_uint16 = 0;
    }
}

CHBParaNumber::CHBParaNumber(unsigned short value, const CHBParaNumberInfo &info)
    : m_info(&info)
{
    int inRange = 0;
    CHBTrace trace(&traceParaNumber);
    setLocked(0);
    if (m_info->m_min.m_uint16 <= value && m_info->m_max.m_uint16 >= value)
        inRange = 1;
    if (inRange) {
        m_requested.m_uint16 = value;
        m_current.m_uint16 = value;
    } else {
        trace.warning(initUnsignedShortOutOfRange, m_info->m_min.m_uint16, m_info->m_max.m_uint16, value);
        setError(PARAMETER_OUT_OF_RANGE);
        m_requested.m_uint16 = 0;
        m_current.m_uint16 = 0;
    }
}

CHBParaNumber::CHBParaNumber(int value)
    : m_info(&int32Info)
{
    int inRange = 0;
    CHBTrace trace(&traceParaNumber);
    setLocked(0);
    if (value >= m_info->m_min.m_int32 && value <= m_info->m_max.m_int32)
        inRange = 1;
    if (inRange) {
        m_requested.m_int32 = value;
        m_current.m_int32 = value;
    } else {
        trace.warning(initLongOutOfRange, m_info->m_min.m_int32, m_info->m_max.m_int32, value);
        setError(PARAMETER_OUT_OF_RANGE);
        m_requested.m_int32 = 0;
        m_current.m_int32 = 0;
    }
}

CHBParaNumber::CHBParaNumber(int value, const CHBParaNumberInfo &info)
    : m_info(&info)
{
    int inRange = 0;
    CHBTrace trace(&traceParaNumber);
    setLocked(0);
    if (value >= m_info->m_min.m_int32 && value <= m_info->m_max.m_int32)
        inRange = 1;
    if (inRange) {
        m_requested.m_int32 = value;
        m_current.m_int32 = value;
    } else {
        trace.warning(initLongOutOfRange, m_info->m_min.m_int32, m_info->m_max.m_int32, value);
        setError(PARAMETER_OUT_OF_RANGE);
        m_requested.m_int32 = 0;
        m_current.m_int32 = 0;
    }
}

CHBParaNumber::CHBParaNumber(unsigned value)
    : m_info(&uint32Info)
{
    int inRange = 0;
    CHBTrace trace(&traceParaNumber);
    setLocked(0);
    if (value >= m_info->m_min.m_uint32 && value <= m_info->m_max.m_uint32)
        inRange = 1;
    if (inRange) {
        m_requested.m_uint32 = value;
        m_current.m_uint32 = value;
    } else {
        trace.warning(initUnsignedLongOutOfRange, m_info->m_min.m_uint32, m_info->m_max.m_uint32, value);
        setError(PARAMETER_OUT_OF_RANGE);
        m_requested.m_uint32 = 0;
        m_current.m_uint32 = 0;
    }
}

CHBParaNumber::CHBParaNumber(unsigned value, const CHBParaNumberInfo &info)
    : m_info(&info)
{
    int inRange = 0;
    CHBTrace trace(&traceParaNumber);
    setLocked(0);
    if (value >= m_info->m_min.m_uint32 && value <= m_info->m_max.m_uint32)
        inRange = 1;
    if (inRange) {
        m_requested.m_uint32 = value;
        m_current.m_uint32 = value;
    } else {
        trace.warning(initUnsignedLongOutOfRange, m_info->m_min.m_uint32, m_info->m_max.m_uint32, value);
        setError(PARAMETER_OUT_OF_RANGE);
        m_requested.m_uint32 = 0;
        m_current.m_uint32 = 0;
    }
}

int CHBParaNumber::set(signed char value)
{
    int result = 0;
    CHBTrace trace(&traceParaNumber);
    if (m_info->m_type == NUMBER_INT8) {
        resetErrorNotReady();
        bool inRange = m_info->isInRange(value);
        result = inRange;
        if (inRange) {
            int valid = isValid();
            if (currentInt8() != value || !valid)
                setChanged(1);
            m_current.m_int8 = value;
            result = isValidValue();
            setPending(0);
            setValid(1);
            m_error = PARAMETER_OK;
        } else {
            trace.warning(setShortOutOfRange, m_info->m_min.m_int8, m_info->m_max.m_int8, value);
        }
    } else {
        m_error = PARAMETER_BAD_POSITION;
    }
    return result;
}

int CHBParaNumber::set(unsigned short value)
{
    int result = 0;
    CHBTrace trace(&traceParaNumber);
    if (m_info->m_type == NUMBER_UINT16) {
        resetErrorNotReady();
        bool inRange = m_info->isInRange(value);
        result = inRange;
        if (inRange) {
            int valid = isValid();
            if (currentUint16() != value || !valid)
                setChanged(1);
            m_current.m_uint16 = value;
            result = isValidValue();
            setPending(0);
            setValid(1);
            m_error = PARAMETER_OK;
        } else {
            trace.warning(setUnsignedShortOutOfRange, m_info->m_min.m_uint16, m_info->m_max.m_uint16, value);
        }
    } else {
        m_error = PARAMETER_BAD_POSITION;
    }
    return result;
}

int CHBParaNumber::set(short value)
{
    int result = 0;
    CHBTrace trace(&traceParaNumber);
    if (m_info->m_type == NUMBER_INT16) {
        resetErrorNotReady();
        bool inRange = m_info->isInRange(value);
        result = inRange;
        if (inRange) {
            int valid = isValid();
            if (currentInt16() != value || !valid)
                setChanged(1);
            m_current.m_int16 = value;
            result = isValidValue();
            setPending(0);
            setValid(1);
            m_error = PARAMETER_OK;
        } else {
            trace.warning(setShortOutOfRange, m_info->m_min.m_int16, m_info->m_max.m_int16, value);
        }
    } else {
        m_error = PARAMETER_BAD_POSITION;
    }
    return result;
}

int CHBParaNumber::set(unsigned value)
{
    int result = 0;
    CHBTrace trace(&traceParaNumber);
    if (m_info->m_type == NUMBER_UINT32) {
        resetErrorNotReady();
        bool inRange = m_info->isInRange(value);
        result = inRange;
        if (inRange) {
            int valid = isValid();
            if (currentUint32() != value || !valid)
                setChanged(1);
            m_current.m_uint32 = value;
            result = isValidValue();
            setPending(0);
            setValid(1);
            m_error = PARAMETER_OK;
        } else {
            trace.warning(setUnsignedLongOutOfRange, m_info->m_min.m_uint32, m_info->m_max.m_uint32, value);
        }
    } else {
        m_error = PARAMETER_BAD_POSITION;
    }
    return result;
}

int CHBParaNumber::set(int value)
{
    int result = 0;
    CHBTrace trace(&traceParaNumber);
    if (m_info->m_type == NUMBER_INT32) {
        resetErrorNotReady();
        bool inRange = m_info->isInRange(value);
        result = inRange;
        if (inRange) {
            int valid = isValid();
            if (currentInt32() != value || !valid)
                setChanged(1);
            m_current.m_int32 = value;
            result = isValidValue();
            setPending(0);
            setValid(1);
            m_error = PARAMETER_OK;
        } else {
            trace.warning(setLongOutOfRange, m_info->m_min.m_int32, m_info->m_max.m_int32, value);
        }
    } else {
        m_error = PARAMETER_BAD_POSITION;
    }
    return result;
}

signed char CHBParaNumber::getInt8()
{
    signed char value = 0;
    CHBTrace trace(&traceParaNumber);
    if (m_info->m_type == NUMBER_INT8)
        value = m_requested.m_int8;
    return value;
}

short CHBParaNumber::getInt16()
{
    short value = 0;
    CHBTrace trace(&traceParaNumber);
    if (m_info->m_type == NUMBER_INT16)
        value = m_requested.m_int16;
    return value;
}

extern const char incomingUnsignedShortOutOfRange[] __asm__("s_093d89e4");
extern const char incomingShortOutOfRange[] __asm__("s_093d8a24");
extern const char incomingLongOutOfRange[] __asm__("s_093d8a64");
extern const char incomingUnsignedLongOutOfRange[] __asm__("s_093d8aa0");
extern const char errorValidating[] __asm__("s_093d8adc");

int CHBParaNumber::recover()
{
    int recovered = 0;
    switch (m_error) {
    case PARAMETER_OK:
        recovered = 1;
        break;
    case PARAMETER_OUT_OF_RANGE:
        m_error = PARAMETER_OK;
        if (isValidValue())
            recovered = 1;
        break;
    case PARAMETER_NOT_SET:
        m_error = PARAMETER_OK;
        if (isValidValue())
            recovered = 1;
        break;
    case PARAMETER_BAD_POSITION:
        m_error = PARAMETER_OK;
        recovered = 1;
        break;
    }
    return recovered;
}

int CHBParaNumber::isInRange(int current)
{
    int result = 0;
    CHBTrace trace(&traceParaNumber);
    const CHBParaNumberInfo *info = m_info;
    int type = info->m_type;
    if (current) {
        switch (type) {
        case NUMBER_UINT8:
            result = info->isInRange(m_current.m_uint8);
            break;
        case NUMBER_INT8:
            result = info->isInRange(m_current.m_int8);
            break;
        case NUMBER_UINT16:
            result = info->isInRange(m_current.m_uint16);
            break;
        case NUMBER_INT16:
            result = info->isInRange(m_current.m_int16);
            break;
        case NUMBER_UINT32:
            result = info->isInRange(m_current.m_uint32);
            break;
        case NUMBER_INT32:
            result = info->isInRange(m_current.m_int32);
            break;
        }
    } else {
        switch (type) {
        case NUMBER_UINT8:
            result = info->isInRange(m_requested.m_uint8);
            break;
        case NUMBER_INT8:
            result = info->isInRange(m_requested.m_int8);
            break;
        case NUMBER_UINT16:
            result = info->isInRange(m_requested.m_uint16);
            break;
        case NUMBER_INT16:
            result = info->isInRange(m_requested.m_int16);
            break;
        case NUMBER_UINT32:
            result = info->isInRange(m_requested.m_uint32);
            break;
        case NUMBER_INT32:
            result = info->isInRange(m_requested.m_int32);
            break;
        }
    }
    return result;
}

int CHBParaNumber::writeToStream(CHBStream *stream)
{
    int written = 0;
    CHBTrace trace(&traceParaNumber);
    unsigned char buffer[4];
    for (unsigned char i = 0; i < sizeof buffer; i++)
        buffer[i] = 0;
    if (stream) {
        if (m_info->type() == NUMBER_UINT8) {
            buffer[0] = m_current.m_uint8;
        } else if (m_info->type() == NUMBER_INT8) {
            buffer[0] = m_current.m_int8;
        } else if (m_info->type() == NUMBER_UINT16) {
            buffer[0] = m_current.m_uint16 >> 8;
            buffer[1] = m_current.m_uint16;
        } else if (m_info->type() == NUMBER_INT16) {
            buffer[0] = m_current.m_int16 >> 8;
            buffer[1] = m_current.m_int16;
        } else if (m_info->type() == NUMBER_UINT32) {
            buffer[0] = m_current.m_uint32 >> 24;
            buffer[1] = m_current.m_uint32 >> 16;
            buffer[2] = m_current.m_uint32 >> 8;
            buffer[3] = m_current.m_uint32;
        } else if (m_info->type() == NUMBER_INT32) {
            buffer[0] = m_current.m_uint32 >> 24;
            buffer[1] = m_current.m_uint32 >> 16;
            buffer[2] = m_current.m_uint32 >> 8;
            buffer[3] = m_current.m_uint32;
        }
        unsigned size = m_info->size();
        unsigned char count = stream->write(buffer, size);
        written = size == count;
    }
    return written;
}

static inline unsigned short shortFrom(const unsigned char *bytes)
{
    unsigned short value = bytes[0] << 8;
    value |= bytes[1];
    return value;
}

static inline int isApplied(int statusOnly, int keepsSetValue)
{
    if (statusOnly)
        return 1;
    if (!keepsSetValue)
        return 1;
    return 0;
}

static inline int keepsSetValues()
{
    return mostConfiguration()->keepsSetValues();
}

int CHBParaNumber::readFromStream(CHBStream *stream, int statusOnly)
{
    int result = 0;
    CHBTrace trace(&traceParaNumber);
    if (stream) {
        unsigned char buffer[4];
        unsigned size = m_info->size();
        unsigned count = stream->read(buffer, size);
        if (count == size) {
            switch (m_info->m_type) {
            case NUMBER_INT8:
                m_requested.m_int8 = buffer[0];
                if (isApplied(statusOnly, keepsSetValues()))
                    m_current.m_int8 = m_requested.m_int8;
                break;
            case NUMBER_UINT8:
                m_requested.m_uint8 = buffer[0];
                if (isApplied(statusOnly, keepsSetValues()))
                    m_current.m_uint8 = m_requested.m_uint8;
                break;
            case NUMBER_INT16:
                m_requested.m_int16 = shortFrom(buffer);
                if (isApplied(statusOnly, keepsSetValues()))
                    m_current.m_int16 = m_requested.m_int16;
                break;
            case NUMBER_UINT16:
                m_requested.m_uint16 = shortFrom(buffer);
                if (isApplied(statusOnly, keepsSetValues()))
                    m_current.m_uint16 = m_requested.m_uint16;
                break;
            case NUMBER_INT32:
                m_requested.m_int32 = buffer[0] << 24 | buffer[1] << 16 | buffer[2] << 8 | buffer[3];
                if (isApplied(statusOnly, keepsSetValues()))
                    m_current.m_int32 = m_requested.m_int32;
                break;
            case NUMBER_UINT32:
                m_requested.m_uint32 = buffer[0] << 24 | buffer[1] << 16 | buffer[2] << 8 | buffer[3];
                if (isApplied(statusOnly, keepsSetValues()))
                    m_current.m_uint32 = m_requested.m_uint32;
                break;
            }
            setPending(1);
            setRequested(1);
            result = 1;
            if (!isInRange(0)) {
                m_error = PARAMETER_OUT_OF_RANGE;
                result = 0;
            }
            resetError();
        } else if (count < size) {
            m_error = PARAMETER_BAD_STREAM;
        } else {
            m_error = PARAMETER_BAD_LENGTH;
        }
    }
    return result;
}

int CHBParaNumber::validateStream(CHBStream *stream)
{
    int result = 0;
    CHBTrace trace(&traceParaNumber);
    if (stream) {
        unsigned char buffer[4];
        unsigned size = m_info->size();
        unsigned count = stream->read(buffer, size);
        if (count == size) {
            switch (m_info->m_type) {
            case NUMBER_UINT8: {
                result = m_info->isInRange(buffer[0]);
                if (!result)
                    trace.warning(incomingUnsignedShortOutOfRange, m_info->m_min.m_uint8, m_info->m_max.m_uint8, buffer[0]);
                break;
            }
            case NUMBER_INT8: {
                result = m_info->isInRange(static_cast<signed char>(buffer[0]));
                if (!result)
                    trace.warning(incomingShortOutOfRange, m_info->m_min.m_int8, m_info->m_max.m_int8, static_cast<signed char>(buffer[0]));
                break;
            }
            case NUMBER_UINT16: {
                int raw = static_cast<unsigned short>(buffer[0] << 8) | buffer[1]; unsigned short value = raw;
                result = m_info->isInRange(static_cast<unsigned short>(value));
                if (!result)
                    trace.warning(incomingUnsignedShortOutOfRange, m_info->m_min.m_uint16, m_info->m_max.m_uint16, value);
                break;
            }
            case NUMBER_INT16: {
                int raw = static_cast<short>(buffer[0] << 8) | buffer[1]; short value = raw;
                result = m_info->isInRange(static_cast<short>(value));
                if (!result)
                    trace.warning(incomingShortOutOfRange, m_info->m_min.m_int16, m_info->m_max.m_int16, value);
                break;
            }
            case NUMBER_INT32: {
                int value = buffer[0] << 24 | buffer[1] << 16 | buffer[2] << 8 | buffer[3];
                result = m_info->isInRange(static_cast<int>(value));
                if (!result)
                    trace.warning(incomingLongOutOfRange, m_info->m_min.m_int32, m_info->m_max.m_int32, value);
                break;
            }
            case NUMBER_UINT32: {
                unsigned value = buffer[0] << 24 | buffer[1] << 16 | buffer[2] << 8 | buffer[3];
                result = m_info->isInRange(static_cast<unsigned>(value));
                if (!result)
                    trace.warning(incomingUnsignedLongOutOfRange, m_info->m_min.m_uint32, m_info->m_max.m_uint32, value);
                break;
            }
            }
            if (!result)
                m_error = PARAMETER_OUT_OF_RANGE;
        } else if (count < size) {
            m_error = PARAMETER_BAD_STREAM;
        } else {
            m_error = PARAMETER_BAD_LENGTH;
        }
    } else {
        m_error = PARAMETER_NO_STREAM;
    }
    if (!result && m_error != PARAMETER_BAD_STREAM)
        trace.warning(errorValidating);
    return result;
}
