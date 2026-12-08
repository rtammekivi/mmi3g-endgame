/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08831c84 __asm__("d_09cfd094");
extern const CHBTraceInfo trace088319cc __asm__("d_09cfd0a0");

struct Mem1ec {
    char m[16];
};

void setA(Mem1ec *o, int x) __asm__("FUN_08064d54");
void setB(Mem1ec *o, const char &c) __asm__("FUN_08066ae0");
void setC(Mem1ec *o, const int &v) __asm__("FUN_0806bec8");
void clearA(Mem1ec *o) __asm__("FUN_0806e1c4");
void clearB(Mem1ec *o, int x, const char &c) __asm__("FUN_08066840");
void clearC(Mem1ec *o, int x, const int &v) __asm__("FUN_0814b1e0");

struct Big32 {
    int m[8];
};

class CBthsX18 {
public:
    void f08831c84(int x, char a, int d, Big32 s) __asm__("FUN_08831c84");
    void f088319cc() __asm__("FUN_088319cc");

private:
    char m_0[0x1ec];
    Mem1ec m_1ec;
    Mem1ec m_1fc;
    Mem1ec m_20c;
    Mem1ec m_21c;
};

void CBthsX18::f08831c84(int x, char a, int d, Big32 s)
{
    CHBTrace trace(&trace08831c84);
    setA(&m_1ec, x);
    setB(&m_1fc, a);
    setC(&m_20c, d);
    setC(&m_21c, s.m[0]);
}

void CBthsX18::f088319cc()
{
    CHBTrace trace(&trace088319cc);
    clearA(&m_1ec);
    char c = 0;
    clearB(&m_1fc, 0, c);
    int v1 = 0;
    clearC(&m_20c, 0, v1);
    int v2 = 0;
    clearC(&m_21c, 0, v2);
}
