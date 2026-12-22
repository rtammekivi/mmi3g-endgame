/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 */
#include "CEngineeringAccessPresCtrlSystem.h"

void convertSystemState(CEngineeringAccessPresCtrlSystem *self, const int &value, int &result) __asm__("FUN_089430fc");
void convertVariant(CEngineeringAccessPresCtrlSystem *self, const int &value, int &result) __asm__("FUN_08943158");
void uptimeToHours(CEngineeringAccessPresCtrlSystem *self, const unsigned &value, int &result) __asm__("FUN_08943318");
void uptimeToMinutes(CEngineeringAccessPresCtrlSystem *self, const unsigned &value, int &result) __asm__("FUN_08943344");

void convertSystemState(CEngineeringAccessPresCtrlSystem *self, const int &value, int &result)
{
    switch (value) {
    case 1:
        result = 0;
        break;
    case 2:
        result = 1;
        break;
    case 3:
        result = 2;
        break;
    case 4:
        result = 3;
        break;
    case 5:
        result = 4;
        break;
    case 6:
        result = 5;
        break;
    case 7:
        result = 6;
        break;
    case 8:
        result = 7;
        break;
    default:
        result = 0;
        break;
    }
}

void convertVariant(CEngineeringAccessPresCtrlSystem *self, const int &value, int &result)
{
    switch (value) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    default:
        result = 0;
        break;
    }
}

void uptimeToHours(CEngineeringAccessPresCtrlSystem *self, const unsigned &value, int &result)
{
    result = value / 3600000;
    if (result > 99)
        result = 99;
}

void uptimeToMinutes(CEngineeringAccessPresCtrlSystem *self, const unsigned &value, int &result)
{
    result = value % 3600000 / 60000;
}
