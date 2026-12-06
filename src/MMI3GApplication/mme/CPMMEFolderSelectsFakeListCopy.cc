/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile962b284[] __asm__("s_0962b284");

struct T087d95c8 {
    T087d95c8 &operator=(const T087d95c8 &) __asm__("FUN_087d9538");
    char m_raw[20];
};

void copy087d95c8(T087d95c8 *dst, const T087d95c8 *src, int n) __asm__("FUN_087d95c8");

void copy087d95c8(T087d95c8 *dst, const T087d95c8 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile962b284);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
