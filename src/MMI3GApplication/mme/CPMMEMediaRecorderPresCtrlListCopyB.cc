/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile95e8844[] __asm__("s_095e8844");

struct T08778f94 {
    int m_raw[3];
};

void copy08778f94(T08778f94 *dst, const T08778f94 *src, int n) __asm__("FUN_08778f94");

void copy08778f94(T08778f94 *dst, const T08778f94 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile95e8844);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
