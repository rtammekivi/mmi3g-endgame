/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
/* asmtree-syms: */
#include "IASWDLDeviceInfo.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_trace __asm__("d_09ce5204");
extern const char s_add[] __asm__("s_095c6fb0");

static inline int isEither(int amount, int added, int value)
{
    return amount == value || added == value;
}

static inline int isPair(int amount, int added, int first, int second)
{
    return amount == first && added == second;
}

static inline int isOther(int amount, int added, int value)
{
    return amount != value && added == value;
}

int IASWDLDeviceInfo::deviceIndex(int address)
{
    if (address == 255)
        return 0;
    if (address & 1)
        return 15;
    if (address == 2)
        return 2;
    if (address == 4)
        return 7;
    if (address == 6)
        return 8;
    if (address == 8)
        return 5;
    if (address == 10)
        return 15;
    if (address == 144)
        return 1;
    if (address == 146)
        return 3;
    if (address == 148)
        return 4;
    if (address == 150)
        return 14;
    if (address == 152)
        return 6;
    if (address == 154)
        return 9;
    if (address == 156)
        return 10;
    if (address == 158)
        return 11;
    if (address == 160)
        return 12;
    if (address == 162)
        return 13;
    return 15;
}

int IASWDLDeviceInfo::addUpdateAmount(int amount, int added)
{
    CHBTrace trace(&s_trace);
    int result = 255;
    if (amount == added)
        result = added;
    else if (isPair(amount, added, 0, 1) || isPair(amount, added, 1, 0))
        result = 4;
    else if (isEither(amount, added, 6) || isEither(amount, added, 7) || isEither(amount, added, 8)
             || isEither(amount, added, 9) || isEither(amount, added, 10) || isEither(amount, added, 11)
             || isEither(amount, added, 12))
        result = 6;
    else if (isEither(amount, added, 5))
        result = 5;
    else if (isEither(amount, added, 2))
        result = 2;
    else if (isEither(amount, added, 3))
        result = 3;
    else if (isEither(amount, added, 4))
        result = 4;
    else if ((amount == 255) & (added != 255))
        result = added;
    else if (isOther(amount, added, 255))
        result = amount;
    trace.info(s_add, amount, added, result);
    return result;
}
