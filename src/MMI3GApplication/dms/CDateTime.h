#ifndef CDATETIME_H
#define CDATETIME_H

#pragma interface

class CHBDmsInputStream;
class CHBDmsOutputStream;

struct CDate {
    CDate();
    ~CDate() {}
    CDate(unsigned short year, unsigned char month, unsigned char day);
    unsigned days() const __asm__("FUN_0832abd0");

    unsigned short year;
    unsigned char month;
    unsigned char day;
};

struct CTime {
    CTime();
    ~CTime() {}
    CTime(unsigned char hour, unsigned char minute, unsigned char second, unsigned microsecond);
    unsigned long long value() const __asm__("FUN_0832a848");

    unsigned char hour;
    unsigned char minute;
    unsigned char second;
    unsigned microsecond;
};

class CDateTime {
public:
    CDateTime();
    CDateTime(unsigned long long value);
    ~CDateTime();
    unsigned long long value() const __asm__("FUN_0832a8d0");
    void set(const CDate &date, const CTime &time) __asm__("FUN_0832ac84");
    void set(unsigned short year, unsigned char month, unsigned char day, unsigned char hour, unsigned char minute,
             unsigned char second, unsigned microsecond) __asm__("FUN_0832ace4");
    void setDate(const CDate &date) __asm__("FUN_0832ad54");
    void setTime(const CTime &time) __asm__("FUN_0832a8fc");
    void split(CDate &date, CTime &time) const __asm__("FUN_0832af28");
    void date(CDate &date) const __asm__("FUN_0832afb8");
    void time(CTime &time) const __asm__("FUN_0832aa88");
    int write(CHBDmsOutputStream &stream) const __asm__("FUN_0832ab16");
    int read(CHBDmsInputStream &stream) __asm__("FUN_0832aafc");

private:
    unsigned long long m_value;
};

#endif
