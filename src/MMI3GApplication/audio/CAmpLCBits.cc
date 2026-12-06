/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CAmpBits {
public:
    bool test(int index) const __asm__("FUN_0809b520");
    void set(int index) __asm__("FUN_0809b566");
};

class CAmpLC {
public:
    int markFirst0() __asm__("FUN_08370db8");
    int markFirst1() __asm__("FUN_083710cc");
    int markFirst2() __asm__("FUN_08371848");
    int markFirst3() __asm__("FUN_08373f3c");
    int markBoth0() __asm__("FUN_08370740");
    int markBoth1() __asm__("FUN_08370a98");
    int markBoth2() __asm__("FUN_08371530");
    int markBoth3() __asm__("FUN_08372f68");

private:
    CAmpBits *bits() { return (CAmpBits *)((char *)this + 0x184); }
};

int CAmpLC::markFirst0()
{
    int changed = 0;
    if (!bits()->test(0)) {
        bits()->set(0);
        changed = 1;
    }
    return changed;
}

int CAmpLC::markFirst1()
{
    int changed = 0;
    if (!bits()->test(0)) {
        bits()->set(0);
        changed = 1;
    }
    return changed;
}

int CAmpLC::markFirst2()
{
    int changed = 0;
    if (!bits()->test(0)) {
        bits()->set(0);
        changed = 1;
    }
    return changed;
}

int CAmpLC::markFirst3()
{
    int changed = 0;
    if (!bits()->test(0)) {
        bits()->set(0);
        changed = 1;
    }
    return changed;
}

int CAmpLC::markBoth0()
{
    if (!bits()->test(0))
        bits()->set(0);
    if (!bits()->test(1))
        bits()->set(1);
    return 1;
}

int CAmpLC::markBoth1()
{
    if (!bits()->test(0))
        bits()->set(0);
    if (!bits()->test(1))
        bits()->set(1);
    return 1;
}

int CAmpLC::markBoth2()
{
    if (!bits()->test(0))
        bits()->set(0);
    if (!bits()->test(1))
        bits()->set(1);
    return 1;
}

int CAmpLC::markBoth3()
{
    if (!bits()->test(0))
        bits()->set(0);
    if (!bits()->test(1))
        bits()->set(1);
    return 1;
}
