/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti -fno-inline-functions -fno-gcse -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN6CValueC1Ev=0x08f53860 _ZN6CValueC1EPKc=0x08f533f0 _ZN6CValueC1EjPKvi=0x08f537e4 _ZN6CValueC1EitjPKv=0x08f52720 _ZN6CValueC1Ejj=0x08f53710 _ZN6CValueC1Em=0x08f53550 _ZN6CValueC1El=0x08f535d0 _ZN6CValueC1ERKS_=0x08f52770 _ZN6CValueD1Ev=0x08f51b00 _ZN6CValueD0Ev=0x08f51b48 _ZTV6CValue=0x0992e5c0 _ZdlPv=0x0807e414 memcpy=0x08049910 memmove=0x0804929c strlen=0x0804cc08 __fpscr_values=0x09a61230 */
#include "CValue.h"

extern "C" {
void *memcpy(void *destination, const void *source, unsigned size);
unsigned strlen(const char *text);
void *memmove(void *destination, const void *source, unsigned size);
void *hbCalloc(unsigned count, unsigned size) __asm__("FUN_0805e840");
void *hbRealloc(void *memory, unsigned size) __asm__("FUN_0805e680");
void hbFree(void *memory) __asm__("FUN_0805e7a0");
}

unsigned getMilliseconds() __asm__("FUN_08f52d1c");

extern const CValue emptyValue __asm__("d_09d767c4");
extern const char sInitFailed[] __asm__("s_0992e6ac");
extern const char sSetFailed[] __asm__("s_0992e67c");
extern const char sResizeFailed[] __asm__("s_0992e6d8");
extern const char sAppendFailed[] __asm__("s_0992e708");

#define logError(...) (CNdrLog::instance().setCode(1400, 5), CNdrLog::write(1, __VA_ARGS__))

CValue::~CValue()
{
    if (m_data) {
        hbFree(m_data);
        m_data = 0;
    }
    m_capacity = 0;
    m_value = 0;
}

char *CValue::buffer() const
{
    if (m_data)
        return m_data->bytes();
    return 0;
}

unsigned CValue::size() const
{
    return m_data ? m_data->m_length + CValueData::HeaderSize : 0;
}

unsigned CValue::read(unsigned size, void *data) const
{
    unsigned result = 0;
    unsigned available = length();
    bool isValid = data && size;
    if (isValid && available) {
        result = available <= size ? available : size;
        const void *source = buffer();
        if (source)
            memcpy(data, source, result);
        else
            result = 0;
    }
    return result;
}

int CValue::toBool() const
{
    int result = 0;
    switch (type()) {
    case SByte:
    case UByte:
    case Int:
    case Short:
    case UShort:
    case Long:
    case ULong:
        result = m_value != 0;
        break;
    case Float: {
        float value = 0;
        read(sizeof value, &value);
        result = value != 0;
        break;
    }
    }
    return result;
}

float CValue::toFloat() const
{
    float result = 0;
    switch (type()) {
    case UByte:
    case UShort:
    case ULong:
        result = m_value;
        break;
    case SByte:
    case Int:
    case Short:
    case Long:
        result = (long)m_value;
        break;
    case Float:
        read(sizeof result, &result);
        break;
    }
    return result;
}

unsigned CValue::count() const
{
    unsigned result = 0;
    if (type() == Array)
        memcpy(&result, buffer(), sizeof result);
    return result;
}

CValue &CValue::addSByte(signed char value)
{
    if (!setSByte(value))
        reset(Empty);
    return *this;
}

CValue &CValue::addUByte(unsigned char value)
{
    if (!setUByte(value))
        reset(Empty);
    return *this;
}

CValue &CValue::addShort(short value)
{
    if (!setShort(value))
        reset(Empty);
    return *this;
}

CValue &CValue::addUShort(unsigned short value)
{
    if (!setUShort(value))
        reset(Empty);
    return *this;
}

CValue &CValue::addLong(long value)
{
    if (!setLong(value))
        reset(Empty);
    return *this;
}

CValue &CValue::addULong(unsigned long value)
{
    if (!setULong(value))
        reset(Empty);
    return *this;
}

CValue &CValue::addFloat(float value)
{
    if (!setFloat(value))
        reset(Empty);
    return *this;
}

