/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZZ10squareRootRK12CGFixedValueE4root=0x09d8372c _ZGVZ10squareRootRK12CGFixedValueE4root=0x09d83724 */
#include "CGPathStepperLinear.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sCHBFix16Cpp[] __asm__("s_099f0624");

CGFixedValue CGFixedValue::operator-(const CGFixedValue &other) const
{
    return *this + -other;
}

CGFixedValue squareRoot(const CGFixedValue &value) __asm__("FUN_0924513c");

CGFixedValue squareRoot(const CGFixedValue &value)
{
    CGFixedValue result(1);
    CGFixedValue precision = CGFixedValue::raw(1);
    CGFixedValue low(0.0f);
    CGFixedValue high(181);
    CGFixedValue difference = high - low;
    static CGFixedValue root(181.0f);
    if (!(value >= CGFixedValue(0)))
        hbAssertFailed(291, sCHBFix16Cpp);
    while (low < high) {
        result = (low + high) / CGFixedValue(2);
        if (result > root)
            result = root;
        difference = result * result;
        if (difference > value)
            high = result;
        else if (value > difference)
            low = result;
        else
            low = high;
        difference = high - low;
        if (precision >= difference)
            low = high;
    }
    return result;
}
