/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile962ac64[] __asm__("s_0962ac64");

struct T087d81b8 {
    T087d81b8 &operator=(const T087d81b8 &) __asm__("FUN_087d7f50");
    char m_raw[20];
};

void copy087d81b8(T087d81b8 *dst, const T087d81b8 *src, int n) __asm__("FUN_087d81b8");

void copy087d81b8(T087d81b8 *dst, const T087d81b8 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile962ac64);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
