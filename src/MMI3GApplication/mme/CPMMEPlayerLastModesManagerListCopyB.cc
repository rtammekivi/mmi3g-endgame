/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile960c74c[] __asm__("s_0960c74c");

struct T087b3df8 {
    int m_raw[3];
};

void copy087b3df8(T087b3df8 *dst, const T087b3df8 *src, int n) __asm__("FUN_087b3df8");

void copy087b3df8(T087b3df8 *dst, const T087b3df8 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile960c74c);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
