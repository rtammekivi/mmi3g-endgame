#ifndef CHBDATEANDTIME_H
#define CHBDATEANDTIME_H

#pragma interface

class CHBDate {
public:
    CHBDate();
    CHBDate(unsigned short year, unsigned char month, unsigned char day);

    ~CHBDate() {}

    bool isValid() const __asm__("FUN_08c7cb88");

    unsigned short m_year;
    unsigned char m_month;
    unsigned char m_day;
};

class CHBTime {
public:
    CHBTime(unsigned char hours, unsigned char minutes, unsigned char seconds, unsigned microseconds);

    ~CHBTime() {}

    unsigned long long toMicroseconds(int zone) const __asm__("FUN_08c7c4d4");

    unsigned char m_hours;
    unsigned char m_minutes;
    unsigned char m_seconds;
    unsigned m_microseconds;
};

class CHBDateAndTime {
public:
    explicit CHBDateAndTime(unsigned long long unixMicroseconds);

    int compare(const CHBDateAndTime &other) const __asm__("FUN_08c7c47a");
    unsigned long long toUnixMicroseconds() const __asm__("FUN_08c7c634");
    void getTime(CHBTime &time, int zone) const __asm__("FUN_08c7c7c4");
    void getDate(CHBDate &date) const __asm__("FUN_08c7cb54");
    void set(const CHBDate &date, const CHBTime &time, int zone) __asm__("FUN_08c7c970");
    void set(unsigned short year, unsigned char month, unsigned char day, unsigned char hours, unsigned char minutes, unsigned char seconds, unsigned microseconds) __asm__("FUN_08c7c9d8");

private:
    unsigned long long m_microseconds;
};

#endif
