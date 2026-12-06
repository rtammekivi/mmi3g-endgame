/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile94f8338[] __asm__("s_094f8338");

struct T083d1ec4 {
    T083d1ec4 &operator=(const T083d1ec4 &) __asm__("FUN_083d1a3c");
    char m_raw[24];
};

void copy083d1ec4(T083d1ec4 *dst, const T083d1ec4 *src, int n) __asm__("FUN_083d1ec4");

void copy083d1ec4(T083d1ec4 *dst, const T083d1ec4 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile94f8338);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
