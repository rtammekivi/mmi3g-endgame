#include "CIOSObject.h"

int iosObjectMode(CIOSObject *o) __asm__("FUN_08043568");
int iosObjectReconstruct(CIOSObject *o, const CValue &v) __asm__("FUN_0804357a");

int iosObjectMode(CIOSObject *o)
{
    return o->mMode;
}

int iosObjectReconstruct(CIOSObject *o, const CValue &v)
{
    return 1;
}
