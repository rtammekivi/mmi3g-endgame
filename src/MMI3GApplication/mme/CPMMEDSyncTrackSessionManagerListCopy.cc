/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile962704c[] __asm__("s_0962704c");

struct T087cf734 {
    T087cf734 &operator=(const T087cf734 &) __asm__("FUN_087cf668");
    char m_raw[20];
};

void copy087cf734(T087cf734 *dst, const T087cf734 *src, int n) __asm__("FUN_087cf734");

void copy087cf734(T087cf734 *dst, const T087cf734 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile962704c);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
