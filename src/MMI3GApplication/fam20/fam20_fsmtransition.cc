/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace080e59f8 __asm__("d_09a6c95c");
extern const char *const names080e59f8[] __asm__("d_093e5a0c");
extern const char fmt080e59f8[] __asm__("d_093e5290");

class FSM080e59f8 {
public:
    void transition(int p, int f, int t) __asm__("FUN_080e59f8");
    void exitState(int s) __asm__("FUN_080e591c");
    void enterState(int s) __asm__("FUN_080e5780");

private:
    char m_0[20];
    int m_active[8];
};

void FSM080e59f8::transition(int p, int f, int t)
{
    CHBTrace trace(&trace080e59f8);
    trace.info(fmt080e59f8, names080e59f8[f], names080e59f8[t], names080e59f8[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace08316994 __asm__("d_09cd8b74");
extern const char *const names08316994[] __asm__("d_09487914");
extern const char fmt08316994[] __asm__("d_0948777c");

class FSM08316994 {
public:
    void transition(int p, int f, int t) __asm__("FUN_08316994");
    void exitState(int s) __asm__("FUN_083168f4");
    void enterState(int s) __asm__("FUN_08316744");

private:
    char m_0[8];
    int m_active[8];
};

void FSM08316994::transition(int p, int f, int t)
{
    CHBTrace trace(&trace08316994);
    trace.info(fmt08316994, names08316994[f], names08316994[t], names08316994[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace0834cb34 __asm__("d_09cd8e58");
extern const char *const names0834cb34[] __asm__("d_09490c04");
extern const char fmt0834cb34[] __asm__("d_094909f8");

class FSM0834cb34 {
public:
    void transition(int p, int f, int t) __asm__("FUN_0834cb34");
    void exitState(int s) __asm__("FUN_0834ca78");
    void enterState(int s) __asm__("FUN_0834c91c");

private:
    char m_0[20];
    int m_active[8];
};

void FSM0834cb34::transition(int p, int f, int t)
{
    CHBTrace trace(&trace0834cb34);
    trace.info(fmt0834cb34, names0834cb34[f], names0834cb34[t], names0834cb34[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace083cb760 __asm__("d_09cd9e84");
extern const char *const names083cb760[] __asm__("d_094f6600");
extern const char fmt083cb760[] __asm__("d_094f640c");

class FSM083cb760 {
public:
    void transition(int p, int f, int t) __asm__("FUN_083cb760");
    void exitState(int s) __asm__("FUN_083cb684");
    void enterState(int s) __asm__("FUN_083cb4c8");

private:
    char m_0[8];
    int m_active[8];
};

void FSM083cb760::transition(int p, int f, int t)
{
    CHBTrace trace(&trace083cb760);
    trace.info(fmt083cb760, names083cb760[f], names083cb760[t], names083cb760[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace083d4ac8 __asm__("d_09cda0d8");
extern const char *const names083d4ac8[] __asm__("d_094f927c");
extern const char fmt083d4ac8[] __asm__("d_094f8ff8");

class FSM083d4ac8 {
public:
    void transition(int p, int f, int t) __asm__("FUN_083d4ac8");
    void exitState(int s) __asm__("FUN_083d4a28");
    void enterState(int s) __asm__("FUN_083d4834");

private:
    char m_0[20];
    int m_active[8];
};

void FSM083d4ac8::transition(int p, int f, int t)
{
    CHBTrace trace(&trace083d4ac8);
    trace.info(fmt083d4ac8, names083d4ac8[f], names083d4ac8[t], names083d4ac8[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace088eca04 __asm__("d_09d026b8");
extern const char *const names088eca04[] __asm__("d_096b0ee8");
extern const char fmt088eca04[] __asm__("d_096b0c30");

class FSM088eca04 {
public:
    void transition(int p, int f, int t) __asm__("FUN_088eca04");
    void exitState(int s) __asm__("FUN_088ebd1c");
    void enterState(int s) __asm__("FUN_088ec6b0");

private:
    char m_0[36];
    int m_active[8];
};

void FSM088eca04::transition(int p, int f, int t)
{
    CHBTrace trace(&trace088eca04);
    trace.info(fmt088eca04, names088eca04[f], names088eca04[t], names088eca04[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

