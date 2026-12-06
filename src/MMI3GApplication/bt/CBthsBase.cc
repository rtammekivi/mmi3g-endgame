/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileBthsBase[] __asm__("s_09952f74");

void copyArrayCBthsBase(int *dst, const int *src, int n) __asm__("FUN_08fbcfd4");

void copyArrayCBthsBase(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileBthsBase);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
