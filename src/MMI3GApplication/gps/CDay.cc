/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN6CMonthC1Eh=0x08e7c1f8 _ZN4CDayC1Ev=0x08e7c4c4 _ZN4CDayC2Etah=0x08e7c4e2 _ZN4CDayC1Etah=0x08e7c4fc */
class CMonth {
public:
    CMonth(unsigned char number);
    signed char getNumber() const { return m_number; }
    unsigned char toNumber() const { return m_number; }

private:
    signed char m_number;
};

class CDay {
public:
    CDay();
    CDay(unsigned short year, signed char month, unsigned char day);
    bool isValid() const __asm__("FUN_08e7c5ec");
    unsigned getDayAmount() const __asm__("FUN_08e7c560");

private:
    unsigned short m_year;
    signed char m_month;
    unsigned char m_day;
};

class CDayTime : public CDay {
public:
    bool isValid() const __asm__("FUN_08e7c3b8");

private:
    unsigned m_milliseconds;
};

extern const CMonth lastLeapMonth __asm__("d_09d117e2");
extern const unsigned short daysBeforeMonth[] __asm__("d_0986f5a8");

bool isLeapYear(unsigned short year) __asm__("FUN_08e7c474");
unsigned short getDaysBefore(unsigned short year, unsigned char month) __asm__("FUN_08e7c5a0");
signed char normalizeMonth(unsigned month) __asm__("FUN_08e7c208");

bool isLeapYear(unsigned short year)
{
    if (year & 3)
        return false;
    if (year % 100 != 0)
        return true;
    return year % 400 == 0;
}

CDay::CDay() : m_year(0), m_month(0), m_day(1)
{
}

CDay::CDay(unsigned short year, signed char month, unsigned char day) : m_year(year), m_month(month), m_day(day)
{
}

unsigned short getDaysBefore(unsigned short year, unsigned char month)
{
    if (month > lastLeapMonth.toNumber() && isLeapYear(year))
        return daysBeforeMonth[month] + 1;
    return daysBeforeMonth[month];
}

bool CDay::isValid() const
{
    return m_day != 0 && (unsigned)m_month < 12 && m_day <= getDayAmount();
}

bool CDayTime::isValid() const
{
    unsigned long long millisecondsOfDay = 24 * 60 * 60 * 1000;
    return CDay::isValid() && m_milliseconds < millisecondsOfDay;
}

signed char normalizeMonth(unsigned month)
{
    CMonth normalized(month % 12);
    return normalized.getNumber();
}
