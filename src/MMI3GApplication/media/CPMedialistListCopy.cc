/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile95e6798[] __asm__("s_095e6798");

struct T0876f5a8 {
    T0876f5a8 &operator=(const T0876f5a8 &) __asm__("FUN_0918c490");
    char m_raw[56];
};

void copy0876f5a8(T0876f5a8 *dst, const T0876f5a8 *src, int n) __asm__("FUN_0876f5a8");

void copy0876f5a8(T0876f5a8 *dst, const T0876f5a8 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile95e6798);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct T0876f9ec {
    T0876f9ec &operator=(const T0876f9ec &) __asm__("FUN_0918c662");
    char m_raw[20];
};

void copy0876f9ec(T0876f9ec *dst, const T0876f9ec *src, int n) __asm__("FUN_0876f9ec");

void copy0876f9ec(T0876f9ec *dst, const T0876f9ec *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile95e6798);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct T0876fbf4 {
    T0876fbf4 &operator=(const T0876fbf4 &) __asm__("FUN_0918c5b8");
    char m_raw[28];
};

void copy0876fbf4(T0876fbf4 *dst, const T0876fbf4 *src, int n) __asm__("FUN_0876fbf4");

void copy0876fbf4(T0876fbf4 *dst, const T0876fbf4 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile95e6798);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct T08771ba4 {
    T08771ba4 &operator=(const T08771ba4 &) __asm__("FUN_08771b14");
    char m_raw[20];
};

void copy08771ba4(T08771ba4 *dst, const T08771ba4 *src, int n) __asm__("FUN_08771ba4");

void copy08771ba4(T08771ba4 *dst, const T08771ba4 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile95e6798);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
