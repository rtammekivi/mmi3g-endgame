/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */

struct SFlaggedValue {
    char flag;
    int value;
};

bool operator==(const SFlaggedValue &a, const SFlaggedValue &b) __asm__("FUN_089c1926");

bool operator==(const SFlaggedValue &a, const SFlaggedValue &b)
{
    if (&a == &b)
        return true;
    char flag = a.flag;
    char otherFlag = b.flag;
    if (otherFlag == flag && a.value == b.value)
        return true;
    return false;
}
