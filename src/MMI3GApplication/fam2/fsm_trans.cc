/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace085a2240 __asm__("d_09ce145c");
extern const char *const names085a2240[] __asm__("d_0957890c");
extern const char fmt085a2240[] __asm__("d_09578644");

class FSM085a2240 {
public:
    void transition(int p, int f, int t) __asm__("FUN_085a2240");
    void exitState(int s) __asm__("FUN_085a1e0c");
    void enterState(int s) __asm__("FUN_085a2054");

private:
    char m_0[36];
    int m_active[8];
};

void FSM085a2240::transition(int p, int f, int t)
{
    CHBTrace trace(&trace085a2240);
    trace.info(fmt085a2240, names085a2240[f], names085a2240[t], names085a2240[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace085a34a4 __asm__("d_09ce1478");
extern const char *const names085a34a4[] __asm__("d_09578db4");
extern const char fmt085a34a4[] __asm__("d_09578b78");

class FSM085a34a4 {
public:
    void transition(int p, int f, int t) __asm__("FUN_085a34a4");
    void exitState(int s) __asm__("FUN_085a3404");
    void enterState(int s) __asm__("FUN_085a3278");

private:
    char m_0[8];
    int m_active[8];
};

void FSM085a34a4::transition(int p, int f, int t)
{
    CHBTrace trace(&trace085a34a4);
    trace.info(fmt085a34a4, names085a34a4[f], names085a34a4[t], names085a34a4[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace085a475c __asm__("d_09ce1490");
extern const char *const names085a475c[] __asm__("d_095799ec");
extern const char fmt085a475c[] __asm__("d_09579510");

class FSM085a475c {
public:
    void transition(int p, int f, int t) __asm__("FUN_085a475c");
    void exitState(int s) __asm__("FUN_085a40b4");
    void enterState(int s) __asm__("FUN_085a4174");

private:
    char m_0[8];
    int m_active[8];
};

void FSM085a475c::transition(int p, int f, int t)
{
    CHBTrace trace(&trace085a475c);
    trace.info(fmt085a475c, names085a475c[f], names085a475c[t], names085a475c[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace085a8b6c __asm__("d_09ce14a8");
extern const char *const names085a8b6c[] __asm__("d_09579f14");
extern const char fmt085a8b6c[] __asm__("d_09579d08");

class FSM085a8b6c {
public:
    void transition(int p, int f, int t) __asm__("FUN_085a8b6c");
    void exitState(int s) __asm__("FUN_085a8abc");
    void enterState(int s) __asm__("FUN_085a88e4");

private:
    char m_0[8];
    int m_active[8];
};

void FSM085a8b6c::transition(int p, int f, int t)
{
    CHBTrace trace(&trace085a8b6c);
    trace.info(fmt085a8b6c, names085a8b6c[f], names085a8b6c[t], names085a8b6c[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace085a9874 __asm__("d_09ce14c0");
extern const char *const names085a9874[] __asm__("d_0957a29c");
extern const char fmt085a9874[] __asm__("d_0957a0a0");

class FSM085a9874 {
public:
    void transition(int p, int f, int t) __asm__("FUN_085a9874");
    void exitState(int s) __asm__("FUN_085a97c0");
    void enterState(int s) __asm__("FUN_085a9638");

private:
    char m_0[8];
    int m_active[8];
};

void FSM085a9874::transition(int p, int f, int t)
{
    CHBTrace trace(&trace085a9874);
    trace.info(fmt085a9874, names085a9874[f], names085a9874[t], names085a9874[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace085aa63c __asm__("d_09ce14d8");
extern const char *const names085aa63c[] __asm__("d_0957a7a8");
extern const char fmt085aa63c[] __asm__("d_0957a4d8");

class FSM085aa63c {
public:
    void transition(int p, int f, int t) __asm__("FUN_085aa63c");
    void exitState(int s) __asm__("FUN_085aa58c");
    void enterState(int s) __asm__("FUN_085aa3b4");

private:
    char m_0[8];
    int m_active[8];
};

void FSM085aa63c::transition(int p, int f, int t)
{
    CHBTrace trace(&trace085aa63c);
    trace.info(fmt085aa63c, names085aa63c[f], names085aa63c[t], names085aa63c[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

