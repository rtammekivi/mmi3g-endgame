/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile958e188[] __asm__("s_0958e188");

struct T085d5f80 {
    T085d5f80 &operator=(const T085d5f80 &) __asm__("FUN_085d4408");
    char m_raw[44];
};

void copy085d5f80(T085d5f80 *dst, const T085d5f80 *src, int n) __asm__("FUN_085d5f80");

void copy085d5f80(T085d5f80 *dst, const T085d5f80 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile958e188);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct T085d61a8 {
    T085d61a8 &operator=(const T085d61a8 &) __asm__("FUN_085d6170");
    char m_raw[20];
};

void copy085d61a8(T085d61a8 *dst, const T085d61a8 *src, int n) __asm__("FUN_085d61a8");

void copy085d61a8(T085d61a8 *dst, const T085d61a8 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile958e188);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct T085d74f8 {
    T085d74f8 &operator=(const T085d74f8 &) __asm__("FUN_085d74c4");
    char m_raw[12];
};

void copy085d74f8(T085d74f8 *dst, const T085d74f8 *src, int n) __asm__("FUN_085d74f8");

void copy085d74f8(T085d74f8 *dst, const T085d74f8 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile958e188);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct T085d97e4 {
    T085d97e4 &operator=(const T085d97e4 &) __asm__("FUN_085d97bc");
    char m_raw[60];
};

void copy085d97e4(T085d97e4 *dst, const T085d97e4 *src, int n) __asm__("FUN_085d97e4");

void copy085d97e4(T085d97e4 *dst, const T085d97e4 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile958e188);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct T085da550 {
    T085da550 &operator=(const T085da550 &) __asm__("FUN_085da528");
    char m_raw[28];
};

void copy085da550(T085da550 *dst, const T085da550 *src, int n) __asm__("FUN_085da550");

void copy085da550(T085da550 *dst, const T085da550 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile958e188);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
