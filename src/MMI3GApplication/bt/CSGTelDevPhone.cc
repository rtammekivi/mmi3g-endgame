/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileTelDevPhone[] __asm__("s_0952ea64");

void copyArray1(int *dst, const int *src, int n) __asm__("FUN_084ab8bc");

void copyArray2(int *dst, const int *src, int n) __asm__("FUN_084ab998");

void copyArray3(int *dst, const int *src, int n) __asm__("FUN_084aba74");

void copyArray4(int *dst, const int *src, int n) __asm__("FUN_084abb50");

void copyArray5(int *dst, const int *src, int n) __asm__("FUN_084abc2c");

void copyArray6(int *dst, const int *src, int n) __asm__("FUN_084ac0a4");

void copyArray1(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelDevPhone);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copyArray2(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelDevPhone);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copyArray3(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelDevPhone);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copyArray4(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelDevPhone);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copyArray5(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelDevPhone);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copyArray6(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelDevPhone);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
