/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTrace.h"

extern const CNavTraceChannel maneuverTrace __asm__("d_09b0dae8");
extern const char s_noSymbol[] __asm__("s_094229ac");

class CManeuverSymbol {
public:
    int getMainSymbol(int angle) __asm__("FUN_08220374");

private:
    int m_kind;
    int m_reserved;
    int m_side;
    int m_strength;
    int m_road;
};

int CManeuverSymbol::getMainSymbol(int angle)
{
    int symbol;
    switch (m_kind) {
    case 9:
    case 10:
        symbol = 2;
        break;
    case 17:
        switch (m_side) {
        case 1:
            symbol = 5;
            break;
        case 2:
            symbol = 6;
            break;
        default:
            symbol = 0;
            break;
        }
        break;
    case 18:
        switch (m_side) {
        case 1:
            symbol = 7;
            break;
        case 2:
            symbol = 9;
            break;
        case 0:
        case 3:
            symbol = 8;
            break;
        default:
            symbol = 0;
            break;
        }
        break;
    case 5:
    case 6:
        switch (m_side) {
        case 1:
            switch (m_strength) {
            case 1:
                symbol = 11;
                break;
            case 2:
                symbol = 12;
                break;
            case 0:
            case 3:
                symbol = angle > 70 ? 10 : 11;
                break;
            case 4:
                symbol = 10;
                break;
            default:
                symbol = 0;
                break;
            }
            break;
        case 2:
            switch (m_strength) {
            case 1:
                symbol = 16;
                break;
            case 2:
                symbol = 17;
                break;
            case 0:
            case 3:
                symbol = angle > 70 ? 15 : 16;
                break;
            case 4:
                symbol = 15;
                break;
            default:
                symbol = 0;
                break;
            }
            break;
        case 0:
        case 3:
            symbol = 20;
            break;
        default:
            symbol = 0;
            break;
        }
        break;
    case 1:
    case 2:
        switch (m_side) {
        case 1:
            switch (m_strength) {
            case 1:
                symbol = 11;
                break;
            case 2:
                symbol = 12;
                break;
            default:
                symbol = 10;
                break;
            }
            break;
        case 2:
            switch (m_strength) {
            case 1:
                symbol = 16;
                break;
            case 2:
                symbol = 17;
                break;
            case 0:
            case 3:
            case 4:
                symbol = 15;
                break;
            default:
                symbol = 0;
                break;
            }
            break;
        case 0:
        case 3:
            symbol = 20;
            break;
        default:
            symbol = 0;
            break;
        }
        break;
    case 7:
        switch (m_side) {
        case 1:
            switch (m_road) {
            case 21:
                symbol = 52;
                break;
            case 22:
                symbol = 54;
                break;
            case 11:
            case 23:
            case 26:
                symbol = 50;
                break;
            case 24:
                symbol = 56;
                break;
            case 0:
            case 1:
            case 10:
            case 20:
                symbol = 13;
                break;
            default:
                symbol = 0;
                break;
            }
            break;
        case 2:
            switch (m_road) {
            case 21:
                symbol = 53;
                break;
            case 22:
                symbol = 55;
                break;
            case 11:
            case 23:
            case 26:
                symbol = 51;
                break;
            case 24:
                symbol = 57;
                break;
            case 0:
            case 1:
            case 10:
            case 20:
                symbol = 18;
                break;
            default:
                symbol = 0;
                break;
            }
            break;
        default:
            symbol = 0;
            break;
        }
        break;
    case 11:
        switch (m_side) {
        case 1:
            switch (m_road) {
            case 0:
            case 1:
            case 10:
            case 11:
            case 20:
            case 21:
            case 22:
            case 23:
                symbol = 14;
                break;
            case 24:
                symbol = 57;
                break;
            case 26:
                symbol = 51;
                break;
            default:
                symbol = 0;
                break;
            }
            break;
        case 2:
            switch (m_road) {
            case 0:
            case 1:
            case 10:
            case 11:
            case 20:
            case 21:
            case 22:
            case 23:
                symbol = 19;
                break;
            case 24:
                symbol = 56;
                break;
            case 26:
                symbol = 50;
                break;
            default:
                symbol = 0;
                break;
            }
            break;
        default:
            symbol = 0;
            break;
        }
        break;
    case 0:
    case 22:
        symbol = 20;
        break;
    case 23:
        symbol = 31;
        break;
    case 3:
    case 12:
    case 13:
    case 16:
        symbol = 1;
        break;
    case 20:
        symbol = 45;
        break;
    case 8:
    case 14:
        symbol = 3;
        break;
    case 21:
        symbol = 47;
        break;
    case 15:
        symbol = 4;
        break;
    case 24:
    case 25:
    case 27:
        symbol = 1;
        break;
    default:
        symbol = 0;
        break;
    }
    if (!symbol)
        navTrace(maneuverTrace, s_noSymbol, m_kind);
    return symbol;
}
