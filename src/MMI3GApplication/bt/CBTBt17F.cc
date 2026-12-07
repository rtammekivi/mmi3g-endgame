/* cflags: -gcc=3.4 -fno-optimize-sibling-calls -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

inline void *operator new(unsigned, void *p) { return p; }

extern char vH[] __asm__("d_0952bfd4");
extern char vD[] __asm__("d_09537450");
extern char vG[] __asm__("d_0952e050");
extern int gMark2 __asm__("d_09cde3ac");

extern "C" {
void F75388(int) __asm__("FUN_08075388");
void F84cc218(int) __asm__("FUN_084cc218");
void F84a02b8(int, int, const CHBString *, int) __asm__("FUN_084a02b8");
void F84db020(int) __asm__("FUN_084db020");
void F84bc328(int, int, const CHBString *, int) __asm__("FUN_084bc328");
void F8079034(int, int) __asm__("FUN_08079034");
void F84a6a58(int, int, const CHBString *, int) __asm__("FUN_084a6a58");
void F8fb96f0(int) __asm__("FUN_08fb96f0");
}

void FUN_084bbab0(int a, int b, const CHBString &c) __asm__("FUN_084bbab0");
void FUN_084bbab0(int a, int b, const CHBString &c)
{
    F75388(a);
    F84db020(a + 20);
    int sub = a + 0x88;
    {
        CHBString t(c);
        F84bc328(sub, b, &t, 0);
    }
    *(char **)a = vD;
    *(char **)(a + 20) = vD + 56;
    *(char **)sub = vD + 124;
    *(int *)(a + 0xfc + 40) = 0;
    *(int *)(a + 0xfc + 44) = 0;
    F8079034(a + 0x12c, 0x800);
}

void FUN_084a6398(int a, int b, const CHBString &c) __asm__("FUN_084a6398");
void FUN_084a6398(int a, int b, const CHBString &c)
{
    F75388(a);
    int sub = a + 20;
    {
        CHBString t(c);
        F84a6a58(sub, b, &t, 0);
    }
    int s2 = a + 0xb0;
    F8fb96f0(s2);
    *(char **)a = vG;
    *(char **)(a + 20) = vG + 24;
    *(char **)s2 = vG + 60;
    new ((void *)(a + 0x11c)) CHBString(c);
    gMark2 = 42;
}

void FUN_0849f7d4(int a, int b, const CHBString &c) __asm__("FUN_0849f7d4");
void FUN_0849f7d4(int a, int b, const CHBString &c)
{
    F75388(a);
    F84cc218(a + 20);
    int sub = a + 0x80;
    {
        CHBString t(c);
        F84a02b8(sub, b, &t, 0);
    }
    *(char **)a = vH;
    *(char **)(a + 20) = vH + 56;
    *(char **)sub = vH + 124;
}
