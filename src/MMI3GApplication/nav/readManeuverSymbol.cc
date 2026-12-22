/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-regmove */
#include "CManeuverInfo.h"

struct SManeuverSymbol {
    enum { eMaximumDistance = 85 };

    int m_length;
    char m_number;
    int m_distance;
    int m_12[64];
};

class CManeuverSymbolReader : public SManeuverReference {
public:
    CSignTexts m_sign;
    short m_hasSign;
};

void *hbMemset(void *data, int value, unsigned size) __asm__("FUN_0804b7cc");
void readSymbol(short type, int direction, int mode, int distance, const CSignTexts *sign, int hasSign,
                SManeuverSymbol *symbol) __asm__("FUN_082890a4");

void readManeuverSymbol(int, const CManeuverSymbolReader *maneuver, SManeuverSymbol *symbol) __asm__("FUN_08205398");

void readManeuverSymbol(int, const CManeuverSymbolReader *maneuver, SManeuverSymbol *symbol)
{
    hbMemset(symbol, 0, sizeof(SManeuverSymbol));
    readSymbol(maneuver->m_28, maneuver->m_direction, 0, maneuver->m_distance, &maneuver->m_sign,
               maneuver->m_hasSign, symbol);
    symbol->m_number = maneuver->m_number;
    if (symbol->m_distance > SManeuverSymbol::eMaximumDistance)
        symbol->m_distance = SManeuverSymbol::eMaximumDistance;
    if (symbol->m_length > 0 && symbol->m_length < symbol->m_distance)
        symbol->m_distance = symbol->m_length;
}
