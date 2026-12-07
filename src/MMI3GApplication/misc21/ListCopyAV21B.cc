/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 _Z10hbListCopyI9I08437e80EvPT_PKS1_i=0x08437e80 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file08437e80[] __asm__("d_0951805c");
struct I08437e80 {
    char m[4];
};
template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file08437e80);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
template void hbListCopy<I08437e80>(I08437e80 *dst, const I08437e80 *src, int n);
