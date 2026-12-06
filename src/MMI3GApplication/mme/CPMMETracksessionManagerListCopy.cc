/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile960aaa8[] __asm__("s_0960aaa8");

struct T087b0660 {
    T087b0660 &operator=(const T087b0660 &) __asm__("FUN_087b04bc");
    char m_raw[16];
};

void copy087b0660(T087b0660 *dst, const T087b0660 *src, int n) __asm__("FUN_087b0660");

void copy087b0660(T087b0660 *dst, const T087b0660 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile960aaa8);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
