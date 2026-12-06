/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile95fff20[] __asm__("s_095fff20");

struct T0879dab8 {
    T0879dab8 &operator=(const T0879dab8 &) __asm__("FUN_0879da68");
    char m_raw[32];
};

void copy0879dab8(T0879dab8 *dst, const T0879dab8 *src, int n) __asm__("FUN_0879dab8");

void copy0879dab8(T0879dab8 *dst, const T0879dab8 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile95fff20);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
