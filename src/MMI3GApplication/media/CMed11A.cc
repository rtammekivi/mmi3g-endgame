/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace087909d4 __asm__("d_09cf8c10");
extern const char msg087909d4a[] __asm__("s_095f75f8");
extern const char msg087909d4b[] __asm__("s_095f7630");

struct Lang087909d4 {
    signed char a;
    signed char b;
};

struct DvdLangSrc {
    char m_pad0[0xec];
    char m_ec[4];
    char m_pad0f0[0x130 - 0xf0];
    int m_state;
};

struct DvdLangOwner {
    char m_pad0[16];
    DvdLangSrc *m_src;
};

struct DvdLangCtrl {
    void defaultLanguage() __asm__("FUN_087909d4");
};

void langCopy(Lang087909d4 *dst, const void *src) __asm__("FUN_08457404");

void DvdLangCtrl::defaultLanguage()
{
    CHBTrace trace(&trace087909d4);
    DvdLangSrc *src = ((DvdLangOwner *)this)->m_src;
    if (src->m_state == 2) {
        Lang087909d4 l;
        langCopy(&l, src->m_ec);
        trace.info(msg087909d4a, l.a, l.b, l.a, l.b);
    } else {
        trace.warning(msg087909d4b);
    }
}
