/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 _ZN9CDateTimeC1Etihhhht=0x08e7c3fc _ZN9CDateTimeD1Ev=0x08e7c516 */
#include "CRGRouteList.h"

struct SRouteDate {
    signed char m_tenths;
    unsigned char m_second;
    unsigned char m_minute;
    unsigned char m_hour;
    unsigned char m_day;
    unsigned char m_month;
    signed char m_year;
    int m_8[2];
};

class CDateTime {
public:
    CDateTime(unsigned short year, int month, unsigned char day, unsigned char hour, unsigned char minute, unsigned char second, unsigned short milliseconds);
    ~CDateTime();

    char m_0[8];
};

int monthOf(unsigned char number) __asm__("FUN_08e7c240");
void readRouteDate(CRGRouteList *list, int index, SRouteDate *date) __asm__("FUN_08297610");
int readRouteId(CRGRouteList *list, int index) __asm__("FUN_08297668");
void readRouteTimes(CRGRouteList *list) __asm__("FUN_08297750");

void readRouteTimes(CRGRouteList *list)
{
    if (!list->m_ids.m_0[2]) {
        SRouteDate date;
        readRouteDate(list, 0, &date);
        (CDateTime &)list->m_ids = CDateTime(date.m_year + 1980, monthOf(date.m_month), date.m_day, date.m_hour, date.m_minute, date.m_second, date.m_tenths * 10);
        list->m_ids.m_0[3] = readRouteId(list, 0);
        list->m_ids.m_0[2] = 1;
    }
}
