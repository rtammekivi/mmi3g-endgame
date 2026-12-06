/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile9627334[] __asm__("s_09627334");

struct T087d024c {
    T087d024c &operator=(const T087d024c &) __asm__("FUN_087d0220");
    char m_raw[20];
};

void copy087d024c(T087d024c *dst, const T087d024c *src, int n) __asm__("FUN_087d024c");

void copy087d024c(T087d024c *dst, const T087d024c *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile9627334);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
