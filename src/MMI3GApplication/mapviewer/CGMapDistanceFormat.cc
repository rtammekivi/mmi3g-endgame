/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 __sdivsi3_i4=0x08048e3c */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CHBString.h"

struct CGMapDistanceRange {
    enum { Unlimited = 0x7fffffff };

    int m_limit;
    int m_rounding;
    int m_divisor;
    int m_hasTenths;
    int m_unit;
};

struct CGMapDistanceUnit {
    int m_unit;
    CHBString m_text;
};

extern const CGMapDistanceRange yardRanges[] __asm__("d_09d0cef4");
extern const CGMapDistanceRange footRanges[] __asm__("d_09d0ce90");
extern const CGMapDistanceRange metricRanges[] __asm__("d_09d0cf6c");
extern const CGMapDistanceUnit distanceUnits[] __asm__("d_09d0ce60");
extern const char emptyText[] __asm__("s_0983272c");
extern const char commaFormat[] __asm__("s_09832730");
extern const char pointFormat[] __asm__("s_09832738");
extern const char numberFormat[] __asm__("s_09832740");

class CGMapDistanceFormat {
public:
    enum { Metric, Yards, Feet };
    enum { NumberOfUnits = 6 };

    static void format(int distance, CHBString &text, int system, int &unit, int language) __asm__("FUN_08d20f00");
    static void format(int distance, CHBString &text, CHBString &unitText, int system, int language) __asm__("FUN_08d210f8");
    static void format(int distance, CHBString &text, int system, int language) __asm__("FUN_08d21174");
};

inline int isMetric(int system) { return system == CGMapDistanceFormat::Metric; }

inline int isSwiss(int language) { return language == 2; }

void CGMapDistanceFormat::format(int distance, CHBString &text, int system, int &unit, int language)
{
    const CGMapDistanceRange *range = 0;
    unit = 0;
    text = CHBString(emptyText);
    const CGMapDistanceRange *ranges;
    switch (system) {
    case Yards:
        distance = int(distance * 1.09361);
        ranges = yardRanges;
        break;
    case Feet:
        distance = int(distance * 3.28084);
        ranges = footRanges;
        break;
    default:
        ranges = metricRanges;
        break;
    }
    distance = distance >= 0 ? distance : 0;
    range = ranges;
    while (ranges->m_limit <= distance && ranges->m_limit != CGMapDistanceRange::Unlimited)
        range = ranges++;
    if (range && range->m_rounding) {
        if (range->m_hasTenths && range->m_divisor) {
            int tenths = distance % range->m_divisor;
            int tenth = range->m_divisor / 10;
            int whole = distance / range->m_divisor;
            tenths = (tenths + tenth / 2) / tenth;
            if (tenths == 10) {
                whole++;
                tenths = 0;
            }
            if ((isMetric(system) | isSwiss(language)) && language != 1)
                text.format(commaFormat, whole, tenths);
            else
                text.format(pointFormat, whole, tenths);
        } else {
            distance = range->m_rounding * ((distance + range->m_rounding / 2) / range->m_rounding);
            if (distance >= range->m_divisor && range->m_divisor)
                distance = (distance + range->m_divisor / 2) / range->m_divisor;
            text.format(numberFormat, distance);
        }
        unit = range->m_unit;
    }
}

void CGMapDistanceFormat::format(int distance, CHBString &text, CHBString &unitText, int system, int language)
{
    int unit;
    format(distance, text, system, unit, language);
    for (int i = NumberOfUnits - 1; i >= 0; i--) {
        if (distanceUnits[i].m_unit == unit) {
            unitText = distanceUnits[i].m_text;
            break;
        }
    }
}

void CGMapDistanceFormat::format(int distance, CHBString &text, int system, int language)
{
    int unit;
    format(distance, text, system, unit, language);
    for (int i = NumberOfUnits - 1; i >= 0; i--) {
        if (distanceUnits[i].m_unit == unit) {
            CHBString combined(text);
            combined += distanceUnits[i].m_text;
            text = combined;
            break;
        }
    }
}
