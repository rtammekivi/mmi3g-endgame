/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN7CHBListI9E0898cdf8EC1Ei=0x0898cdf8 _ZN7CHBListI9E0898ce74EC1Ei=0x0898ce74 _Znaj=0x0807e760 memcpy=0x08049910 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file0898d138[] __asm__("s_096fe970");

struct E0898cdf8 {
    int a;
    char b;
    char c;
    char d;
    E0898cdf8() : a(-2), b(0), c(-1), d(1) {}
};

template <> CHBList<E0898cdf8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0898cdf8[m_capacity])), m_default()
{
}

struct E0898ce74 {
    int a;
    char b;
    char c;
    char d;
    E0898ce74() : a(-2), b(0), c(-1), d(1) {}
};

template <> CHBList<E0898ce74>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0898ce74[m_capacity])), m_default()
{
}

void copy0898d138(E0898cdf8 *dst, const E0898cdf8 *src, int n) __asm__("FUN_0898d138");
void copy0898d138(E0898cdf8 *dst, const E0898cdf8 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file0898d138);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
