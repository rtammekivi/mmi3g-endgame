/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_096f8d7c[] __asm__("s_096f8d7c");

struct E08985a60 {
    E08985a60 &operator=(const E08985a60 &e) __asm__("FUN_09075934");
    char m_d[24];
};
void copy08985a60(E08985a60 *dst, const E08985a60 *src, int n) __asm__("FUN_08985a60");
void copy08985a60(E08985a60 *dst, const E08985a60 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file_096f8d7c);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
