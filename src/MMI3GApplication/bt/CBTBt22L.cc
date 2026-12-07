/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN7CObj22LC1EiiiiPv=0x0896e9a4 */
#include "CHBTrace.h"

void *operator new(unsigned size) throw();

struct CObj22L {
    CObj22L(int a, int b, int c, int d, void *e);
    char m_[24];
};

struct Ctl22L {
    char m_0[0x14];
    int m_14;
};

struct Ctl22N {
    char m_0[0xc];
    int m_c;
};

struct Obj22L {
    char m_0[0x118];
    Ctl22L *m_118;
    Ctl22L *const &p() const { return m_118; }
};

extern const CHBTraceInfo trace08970988 __asm__("d_09d05ec8");
Obj22L *getObj22L(int p) __asm__("FUN_08968034");
int getVal22L() __asm__("FUN_0896e7a4");
void conv22L(int v) __asm__("FUN_0896e584");
void *getOwner22L(int p) __asm__("FUN_08967a14");
void set22L(int v, void *o) __asm__("FUN_0896e7e4");

class CSms22L2 {
public:
    void f08970988() __asm__("FUN_08970988");

private:
    char m_0[8];
    int m_8;
};

void CSms22L2::f08970988()
{
    CHBTrace trace(&trace08970988);
    conv22L(getVal22L());
    if (getObj22L(m_8)->p())
        getObj22L(m_8)->p()->m_14 = 0;
    void *owner = getOwner22L(m_8);
    CObj22L *o = new CObj22L(0, 3, 0, 1, owner);
    set22L(getVal22L(), o);
}

struct Obj22N {
    char m_0[0x118];
    Ctl22N *m_118;
    Ctl22N *const &p() const { return m_118; }
};

extern const CHBTraceInfo trace089706a4 __asm__("d_09d05ef8");
extern const char msgA089706a4[] __asm__("s_096f0884");
extern const char msgB089706a4[] __asm__("s_096f089c");
Obj22N *getObj22N(int p) __asm__("FUN_08968034");
int get22N(Obj22N *o) __asm__("FUN_08976514");

class CSms22N {
public:
    void f089706a4(const int *a) __asm__("FUN_089706a4");

private:
    char m_0[8];
    int m_8;
};

void CSms22N::f089706a4(const int *a)
{
    CHBTrace trace(&trace089706a4);
    if (getObj22N(m_8)->p()) {
        if (trace.isEnabled(64))
            trace.debug(msgA089706a4, getObj22N(m_8)->p()->m_c);
    }
    if (trace.isEnabled(64))
        trace.debug(msgB089706a4, get22N(getObj22N(m_8)));
    set22L(getVal22L(), (void *)*a);
}
