/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int FUN_08112958();
int FUN_081129a0();
int FUN_08112aae();

int TtsUtil_Wrap(int a, int b, int c, int d) __asm__("FUN_080db21c");

int TtsUtil_Wrap(int a, int b, int c, int d)
{
    return FUN_08112958(a, b, c, d);
}

int TtsUtil_Wrap2(int a, int b, int c, int d) __asm__("FUN_080db230");

int TtsUtil_Wrap2(int a, int b, int c, int d)
{
    return FUN_081129a0(a, b, c, d);
}

int TtsUtil_Wrap3(int a, int b, int c, int d) __asm__("FUN_080db244");

int TtsUtil_Wrap3(int a, int b, int c, int d)
{
    return FUN_08112aae(a, b, c, d);
}
