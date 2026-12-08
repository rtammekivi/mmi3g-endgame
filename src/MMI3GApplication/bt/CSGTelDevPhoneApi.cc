/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileTelDevPhoneApi[] __asm__("s_09534234");

void copyArray1(int *dst, const int *src, int n) __asm__("FUN_084b4300");

void copyArray2(int *dst, const int *src, int n) __asm__("FUN_084b5adc");

void copyArray3(int *dst, const int *src, int n) __asm__("FUN_084b9c70");

void copyArray1(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelDevPhoneApi);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copyArray2(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelDevPhoneApi);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copyArray3(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTelDevPhoneApi);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
