/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo tiX __asm__("d_09cd90f4");
extern const CHBTraceInfo tiY __asm__("d_09cd90ac");
extern const CHBTraceInfo tiZ __asm__("d_09cd90bc");
extern const char m08364624[] __asm__("s_0949412c");
extern const char m08364694[] __asm__("s_09494178");
extern const char m08364768[] __asm__("s_0949422c");
extern const char m0836347c[] __asm__("s_09493dcc");
extern const char m08363774[] __asm__("s_09493e88");
void g08355b68(char *, int) __asm__("FUN_08355b68");
void g08355a2c(char *, int) __asm__("FUN_08355a2c");
void g08355678(char *, int) __asm__("FUN_08355678");
void g0834f690(char *, int) __asm__("FUN_0834f690");
void g083558f0(char *, int) __asm__("FUN_083558f0");
void f08364624(char *self, int p) __asm__("FUN_08364624");
void f08364694(char *self, int p) __asm__("FUN_08364694");
void f08364768(char *self, int p) __asm__("FUN_08364768");
void f0836347c(char *self, int p) __asm__("FUN_0836347c");
void f08363774(char *self, int p) __asm__("FUN_08363774");

struct S27c {
    char m_pad[0x27c];
    char *m_27c;
};
struct O100 {
    char m_pad[0x100];
    int m_100;
};
struct O108 {
    char m_pad[0x108];
    int m_108;
};
struct O150 {
    char m_pad[0x150];
    int m_150;
};
struct O13c {
    char m_pad[0x13c];
    int m_13c;
};
struct S124 {
    char m_pad[20];
    char *m_20;
    char *m_24;
};

void f08364624(char *self, int p)
{
    CHBTrace t(&tiX);
    register char *o __asm__("r2") = ((S27c *)self)->m_27c;
    if (((O100 *)o)->m_100)
        g08355b68(o + 0x7b4, p);
    else
        t.warning(m08364624);
}

void f08364694(char *self, int p)
{
    CHBTrace t(&tiX);
    register char *o __asm__("r0") = ((S27c *)self)->m_27c;
    if (((O108 *)o)->m_108)
        g08355a2c(o + 0x7b4, p);
    else
        t.warning(m08364694);
}

void f08364768(char *self, int p)
{
    CHBTrace t(&tiX);
    register char *o __asm__("r0") = ((S27c *)self)->m_27c;
    if (((O150 *)o)->m_150)
        g08355678(o + 0x7b4, p);
    else
        t.warning(m08364768);
}

void f0836347c(char *self, int p)
{
    CHBTrace t(&tiY);
    register char *o __asm__("r0") = ((S124 *)(self + 124))->m_20;
    if (((O13c *)o)->m_13c)
        g0834f690(o + 0x89c, p);
    else
        t.warning(m0836347c);
}

void f08363774(char *self, int p)
{
    CHBTrace t(&tiZ);
    register char *o __asm__("r0") = ((S124 *)(self + 124))->m_24;
    if (((O13c *)o)->m_13c)
        g083558f0(o + 0x7b4, p);
    else
        t.warning(m08363774);
}
