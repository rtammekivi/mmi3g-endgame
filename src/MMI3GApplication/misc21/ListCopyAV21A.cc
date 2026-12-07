/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 _Z10hbListCopyI9I0842a4acEvPT_PKS1_i=0x0842a4ac */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file0842a4ac[] __asm__("d_09511540");
struct I0842a4ac {
    char m[2];
};
template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file0842a4ac);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
template void hbListCopy<I0842a4ac>(I0842a4ac *dst, const I0842a4ac *src, int n);
