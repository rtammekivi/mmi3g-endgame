/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0921ac54 __asm__("d_09d834c8");
extern const char *const names0921ac54[] __asm__("d_099e4dd4");
extern const char fmt0921ac54[] __asm__("d_099e4718");

class FSM0921ac54 {
public:
    void transition(int p, int f, int t) __asm__("FUN_0921ac54");
    void exitState(int s) __asm__("FUN_0921aab4");
    void enterState(int s) __asm__("FUN_0921a838");

private:
    char m_0[36];
    int m_active[8];
};

void FSM0921ac54::transition(int p, int f, int t)
{
    CHBTrace trace(&trace0921ac54);
    trace.info(fmt0921ac54, names0921ac54[f], names0921ac54[t], names0921ac54[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace0921e6ac __asm__("d_09d834e4");
extern const char *const names0921e6ac[] __asm__("d_099e5928");
extern const char fmt0921e6ac[] __asm__("d_099e5380");

class FSM0921e6ac {
public:
    void transition(int p, int f, int t) __asm__("FUN_0921e6ac");
    void exitState(int s) __asm__("FUN_0921d5b8");
    void enterState(int s) __asm__("FUN_0921e39c");

private:
    char m_0[36];
    int m_active[8];
};

void FSM0921e6ac::transition(int p, int f, int t)
{
    CHBTrace trace(&trace0921e6ac);
    trace.info(fmt0921e6ac, names0921e6ac[f], names0921e6ac[t], names0921e6ac[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace09223cf0 __asm__("d_09d83500");
extern const char *const names09223cf0[] __asm__("d_099e7044");
extern const char fmt09223cf0[] __asm__("d_099e6250");

class FSM09223cf0 {
public:
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
    void exitState(int s) __asm__("FUN_09221b08");
    void enterState(int s) __asm__("FUN_09223840");

private:
    char m_0[36];
    int m_active[8];
};

void FSM09223cf0::transition(int p, int f, int t)
{
    CHBTrace trace(&trace09223cf0);
    trace.info(fmt09223cf0, names09223cf0[f], names09223cf0[t], names09223cf0[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

