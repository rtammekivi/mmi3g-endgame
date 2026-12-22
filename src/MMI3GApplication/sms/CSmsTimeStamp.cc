/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/sms */

struct CDate {
    CDate();
    unsigned short year;
    unsigned char month;
    unsigned char day;
};

struct CTime {
    CTime();
    unsigned char hour;
    unsigned char minute;
    unsigned char second;
    int millisecond;
};

class CDateTime {
public:
    void set(unsigned short year, unsigned char month, unsigned char day, unsigned char hour, unsigned char minute,
             unsigned char second, int millisecond) __asm__("FUN_0832ace4");
    void split(CDate &date, CTime &time) const __asm__("FUN_0832af28");

private:
    int m_data[2];
};

inline int bothSet(int a, int b)
{
    return a & b;
}

int smsDecodeSemiOctet(unsigned char *value, const unsigned char *octet) __asm__("FUN_08f77810");
int smsEncodeSemiOctet(const unsigned char *value, unsigned char *octet) __asm__("FUN_08f777d0");

class CSmsTimeStamp {
public:
    unsigned decode(unsigned size, const unsigned char *data) __asm__("FUN_08f77858");
    unsigned encode(unsigned size, unsigned char *data) const __asm__("FUN_08f77930");

private:
    void *m_vtable;
    int m_valid;
    CDateTime m_time;
    unsigned char m_zone;
};

class CSmsValidity {
public:
    enum Format {
        None,
        Relative,
        Enhanced,
        Absolute,
    };

    unsigned decode(int format, unsigned size, const unsigned char *data) __asm__("FUN_08f77628");
    unsigned encode(unsigned size, unsigned char *data) const __asm__("FUN_08f77690");
    int relativePeriod(unsigned char &period) const __asm__("FUN_08f7772a");

private:
    void *m_vtable;
    int m_format;
    unsigned char m_period;
    CSmsTimeStamp m_time;
};

int smsEncodeSemiOctet(const unsigned char *value, unsigned char *octet)
{
    int valid = 1;
    unsigned char v = *value;
    if (v <= 100)
        *octet = v / 10 | (unsigned char)(v % 10) << 4;
    else
        valid = 0;
    return valid;
}

unsigned CSmsTimeStamp::decode(unsigned size, const unsigned char *data)
{
    unsigned used = 0;
    if (bothSet(data != 0, size > 6)) {
        unsigned char year, month, day, hour, minute, second;
        smsDecodeSemiOctet(&year, data);
        smsDecodeSemiOctet(&month, data + 1);
        smsDecodeSemiOctet(&day, data + 2);
        smsDecodeSemiOctet(&hour, data + 3);
        smsDecodeSemiOctet(&minute, data + 4);
        smsDecodeSemiOctet(&second, data + 5);
        used = 7;
        smsDecodeSemiOctet(&m_zone, data + 6);
        m_time.set(year + 2000, month, day, hour, minute, second, 0);
        m_valid = 1;
    }
    return used;
}

unsigned CSmsValidity::decode(int format, unsigned size, const unsigned char *data)
{
    unsigned used = 0;
    if (data) {
        switch (format) {
        case Relative:
            if (size) {
                m_period = *data;
                used = 1;
            }
            break;
        case Enhanced:
            used = 7;
            break;
        case Absolute:
            used = m_time.decode(size, data);
            break;
        }
        m_format = format;
    }
    return used;
}

unsigned CSmsValidity::encode(unsigned size, unsigned char *data) const
{
    unsigned used = 0;
    if (data) {
        switch (m_format) {
        case Relative:
            if (size) {
                *data = m_period;
                used = 1;
            }
            break;
        case Absolute:
            used = m_time.encode(size, data);
            break;
        }
    }
    return used;
}

int CSmsValidity::relativePeriod(unsigned char &period) const
{
    int found = 0;
    if (m_format == Relative) {
        period = m_period;
        found = 1;
    }
    return found;
}
