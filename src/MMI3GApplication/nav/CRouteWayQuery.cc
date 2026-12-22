/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CWayPosition.h"

extern bool keepsStartPosition __asm__("d_09874977");
extern bool usesTripWays __asm__("d_09874975");

int getWayState(int way) __asm__("FUN_082099c4");

bool isTripWay(int way, const unsigned int *mode) __asm__("FUN_0822b260");
void selectPosition(const unsigned int *kind, const unsigned int *mode, const CWayPoint *start, const CWayPoint *end,
                    CWayPoint *result) __asm__("FUN_0822b2a0");

bool isTripWay(int way, const unsigned int *mode)
{
    bool isTrip = true;
    if (!getWayState(way)) {
        switch (*mode) {
        case 2:
        case 3:
            isTrip = usesTripWays == 0;
            break;
        default:
            isTrip = false;
            break;
        }
    }
    return isTrip;
}

void selectPosition(const unsigned int *kind, const unsigned int *mode, const CWayPoint *start, const CWayPoint *end,
                    CWayPoint *result)
{
    switch (*mode) {
    case 1:
    case 2:
        *result = *end;
        break;
    default:
        switch (*kind) {
        case 1:
        case 2:
        case 3:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            *result = *end;
            break;
        case 4:
            if (keepsStartPosition)
                *result = *start;
            else
                *result = *end;
            break;
        }
        break;
    }
}