unsigned CValue::doSet(short type, unsigned short stamp, unsigned length, const void *data)
{
    unsigned result = 0;
    if ((data && length) != 0) {
        bool isReady = true;
        if (m_capacity < length + CValueData::HeaderSize) {
            unsigned size = length + CValueData::HeaderSize;
            void *memory = 0;
            if (m_data)
                memory = hbRealloc(m_data, size);
            if (memory) {
                m_capacity = size;
                m_data = (CValueData *)memory;
            } else {
                isReady = false;
                logError(sSetFailed, size);
            }
        }
        void *target;
        if (isReady && (target = buffer()) && m_data) {
            m_data->m_type = type;
            m_data->m_stamp = stamp;
            m_data->m_length = length;
            memcpy(target, data, length);
            updateValue(length, data);
            result = 1;
        } else
            reset(Empty);
    } else
        reset(Empty);
    return result;
}

void CValue::import(unsigned size, const void *data)
{
    const CValueData *source = (const CValueData *)data;
    bool isValid = source && size > 7;
    if (isValid) {
        if (source->m_length <= size - 8)
            doSet(source->m_type, source->m_stamp, source->m_length, source + 1);
        else
            reset(Empty);
    }
}

CValue &CValue::operator=(const CValue &other)
{
    if (this != &other)
        doSet(other.type(), other.stamp(), other.length(), other.buffer());
    return *this;
}

int CValue::isNumeric() const
{
    int valueType = type();
    return valueType == SByte || valueType == UByte || valueType == Short || valueType == UShort || valueType == Long
        || valueType == ULong || valueType == Float;
}

int CValue::isLessOrEqual(const CValue &other) const
{
    int result = 0;
    int left = type();
    int right = other.type();
    if (isNumeric() != 0 && other.isNumeric() != 0) {
        bool isFloat = left == Float || right == Float;
        if (isFloat)
            result = toFloat() <= other.toFloat();
        else if (left == ULong) {
            if (right == ULong)
                result = toULong() <= other.toULong();
            else if (other.toLong() >= 0)
                result = toULong() <= other.toULong();
        } else if (right == ULong) {
            if (toLong() < 0)
                result = 1;
            else
                result = toULong() <= other.toULong();
        } else
            result = toLong() <= other.toLong();
    }
    return result;
}

int CValue::isGreaterOrEqual(const CValue &other) const
{
    int result = 0;
    int left = type();
    int right = other.type();
    if (isNumeric() != 0 && other.isNumeric() != 0) {
        bool isFloat = left == Float || right == Float;
        if (isFloat)
            result = toFloat() >= other.toFloat();
        else if (left == ULong) {
            if (right == ULong)
                result = toULong() >= other.toULong();
            else if (other.toLong() < 0)
                result = 1;
            else
                result = toULong() >= other.toULong();
        } else if (right == ULong) {
            if (toLong() >= 0)
                result = toULong() >= other.toULong();
        } else
            result = toLong() >= other.toLong();
    }
    return result;
}

void CValue::init(unsigned length)
{
    m_capacity = length + CValueData::HeaderSize;
    m_value = 0;
    m_data = (CValueData *)hbCalloc(m_capacity, 1);
    if (m_data) {
        m_data->m_type = Empty;
        m_data->m_length = length;
    } else {
        logError(sInitFailed, m_capacity);
        m_capacity = 0;
    }
}

CValue::CValue(int type, unsigned short stamp, unsigned length, const void *data)
{
    init(4);
    doSet(type, stamp, length, data);
}

CValue::CValue(const CValue &other) : m_data(0), m_value(0), m_capacity(0)
{
    init(4);
    *this = other;
}

CValue::CValue() : m_data(0), m_value(0), m_capacity(0)
{
    init(4);
    setStamp();
}

CValue::CValue(unsigned long value) : m_data(0), m_value(0), m_capacity(0)
{
    init(4);
    setULong(value);
}

CValue::CValue(long value) : m_data(0), m_value(0), m_capacity(0)
{
    init(4);
    setLong(value);
}

CValue::CValue(const char *text) : m_data(0), m_value(0), m_capacity(0)
{
    init(4);
    if (text)
        setText(text, strlen(text) + 1);
}

CValue::CValue(unsigned size, const void *data, int isImported) : m_data(0), m_value(0), m_capacity(0)
{
    init(size);
    if (isImported) {
        import(size, data);
    } else {
        doSet(Text, 0, size, data);
        setStamp();
    }
}

