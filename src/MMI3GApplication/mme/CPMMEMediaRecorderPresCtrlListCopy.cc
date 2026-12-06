/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile95e8844[] __asm__("s_095e8844");

struct T08777534 {
    char m_raw[24];
};

void copy08777534(T08777534 *dst, const T08777534 *src, int n) __asm__("FUN_08777534");

void copy08777534(T08777534 *dst, const T08777534 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile95e8844);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct T087776ac {
    T087776ac &operator=(const T087776ac &) __asm__("FUN_087740e0");
    char m_raw[28];
};

void copy087776ac(T087776ac *dst, const T087776ac *src, int n) __asm__("FUN_087776ac");

void copy087776ac(T087776ac *dst, const T087776ac *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile95e8844);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
