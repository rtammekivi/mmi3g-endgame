/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CSmsTimeStampC1ERKS_=0x08961e70 _ZN9CHBStringC1ERKS_=0x08078b38 _ZTV13CSmsTimeStamp=0x09934d34 _ZTV12CSmsValidity=0x09934d08 _ZTV17CSmsSubmitMessage=0x09934e70 _ZTV11CSmsAddress=0x09935580 _ZN9CSmsEntryC1ERKS_=0x08961f44 _ZN12CSmsValidityC1ERKS_=0x08967b30 _ZN17CSmsSubmitMessageC1ERKS_=0x08967b5c _ZN9CDateTimeC1ERKS_=0x0832a832 memcpy=0x08049910 */
#include "CHBString.h"

class CDateTime {
public:
    CDateTime(const CDateTime &other);

private:
    int m_data[2];
};

class CSmsTimeStamp {
public:
    CSmsTimeStamp(const CSmsTimeStamp &other);
    CSmsTimeStamp &operator=(const CSmsTimeStamp &other) __asm__("FUN_08962b18");
    virtual ~CSmsTimeStamp();

private:
    int m_valid;
    CDateTime m_time;
    signed char m_zone;
};

class CSmsValidity {
public:
    CSmsValidity(const CSmsValidity &other);
    CSmsValidity &operator=(const CSmsValidity &other) __asm__("FUN_08962b50");
    virtual ~CSmsValidity();

private:
    int m_format;
    unsigned char m_period;
    CSmsTimeStamp m_time;
};

struct CSmsDigits {
    char m_digits[20];
};

class CSmsAddress {
public:
    CSmsAddress(const CSmsAddress &other)
        : m_type(other.m_type), m_plan(other.m_plan), m_length(other.m_length), m_digits(other.m_digits)
    {
    }
    CSmsAddress &operator=(const CSmsAddress &other)
    {
        m_type = other.m_type;
        m_plan = other.m_plan;
        m_length = other.m_length;
        m_digits = other.m_digits;
        return *this;
    }
    virtual ~CSmsAddress();

private:
    int m_type;
    int m_plan;
    int m_length;
    CSmsDigits m_digits;
};

class CSmsSubmitMessage {
public:
    CSmsSubmitMessage(const CSmsSubmitMessage &other);
    CSmsSubmitMessage &operator=(const CSmsSubmitMessage &other) __asm__("FUN_08962b84");
    virtual ~CSmsSubmitMessage();

private:
    CSmsAddress m_center;
    CSmsValidity m_validity;
    int m_statusReport;
    unsigned char m_coding;
    unsigned short m_reference;
};

class CSmsTime {
public:
    CSmsTime() {}

private:
    short m_year;
    unsigned char m_month;
    unsigned char m_day;
    unsigned char m_hour;
    unsigned char m_minute;
    unsigned char m_second;
};

class CSmsEntry {
public:
    CSmsEntry(const CSmsEntry &other);

private:
    int m_index;
    int m_storage;
    CHBString m_number;
    CHBString m_name;
    int m_type;
    int m_status;
    CSmsTime m_time;
    unsigned char m_reference;
    unsigned char m_partCount;
    unsigned char m_part;
};

CSmsTimeStamp::CSmsTimeStamp(const CSmsTimeStamp &other)
    : m_valid(other.m_valid), m_time(other.m_time), m_zone(other.m_zone)
{
}

CSmsEntry::CSmsEntry(const CSmsEntry &other)
    : m_index(other.m_index), m_storage(other.m_storage), m_number(other.m_number), m_name(other.m_name),
      m_type(other.m_type), m_status(other.m_status), m_time(other.m_time), m_reference(other.m_reference),
      m_partCount(other.m_partCount), m_part(other.m_part)
{
}

CSmsValidity &CSmsValidity::operator=(const CSmsValidity &other)
{
    m_format = other.m_format;
    m_period = other.m_period;
    m_time = other.m_time;
    return *this;
}

CSmsSubmitMessage &CSmsSubmitMessage::operator=(const CSmsSubmitMessage &other)
{
    m_center = other.m_center;
    m_validity = other.m_validity;
    m_statusReport = other.m_statusReport;
    m_coding = other.m_coding;
    m_reference = other.m_reference;
    return *this;
}

CSmsValidity::CSmsValidity(const CSmsValidity &other)
    : m_format(other.m_format), m_period(other.m_period), m_time(other.m_time)
{
}

CSmsSubmitMessage::CSmsSubmitMessage(const CSmsSubmitMessage &other)
    : m_center(other.m_center), m_validity(other.m_validity), m_statusReport(other.m_statusReport),
      m_coding(other.m_coding), m_reference(other.m_reference)
{
}
