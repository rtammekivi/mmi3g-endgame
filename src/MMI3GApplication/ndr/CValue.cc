/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti -fno-inline-functions -fno-gcse -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN6CValueC1Ev=0x08f53860 _ZN6CValueC1EPKc=0x08f533f0 _ZN6CValueC1EjPKvi=0x08f537e4 _ZN6CValueC1EitjPKv=0x08f52720 _ZN6CValueC1Ejj=0x08f53710 _ZN6CValueC1Em=0x08f53550 _ZN6CValueC1El=0x08f535d0 _ZN6CValueC1ERKS_=0x08f52770 _ZN6CValueD1Ev=0x08f51b00 _ZN6CValueD0Ev=0x08f51b48 _ZTV6CValue=0x0992e5c0 _ZdlPv=0x0807e414 ClockTime_r=0x0804cbec _syspage_ptr=0x09a610f4 __udivdi3_i4=0x0804c428 memcpy=0x08049910 memmove=0x0804929c strlen=0x0804cc08 __fpscr_values=0x09a61230 */
#include "CValue.h"
#include "ndrTrace.h"

struct QTime {
    unsigned long long cycles_per_sec;
    unsigned long long nsec_tod_adjust;
    volatile unsigned long long nsec;
    unsigned long nsec_inc;
};

struct SysPage {
    char m_0[32];
    unsigned short m_qtime;
};

enum { CLOCK_MONOTONIC = 2 };

extern "C" {
extern SysPage *_syspage_ptr;
int ClockTime_r(int clock, const unsigned long long *set, unsigned long long *get);
void *memcpy(void *destination, const void *source, unsigned size);
unsigned strlen(const char *text);
void *memmove(void *destination, const void *source, unsigned size);
void *hbCalloc(unsigned count, unsigned size) __asm__("FUN_0805e840");
void *hbRealloc(void *memory, unsigned size) __asm__("FUN_0805e680");
void hbFree(void *memory) __asm__("FUN_0805e7a0");
}

unsigned getMilliseconds() __asm__("FUN_08f52d1c");

extern QTime *qtime __asm__("d_09d767d4");
extern const CValue emptyValue __asm__("d_09d767c4");
extern const char sInitFailed[] __asm__("s_0992e6ac");
extern const char sSetFailed[] __asm__("s_0992e67c");
extern const char sResizeFailed[] __asm__("s_0992e6d8");
extern const char sAppendFailed[] __asm__("s_0992e708");

#define logError(...) (CNdrLog::instance().setCode(1400, 5), CNdrLog::write(1, __VA_ARGS__))

static inline char *bytesOf(CValueData *data)
{
    if (data)
        return data->bytes();
    return 0;
}

static inline unsigned sizeOf(const CValueData *data)
{
    return data ? data->m_length + CValueData::HeaderSize : 0;
}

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
    return bytesOf(m_data);
}

