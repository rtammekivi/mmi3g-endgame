/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: __divdi3_i4=0x0804ab70 _ZN4CDayC1Etah=0x08e7c4e2 _ZN4CDayC2Etah=0x08e7c4e2 _ZN8CDayTimeC1Etahhhht=0x08e7c3fc memcpy=0x08049910 */
class CDay {
public:
    CDay(unsigned short year, signed char month, unsigned char day);
    unsigned short getDayNumber() const __asm__("FUN_08e7c630");
    void addDays(short days) __asm__("FUN_08e7c728");

protected:
    unsigned short m_year;
    signed char m_month;
    unsigned char m_day;
};

class CDayTime : public CDay {
public:
    CDayTime(unsigned short year, signed char month, unsigned char day, unsigned char hour, unsigned char minute,
             unsigned char second, unsigned short milliseconds);
    int isValid() const __asm__("FUN_08e7c3b8");
    void addMilliseconds(long long milliseconds) __asm__("FUN_08e7c33c");

private:
    int m_milliseconds;
};

unsigned short getDaysInYear(unsigned short year) __asm__("FUN_08e7c580");
CDay getDay(unsigned short year, unsigned short days) __asm__("FUN_08e7c660");
unsigned getMilliseconds(unsigned char hour, unsigned char minute, unsigned char second, unsigned short milliseconds) __asm__("FUN_08e7c30c");

void CDay::addDays(short days)
{
    int limit = 30000;
    short rest = days + getDayNumber();
    while (rest < 0) {
        limit--;
        m_year--;
        rest += getDaysInYear(m_year);
        if (limit <= 0)
            break;
    }
    *this = getDay(m_year, rest);
}

void CDayTime::addMilliseconds(long long milliseconds)
{
    short days = milliseconds / 86400000;
    int rest = milliseconds % 86400000;
    if (rest < 0) {
        rest += 86400000;
        days--;
    }
    addDays(days);
    m_milliseconds = rest;
}

CDayTime::CDayTime(unsigned short year, signed char month, unsigned char day, unsigned char hour, unsigned char minute,
                   unsigned char second, unsigned short milliseconds)
    : CDay(year, month, day), m_milliseconds(0)
{
    if (isValid())
        addMilliseconds(getMilliseconds(hour, minute, second, milliseconds));
}
