/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile960c74c[] __asm__("s_0960c74c");

struct T087b460c {
    T087b460c &operator=(const T087b460c &) __asm__("FUN_087b457c");
    char m_raw[20];
};

void copy087b460c(T087b460c *dst, const T087b460c *src, int n) __asm__("FUN_087b460c");

void copy087b460c(T087b460c *dst, const T087b460c *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile960c74c);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
