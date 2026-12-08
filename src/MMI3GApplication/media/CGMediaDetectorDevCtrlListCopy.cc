/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile94f7f10[] __asm__("s_094f7f10");

struct T083d0f38 {
    T083d0f38 &operator=(const T083d0f38 &) __asm__("FUN_083d0efc");
    char m_raw[12];
};

void copy083d0f38(T083d0f38 *dst, const T083d0f38 *src, int n) __asm__("FUN_083d0f38");

void copy083d0f38(T083d0f38 *dst, const T083d0f38 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile94f7f10);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct T083d134c {
    T083d134c &operator=(const T083d134c &) __asm__("FUN_0846791c");
    char m_raw[20];
};

void copy083d134c(T083d134c *dst, const T083d134c *src, int n) __asm__("FUN_083d134c");

void copy083d134c(T083d134c *dst, const T083d134c *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile94f7f10);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
