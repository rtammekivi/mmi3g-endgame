/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

#include "CRGXacMap.h"

int xacFirstAttribute(unsigned segment, unsigned direction) __asm__("FUN_082731a4");
int xacSecondAttribute(unsigned segment, unsigned direction) __asm__("FUN_082731d4");
int xacThirdAttribute(unsigned segment, unsigned direction) __asm__("FUN_082700f0");
int xacFourthAttribute(unsigned segment, unsigned direction) __asm__("FUN_08270110");

int CRGXacMap::lacksFirstAttribute(unsigned segment)
{
    return !xacFirstAttribute(segment & 0xffff7ffe, segment & 1);
}

int CRGXacMap::lacksSecondAttribute(unsigned segment)
{
    return !xacSecondAttribute(segment & 0xffff7ffe, segment & 1);
}

int CRGXacMap::lacksThirdAttribute(unsigned segment)
{
    return !xacThirdAttribute(segment & 0xffff7ffe, segment & 1);
}

int CRGXacMap::lacksFourthAttribute(unsigned segment)
{
    return !xacFourthAttribute(segment & 0xffff7ffe, segment & 1);
}
