/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN13CHBBinaryDataC1EP15CHBBinaryBufferi=0x0832c6f0 _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV25CHBSqlSerializedRecordset=0x09488a10 _ZN25CHBSqlSerializedRecordsetC1ERKS_=0x08322710 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZNK25CHBSqlSerializedRecordset9valueTypeEi=0x08322302 _ZNK25CHBSqlSerializedRecordset6isNullEi=0x08322322 _ZNK25CHBSqlSerializedRecordset7toInt64Ei=0x08322418 _ZNK25CHBSqlSerializedRecordset8toStringEi=0x08322494 _ZNK25CHBSqlSerializedRecordset10columnNameEi=0x08322a80 _ZN25CHBSqlSerializedRecordset4nextEv=0x083228d4 _ZN10CHBSqlCellC1Ej=0x08322624 _ZN10CHBSqlCellD1Ev=0x08321fb8 memcpy=0x08049910 memset=0x0804b7cc _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN12CHBBinaryPtrD1Ev=0x083221e0 _ZN12CHBBinaryPtrC1EP15CHBBinaryBuffer=0x0832253c _ZN12CHBBinaryRefC1EP15CHBBinaryBuffer=0x08322db8 _ZN12CHBBinaryRefD1Ev=0x08322df4 _ZN13CHBBinaryDataC1Ev=0x0832c774 _ZN13CHBBinaryDataC1ERKS_=0x0832c758 _ZN13CHBBinaryDataD1Ev=0x0832ca78 _ZN7CHBListIiEC1Ei=0x08322794 _ZN7CHBListIiEC1ERKS0_=0x083226c4 _ZN7CHBListIiE6appendERKi=0x08323008 _ZN7CHBListIiE6resizeEiRKi=0x08322d28 _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListIjEC1Ei=0x08069378 _ZN7CHBListIjEC1ERKS0_=0x080bbb08 _ZN7CHBListIjEixEi=0x0806baf8 _ZN7CHBListIjE6appendERKj=0x0806bec8 _ZN7CHBListIjE6resizeEiRKj=0x0814b1e0 _ZN14CHBSqlJobQueryC1EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318be4 _ZN14CHBSqlJobQueryC2EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318c38 _ZTV14CHBSqlJobQuery=0x09487b74 __sdivsi3_i4=0x08048e3c memmove=0x0804929c __udivdi3_i4=0x0804c428 _ZN5CDateC1Ehhh=0x0832a8e2 _ZN5CDateC1Ethh=0x0832a8e2 _ZN5CTimeC1Ehhhj=0x0832a96c _ZN5CDateC1Ev=0x0832ab32 */
#include "CDateTime.h"

extern unsigned long long microsecondsPerDay __asm__("d_09a334e0");

int isLeapYear(unsigned short year) __asm__("FUN_0832ab54");
const unsigned short *monthStarts(unsigned short year) __asm__("FUN_0832aba8");
void splitTime(unsigned long long value, CTime &time) __asm__("FUN_0832a9c4");
void splitDays(unsigned days, CDate &date) __asm__("FUN_0832ae20");

unsigned long long CTime::value() const
{
    unsigned seconds = hour * 3600 + minute * 60 + second;
    return seconds * 1000000ULL + microsecond;
}

void CDateTime::setTime(const CTime &time)
{
    unsigned long long day = m_value / microsecondsPerDay * microsecondsPerDay;
    unsigned long long value = day;
    for (int pass = 0; pass < 1; pass++)
        value += time.value();
    m_value = value;
}

void splitTime(unsigned long long value, CTime &time)
{
    unsigned long long rest = value - value / 1000000 * 1000000;
    time.microsecond = rest;
    unsigned seconds = value / 1000000;
    time.hour = seconds / 3600;
    seconds %= 3600;
    time.minute = seconds / 60;
    time.second = seconds % 60;
}

void CDateTime::time(CTime &time) const
{
    splitTime(m_value - m_value / microsecondsPerDay * microsecondsPerDay, time);
}

CDate::CDate(unsigned short y, unsigned char m, unsigned char d) : year(y), month(m), day(d)
{
}

CDate::CDate() : year(2001), month(1), day(1)
{
}

int isLeapYear(unsigned short year)
{
    int isLeap = 0;
    if (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0))
        isLeap = 1;
    return isLeap;
}

unsigned CDate::days() const
{
    unsigned short years = year - 2001;
    unsigned days = years / 400u * 146097;
    years %= 400;
    days += years / 100u * 36524;
    years %= 100;
    days += years / 4 * 1461;
    years %= 4;
    days += years * 365;
    return monthStarts(year)[month - 1] + days + day - 1;
}

void CDateTime::set(const CDate &date, const CTime &time)
{
    for (int pass = 0; pass < 1; pass++)
        m_value = (unsigned long long)date.days() * microsecondsPerDay + time.value();
}

void CDateTime::set(unsigned short year, unsigned char month, unsigned char day, unsigned char hour,
                    unsigned char minute, unsigned char second, unsigned microsecond)
{
    CDate date(year, month, day);
    CTime time(hour, minute, second, microsecond);
    set(date, time);
}

void CDateTime::setDate(const CDate &date)
{
    const unsigned long long day = microsecondsPerDay;
    unsigned long long time = m_value - m_value / day * day;
    for (int pass = 0; pass < 1; pass++) {
        unsigned long long days = date.days();
        m_value = days * day + time;
    }
}

void splitDays(unsigned days, CDate &date)
{
    unsigned years = days / 146097 * 400 + 2001;
    days %= 146097;
    years += days / 36524 * 100;
    days %= 36524;
    years += days / 1461 * 4;
    days %= 1461;
    unsigned count = days / 365;
    if (count == 4)
        count = 3;
    date.year = years + count;
    days -= count * 365;
    const unsigned short *starts = monthStarts(date.year);
    date.month = 1;
    while (days >= starts[date.month])
        date.month++;
    date.day = days - starts[date.month - 1] + 1;
}

void CDateTime::split(CDate &date, CTime &time) const
{
    splitDays(m_value / microsecondsPerDay, date);
    splitTime(m_value - m_value / microsecondsPerDay * microsecondsPerDay, time);
}

void CDateTime::date(CDate &date) const
{
    splitDays(m_value / microsecondsPerDay, date);
}
