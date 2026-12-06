/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile9624804[] __asm__("s_09624804");

struct T087cb748 {
    T087cb748 &operator=(const T087cb748 &) __asm__("FUN_087cb70c");
    char m_raw[12];
};

void copy087cb748(T087cb748 *dst, const T087cb748 *src, int n) __asm__("FUN_087cb748");

void copy087cb748(T087cb748 *dst, const T087cb748 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile9624804);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