unsigned CValue::size() const
{
    return sizeOf(m_data);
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

void CValue::updateValue(unsigned size, const void *data)
{
    if (data != 0) {
        switch (type()) {
        case Empty:
        case Array:
        case Text:
            m_value = 0;
            break;
        case SByte:
            if (size >= 1)
                m_value = *(const signed char *)data;
            break;
        case UByte:
            if (size >= 1)
                m_value = *(const unsigned char *)data;
            break;
        case Int:
            if (size >= sizeof m_value)
                memcpy(&m_value, data, sizeof m_value);
            break;
        case Short:
            if (size >= sizeof(short)) {
                short part = 0;
                memcpy(&part, data, sizeof part);
                m_value = part;
            }
            break;
        case UShort:
            if (size >= sizeof(unsigned short)) {
                unsigned short part = 0;
                memcpy(&part, data, sizeof part);
                m_value = part;
            }
            break;
        case Long:
            if (size >= sizeof m_value)
                memcpy(&m_value, data, sizeof m_value);
            break;
        case ULong:
            if (size >= sizeof m_value)
                memcpy(&m_value, data, sizeof m_value);
            break;
        case Float:
            if (size >= sizeof(float)) {
                float part = 0;
                memcpy(&part, data, sizeof part);
                m_value = (unsigned long)part;
            }
            break;
        default:
            m_value = 0;
            break;
        }
    } else {
        m_value = 0;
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

CValue CValue::at(unsigned index) const
{
    if (type() == Array) {
        unsigned count = 0;
        memcpy(&count, buffer(), sizeof count);
        if (index < count) {
            short elementType = 0;
            unsigned short elementStamp = 0;
            unsigned elementLength = 0;
            unsigned offset = sizeof count;
            for (unsigned i = 0; i <= index; i++) {
                memcpy(&elementLength, buffer() + offset + 4, sizeof elementLength);
                offset += elementLength + CValueData::HeaderSize;
            }
            memcpy(&elementType, buffer() + offset - elementLength - 8, sizeof elementType);
            memcpy(&elementStamp, buffer() + offset - elementLength - 6, sizeof elementStamp);
            const char *element = buffer() + offset - elementLength;
            return CValue(elementType, elementStamp, elementLength, element);
        }
    } else if (index == 0) {
        return *this;
    }
    return emptyValue;
}

void CValue::clearMemberStamps(int type, char *data, char *end)
{
    switch (type) {
    case Array: {
        unsigned count = 0;
        short elementType = 0;
        unsigned elementLength = 0;
        memcpy(&count, data, sizeof count);
        data += sizeof count;
        for (unsigned i = 0; i < count; i++) {
            memcpy(&elementType, data, sizeof elementType);
            data += sizeof elementType;
            for (unsigned char byte = 0; byte < sizeof(unsigned short); byte++)
                data[byte] = 0;
            data += sizeof(unsigned short);
            memcpy(&elementLength, data, sizeof elementLength);
            data += sizeof elementLength;
            bool isNested = elementType == Array || elementType == Record;
            if (isNested)
                clearMemberStamps(elementType, data, data + elementLength);
            data += elementLength;
        }
        break;
    }
    case Record: {
        short memberType = 0;
        unsigned memberLength = 0;
        do {
            data += sizeof(unsigned);
            memcpy(&memberType, data, sizeof memberType);
            data += sizeof memberType;
            for (unsigned char byte = 0; byte < sizeof(unsigned short); byte++)
                data[byte] = 0;
            data += sizeof(unsigned short);
            memcpy(&memberLength, data, sizeof memberLength);
            data += sizeof memberLength;
            bool isNested = memberType == Array || memberType == Record;
            if (isNested)
                clearMemberStamps(memberType, data, data + memberLength);
            data += memberLength;
        } while (data < end);
        break;
    }
    }
}

unsigned getMilliseconds()
{
    QTime *clock = qtime;
    unsigned long long time;
    unsigned long long now;
    if (clock == 0) {
        qtime = (QTime *)((char *)_syspage_ptr + _syspage_ptr->m_qtime);
        clock = qtime;
    }
    do
        time = clock->nsec;
    while (time != clock->nsec);
    do {
        if (clock->nsec_inc != 0)
            if (time != -1ull)
                break;
        if (ClockTime_r(CLOCK_MONOTONIC, 0, &now) != 0)
            return 0;
        time = now;
    } while (0);
    return time / 1000000;
}

void CValue::append(unsigned key, const CValue &value)
{
    int ownType = type();
    if ((this != &value && ownType == Record) != 0) {
        bool isReady = true;
        unsigned needed = value.size() + sizeof key;
        if (m_capacity - size() < needed) {
            needed += size();
            void *memory = m_data ? hbRealloc(m_data, needed) : 0;
            if (memory) {
                m_capacity = needed;
                m_data = (CValueData *)memory;
            } else {
                isReady = false;
                logError(sAppendFailed, needed);
            }
        }
        if (isReady && m_data) {
            const CValueData *source = value.data();
            if (source) {
                char *target = (char *)data();
                if (target) {
                    memcpy(target + size(), &key, sizeof key);
                    m_data->m_length += sizeof key;
                    char *end = target + size();
                    memcpy(end, source, value.size());
                    m_data->m_length += value.size();
                } else
                    reset(Empty);
            }
        } else
            reset(Empty);
        setStamp();
    }
}

unsigned CValue::setAt(const CValue &value, unsigned index)
{
    unsigned result = 0;
    if (type() == Array) {
        unsigned count = 0;
        char *elements = buffer();
        if (elements) {
            memcpy(&count, elements, sizeof count);
            if (index < count) {
                bool isReady = true;
                unsigned elementLength = 0;
                unsigned offset = sizeof count;
                for (unsigned i = 0; i <= index; i++) {
                    memcpy(&elementLength, elements + offset + 4, sizeof elementLength);
                    offset += elementLength + CValueData::HeaderSize;
                }
                unsigned length = value.length();
                if (length < elementLength) {
                    if (index + 1 < count) {
                        char *source = elements + offset;
                        memmove(source - (elementLength - length), source, this->length() - offset);
                    }
                    if (m_data)
                        m_data->m_length -= elementLength - length;
                    else
                        isReady = false;
                } else if (length > elementLength) {
                    unsigned needed = this->length() + length - elementLength + CValueData::HeaderSize;
                    if (m_capacity < needed) {
                        void *memory = m_data ? hbRealloc(m_data, needed) : 0;
                        if (memory) {
                            m_capacity = needed;
                            m_data = (CValueData *)memory;
                        } else {
                            isReady = false;
                            logError(sSetFailed, needed);
                        }
                    }
                    if (isReady) {
                        if (index + 1 < count) {
                            char *moved = buffer();
                            if (moved) {
                                char *source = moved + offset;
                                char *destination = source;
                                destination += length - elementLength;
                                memmove(destination, source, this->length() - offset);
                            } else
                                isReady = false;
                        }
                        if (m_data)
                            m_data->m_length += length - elementLength;
                        else
                            isReady = false;
                    }
                }
                if (isReady) {
                    result = 0;
                    const CValueData *source = value.data();
                    if (source) {
                        char *target = buffer();
                        if (target) {
                            memcpy(target + offset - elementLength - 8, source, value.size());
                            result = 1;
                        }
                    }
                } else {
                    reset(Empty);
                    result = 0;
                }
                setStamp();
            }
        }
    } else {
        if (index == 0) {
            if (this != &value) {
                result = doSet(value.type(), 0, value.length(), value.buffer());
                setStamp();
            }
        }
    }
    return result;
}

CValue::CValue(const unsigned count, const unsigned elementSize)
    : m_data(0), m_value(0), m_capacity(0)
{
    init((elementSize + CValueData::HeaderSize) * count + sizeof count);
    if (m_data) {
        m_data->m_type = Array;
        memcpy(bytesOf(m_data), &count, sizeof count);
        m_data->m_length = sizeof count;
        const unsigned header = 0;
        for (unsigned i = 0; i < count; i++) {
            char *target = (char *)m_data;
            target += sizeOf((CValueData *)target);
            memcpy(target, &header, sizeof header);
            m_data->m_length += sizeof header;
            target = (char *)m_data;
            target += sizeOf((CValueData *)target);
            memcpy(target, &elementSize, sizeof elementSize);
            m_data->m_length += elementSize + sizeof elementSize;
        }
        setStamp();
    }
}
