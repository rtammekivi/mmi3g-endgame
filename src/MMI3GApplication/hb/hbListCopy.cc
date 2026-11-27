/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Z10hbListCopyIyEvPT_PKS0_i=0x080aff20 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFileHydraServer[] __asm__("s_093dbdb0");

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileHydraServer);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<unsigned long long>(unsigned long long *dst, const unsigned long long *src, int n);
