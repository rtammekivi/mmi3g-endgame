/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CRBDiagBlockC2EPKciS1_=0x093ac814 _ZN16CRBDiagCalculateC1EiiiisPKcS1_=0x093abe2c _ZN16CRBDiagCalculateC1EisPKcS1_=0x093abdbc _ZTV16CRBDiagCalculate=0x09a25070 */
#include "CRBDiagCalculate.h"

int currentTime(int *time) __asm__("FUN_0804ba6c");
void setRandomSeed(int seed) __asm__("FUN_0804b8e4");

extern const char textCalculate[] __asm__("s_09a250b4");

CRBDiagCalculate::CRBDiagCalculate(int value, short width, const char *name, const char *processor)
    : CRBDiagBlock(name ? name : textCalculate, 26, processor)
    , m_value(value)
    , m_second(0)
    , m_hasSecond(0)
    , m_fromLow(value)
    , m_fromHigh(value)
    , m_toLow(value)
    , m_toHigh(value)
    , m_width(width)
{
    setRandomSeed(currentTime(0));
}

CRBDiagCalculate::CRBDiagCalculate(int value, int second, int third, int fourth, short width, const char *name, const char *processor)
    : CRBDiagBlock(name, 26, processor)
    , m_value(value)
    , m_second(0)
    , m_hasSecond(0)
    , m_fromLow(value)
    , m_fromHigh(second)
    , m_toLow(third)
    , m_toHigh(fourth)
    , m_width(width)
{
    setRandomSeed(currentTime(0));
}
