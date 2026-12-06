/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile9592858[] __asm__("s_09592858");

struct T085de198 {
    T085de198 &operator=(const T085de198 &) __asm__("FUN_085f7180");
    char m_raw[8];
};

void copy085de198(T085de198 *dst, const T085de198 *src, int n) __asm__("FUN_085de198");

void copy085de198(T085de198 *dst, const T085de198 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile9592858);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct T085de398 {
    T085de398 &operator=(const T085de398 &) __asm__("FUN_085f73e8");
    char m_raw[8];
};

void copy085de398(T085de398 *dst, const T085de398 *src, int n) __asm__("FUN_085de398");

void copy085de398(T085de398 *dst, const T085de398 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile9592858);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
