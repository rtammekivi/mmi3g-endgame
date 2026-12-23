/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CRBDiagBlockC2EPKciS1_=0x093ac814 _ZN16CRBDiagCalculateC1EiiiisPKcS1_=0x093abe2c _ZN16CRBDiagCalculateC1EisPKcS1_=0x093abdbc _ZTV16CRBDiagCalculate=0x09a25070 */
#include "CRBDiagCalculate.h"

int currentTime(int *time) __asm__("FUN_0804ba6c");
void setRandomSeed(int seed) __asm__("FUN_0804b8e4");

extern const char textCalculate[] __asm__("s_09a250b4");

CRBDiagCalculate::CRBDiagCalculate(int value, short function, const char *name, const char *processor)
    : CRBDiagBlock(name ? name : textCalculate, 26, processor)
    , m_value(value)
    , m_result(0)
    , m_48(0)
    , m_first(value)
    , m_second(value)
    , m_third(value)
    , m_fourth(value)
    , m_function(function)
{
    setRandomSeed(currentTime(0));
}

CRBDiagCalculate::CRBDiagCalculate(int value, int second, int third, int fourth, short function, const char *name, const char *processor)
    : CRBDiagBlock(name, 26, processor)
    , m_value(value)
    , m_result(0)
    , m_48(0)
    , m_first(value)
    , m_second(second)
    , m_third(third)
    , m_fourth(fourth)
    , m_function(function)
{
    setRandomSeed(currentTime(0));
}
