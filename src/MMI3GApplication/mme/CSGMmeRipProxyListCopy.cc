/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile951c8c0[] __asm__("s_0951c8c0");

struct P8 {
    int m_raw[2];
};

struct T0845ca90Tail {
    T0845ca90Tail &operator=(const T0845ca90Tail &) __asm__("FUN_0845c9fc");
    char m_raw[28];
};

struct T0845ca90 {
    P8 m_head;
    T0845ca90Tail m_tail;
};

void copy0845ca90(T0845ca90 *dst, const T0845ca90 *src, int n) __asm__("FUN_0845ca90");

void copy0845ca90(T0845ca90 *dst, const T0845ca90 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile951c8c0);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
