/* cflags: -gcc=3.4 -fno-optimize-sibling-calls -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

extern char vA[] __asm__("d_0952c860");
extern char vB[] __asm__("d_0952c8e8");
extern char vC[] __asm__("d_0952c988");
extern char vE[] __asm__("d_09537af4");
extern char vF[] __asm__("d_09537bf4");
extern const int noRequestId __asm__("d_09931fc8");
extern int gMark1 __asm__("d_09cde7d8");

struct Obj {
    char m_pad[0x144];
    int m_144;
};

struct Obj2 {
    char m_pad[0x134];
    int m_134;
};

extern "C" {
void F75388(Obj *) __asm__("FUN_08075388");
void F75388b(Obj2 *) __asm__("FUN_08075388");
void F84d0cf8(char *) __asm__("FUN_084d0cf8");
void F84a24b4(char *, int, const CHBString *, int) __asm__("FUN_084a24b4");
void F84d1e64(char *, int) __asm__("FUN_084d1e64");
int F84a25a4(char *, int) __asm__("FUN_084a25a4");
void F84cd2c0(char *) __asm__("FUN_084cd2c0");
void F84be544(char *, int, const CHBString *, int) __asm__("FUN_084be544");
}

void FUN_084a0ac0(Obj *a, int b, const CHBString &c) __asm__("FUN_084a0ac0");
void FUN_084a0ac0(Obj *a, int b, const CHBString &c)
{
    F75388(a);
    F84d0cf8((char *)a + 20);
    char *sub = (char *)a + 0xa8;
    {
        CHBString t(c);
        F84a24b4(sub, b, &t, 0);
    }
    *(char **)a = vA;
    *(char **)((char *)a + 20) = vB;
    *(char **)sub = vC;
    a->m_144 = noRequestId;
    F84d1e64((char *)a + 20, 0);
    F84a25a4(sub, 0);
}

void FUN_084bcd24(Obj2 *a, int b, const CHBString &c) __asm__("FUN_084bcd24");
void FUN_084bcd24(Obj2 *a, int b, const CHBString &c)
{
    F75388b(a);
    char *sub = (char *)a + 0x98;
    F84cd2c0((char *)a + 20);
    {
        CHBString t(c);
        F84be544(sub, b, &t, 0);
    }
    *(char **)a = vE;
    *(char **)((char *)a + 20) = vE + 116;
    *(char **)sub = vF;
    a->m_134 = noRequestId;
    gMark1 = 42;
}
