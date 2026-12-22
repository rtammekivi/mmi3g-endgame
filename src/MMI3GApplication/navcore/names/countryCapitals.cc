/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memset=0x0804b7cc */
#include "../kdv/kdvData.h"

enum { CAPITAL_COUNT = 113, REGION_COUNT = 18 };

struct SCapitalRecord {
    unsigned char m_country;
    const char *m_name;
    int m_x;
    int m_y;
};

struct SCapital {
    unsigned short m_country;
    short m_number;
    const char *m_name;
    SKdvPoint m_position;
};

extern const SCapitalRecord s_capitals[] __asm__("d_098a27e4");
extern const char s_unnamed[] __asm__("d_098a27e0");
extern unsigned char s_regionCountries[] __asm__("d_09a5bfd8");

extern "C" void *memset(void *to, int value, unsigned size);

void setPoint(SKdvPoint *point, int x, int y) __asm__("FUN_0827c3b8");
int findCapital(unsigned country) __asm__("FUN_08edb290");
int readCapital(SCapital *capital, unsigned index) __asm__("FUN_08edb2bc");
int readRegionCapital(SCapital *capital, unsigned region) __asm__("FUN_08edb3b4");

int findCapital(unsigned country)
{
    for (unsigned i = 0; i < CAPITAL_COUNT; i++)
        if (country == s_capitals[i].m_country)
            return i;
    return -1;
}

int readCapital(SCapital *capital, unsigned index)
{
    if (index >= CAPITAL_COUNT)
        return -1;
    memset(capital, 0, sizeof *capital);
    const SCapitalRecord *record = &s_capitals[index];
    capital->m_name = record->m_name ? record->m_name : s_unnamed;
    int x = record->m_x;
    int y = record->m_y;
    capital->m_country = record->m_country;
    setPoint(&capital->m_position, x, y);
    capital->m_number = index + 1;
    return 0;
}

int readRegionCapital(SCapital *capital, unsigned region)
{
    if (region >= REGION_COUNT)
        return -1;
    int index = findCapital(s_regionCountries[region]);
    if (index < 0)
        return index;
    if (readCapital(capital, index) < 0)
        return -1;
    capital->m_number = region + 1;
    return 0;
}
