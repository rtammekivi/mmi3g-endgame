/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile9610e4c[] __asm__("s_09610e4c");

struct T087bd440 {
    T087bd440 &operator=(const T087bd440 &) __asm__("FUN_087ba7d8");
    char m_raw[36];
};

void copy087bd440(T087bd440 *dst, const T087bd440 *src, int n) __asm__("FUN_087bd440");

void copy087bd440(T087bd440 *dst, const T087bd440 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile9610e4c);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct T087bf488 {
    T087bf488 &operator=(const T087bf488 &) __asm__("FUN_087bf220");
    char m_raw[20];
};

void copy087bf488(T087bf488 *dst, const T087bf488 *src, int n) __asm__("FUN_087bf488");

void copy087bf488(T087bf488 *dst, const T087bf488 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile9610e4c);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