static inline void readPart(void *target, const char *&source, unsigned size)
{
    memcpy(target, source, size);
    source += size;
}

CValue CValue::member(unsigned key) const
{
    CValue result(emptyValue);
    if (type() == Record) {
        const char *position = buffer();
        if (position) {
            const char *end = position + length();
            unsigned memberKey = 0;
            short memberType = 0;
            unsigned short memberStamp = 0;
            unsigned memberLength = 0;
            do {
                const char *header = position;
readPart(&memberKey, header, sizeof memberKey);
readPart(&memberType, header, sizeof memberType);
readPart(&memberStamp, header, sizeof memberStamp);
readPart(&memberLength, header, sizeof memberLength);
position = header;
                if (memberKey != key && memberType != Record)
                    position += memberLength;
            } while (position != end && memberKey != key);
            if (memberKey == key)
                result = CValue(memberType, memberStamp, memberLength, position);
        }
    }
    return result;
}

int CValue::increase(int amount, unsigned index)
{
    int result = 0;
    switch (type()) {
    case SByte:
        addSByte(amount + toSByte());
        result = 1;
        break;
    case UByte:
        addUByte(amount += toUByte());
        result = 1;
        break;
    case Short:
        addShort(amount + toShort());
        result = 1;
        break;
    case UShort:
        addUShort(amount += toUShort());
        result = 1;
        break;
    case Long:
        addLong(amount + toLong());
        result = 1;
        break;
    case ULong:
        addULong(amount + toULong());
        result = 1;
        break;
    case Float:
        {
            float value = toFloat();
            addFloat(amount + value);
        }
        result = 1;
        break;
    case Array: {
        CValue element = at(index);
        if (element.type() != Array) {
            result = element.increase(amount, 0);
            if (result)
                result = setAt(element, index);
        }
        break;
    }
    }
    return result;
}

void CValue::clearStamps()
{
    if (m_data)
        m_data->m_stamp = 0;
    int valueType = type();
    char *data = buffer();
    clearMemberStamps(valueType, data, data + length());
}

void CValue::setStamp()
{
    if (m_data) {
        m_data->m_stamp = getMilliseconds();
        if (!m_data->m_stamp)
            m_data->m_stamp = 1;
    }
}

unsigned CValue::fill(unsigned size, char value)
{
    unsigned result = 0;
    if (type() == Text) {
        unsigned count = length();
        if (count > size)
            count = size;
        if (count) {
            char *data = buffer();
            if (data) {
                for (unsigned i = 0; i < count; i++)
                    data[i] = value;
                result = count;
                setStamp();
            }
        }
    }
    return result;
}

void CValue::resize(unsigned length)
{
    bool isReady = true;
    unsigned size = length + CValueData::HeaderSize;
    unsigned oldLength = this->length();
    if (m_capacity != size) {
        void *memory = m_data ? hbRealloc(m_data, size) : 0;
        if (memory) {
            m_capacity = size;
            m_data = (CValueData *)memory;
        } else {
            isReady = false;
            logError(sResizeFailed, size);
        }
        if (isReady) {
            if (m_data) {
                m_data->m_length = length;
                if (length < oldLength) {
                    m_data->m_type = Text;
                    char *data = buffer();
                    if (data) {
                        for (unsigned i = 0; i < length; i++)
                            data[i] = 0;
                    }
                }
            } else
                reset(Empty);
        } else
            reset(Empty);
        setStamp();
    }
}

void CValue::reset(short type)
{
    if (m_data) {
        m_data->m_type = type;
        m_data->m_length = 0;
    }
    setStamp();
    m_value = 0;
}

unsigned CValue::setBytes(const void *data, unsigned length)
{
    m_value = 0;
    unsigned result = doSet(Text, 0, length, data);
    setStamp();
    return result;
}

unsigned CValue::setText(const char *text, unsigned length)
{
    m_value = 0;
    unsigned result = doSet(Text, 0, length, text);
    setStamp();
    return result;
}

unsigned CValue::setDouble(double value)
{
    float data = value;
    unsigned result = doSet(Float, 0, sizeof data, &data);
    setStamp();
    return result;
}

unsigned CValue::setFloat(float value)
{
    unsigned result = doSet(Float, 0, sizeof value, &value);
    setStamp();
    return result;
}
