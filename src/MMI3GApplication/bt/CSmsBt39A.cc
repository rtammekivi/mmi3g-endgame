/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08971434 __asm__("d_09d05d84");
extern const char msgA08971434[] __asm__("s_096f0b28");
extern const char msgB08971434[] __asm__("s_096f0b54");
extern const char msgC08971434[] __asm__("s_096f0b70");
extern const char msgD08971434[] __asm__("s_096f0b8c");
extern const char msgE08971434[] __asm__("s_096f0bb8");
extern const char msgF08971434[] __asm__("s_096f0bc4");
extern const char msgG08971434[] __asm__("s_096f0bd8");

struct Item39A {
    char m_0[12];
    int m_c;
};

struct Obj39A {
    char m_0[0x118];
    Item39A *m_118;
    Item39A *const &p() const { return m_118; }
};

struct List39A {
    int m_count;
};

Obj39A *getObj39A(int p) __asm__("FUN_08968034");
int get39A(Obj39A *o) __asm__("FUN_08976514");
int getVal39A() __asm__("FUN_0896e7a4");
int isVal39A(int v) __asm__("FUN_0896e560");
List39A *getList39A(int v) __asm__("FUN_0896e574");
Item39A *const *at39A(List39A *l, int i) __asm__("FUN_0896d278");
void setErr39A(Obj39A *obj, int e) __asm__("FUN_08976c64");

class CSms39A {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    void f08971434() __asm__("FUN_08971434");

private:
    char m_4[4];
    int m_8;
};

void CSms39A::f08971434()
{
    CHBTrace trace(&trace08971434);
    Item39A *item = getObj39A(m_8)->p();
    trace.error(msgA08971434);
    trace.error(msgB08971434);
    if (!item)
        trace.error(msgC08971434);
    else
        trace.error(msgD08971434, item->m_c);
    trace.error(msgE08971434, get39A(getObj39A(m_8)));
    if (isVal39A(getVal39A())) {
        trace.error(msgF08971434);
    } else {
        int i = 0;
        List39A *l = getList39A(getVal39A());
        while (i < l->m_count) {
            Item39A *e = *at39A(l, i);
            i++;
            trace.error(msgG08971434, e->m_c);
        }
    }
    trace.error(msgA08971434);
    p10();
    setErr39A(getObj39A(m_8), 7);
}
