/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI9E0880ecf8EC1Ei=0x0880ecf8 _ZN7CHBListI9E08988ff8EC1Ei=0x08988ff8 _Znaj=0x0807e760 _ZN9T0881a8f0C1Ev=0x0881a8f0 _ZN9T089766b8C1Ev=0x089766b8 */
#include "CHBList.h"

struct E0880ecf8 {
    int v;
};
template <> CHBList<E0880ecf8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0880ecf8[m_capacity])), m_default()
{
}

struct E08988ff8 {
    int v;
};
template <> CHBList<E08988ff8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08988ff8[m_capacity])), m_default()
{
}

extern char vt09657208[] __asm__("d_09657208");
extern char vt096f31dc[] __asm__("d_096f31dc");
void base80757a0(void *p) __asm__("FUN_080757a0");

struct T0881a8f0 {
    T0881a8f0() __asm__("FUN_0881a8f0");
    void *m_vptr;
};
T0881a8f0::T0881a8f0()
{
    m_vptr = vt09657208;
    base80757a0(this);
}

struct T089766b8 {
    T089766b8() __asm__("FUN_089766b8");
    void *m_vptr;
};
T089766b8::T089766b8()
{
    m_vptr = vt096f31dc;
    base80757a0(this);
}

struct P08988850 {
    int a;
    int b;
    P08988850 &operator=(const P08988850 &r) __asm__("FUN_08988850");
};
P08988850 &P08988850::operator=(const P08988850 &r)
{
    a = r.a;
    b = r.b;
    return *this;
}
extern const int parents0881a738[] __asm__("d_09657148");
extern const int parents08973bd8[] __asm__("d_096f23bc");

struct Fsm0881a738 {
    int m_pad[10];
    int m_state;
};

struct Out0881a738 {
    char m_pad[124];
    Fsm0881a738 m_fsm;
    bool isInState(int state) __asm__("FUN_0881a738");
};
bool Out0881a738::isInState(int state)
{
    bool found = state == 0;
    int s = m_fsm.m_state;
    while (!found && s != 31) {
        if (state == s)
            found = true;
        s = parents0881a738[s];
    }
    return found;
}

struct Fsm08973bd8 {
    int m_pad[13];
    int m_state;
};

struct Out08973bd8 {
    char m_pad[64];
    Fsm08973bd8 m_fsm;
    bool isInState(int state) __asm__("FUN_08973bd8");
};
bool Out08973bd8::isInState(int state)
{
    bool found = state == 0;
    int s = m_fsm.m_state;
    while (!found && s != 23) {
        if (state == s)
            found = true;
        s = parents08973bd8[s];
    }
    return found;
}
struct Obj {
    char *m_4;
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
};
Obj *mk0881e4a8(const int &a) __asm__("FUN_0881e4a8");
Obj *mk08976c2c(const int &a) __asm__("FUN_08976c2c");

struct S0881e4e0 {
    char m_pad[32];
    void f(int a) __asm__("FUN_0881e4e0");
};
void S0881e4e0::f(int a)
{
    Obj *o = mk0881e4a8(a);
    if (o) {
        o->m_4 = m_pad + 16;
        o->s3();
    }
}

extern const int parents089764d8[] __asm__("d_096f30c4");

struct Fsm089764d8 {
    char m_pad[252];
    int m_state;
    bool isInState(int state) __asm__("FUN_089764d8");
};
bool Fsm089764d8::isInState(int state)
{
    bool found = state == 0;
    int s = m_state;
    while (!found && s != 53) {
        if (state == s)
            found = true;
        s = parents089764d8[s];
    }
    return found;
}

struct S08976c64 {
    char m_pad[32];
    void f(int a) __asm__("FUN_08976c64");
};
void S08976c64::f(int a)
{
    Obj *o = mk08976c2c(a);
    if (o) {
        o->m_4 = m_pad + 16;
        o->s3();
    }
}
