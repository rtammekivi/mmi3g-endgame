/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace08988950 __asm__("d_09d06b64");
extern const char msg08988950[] __asm__("s_096fcff0");
void log08988950(int self, int a, const int *b) __asm__("FUN_08988950");
void log08988950(int self, int a, const int *b)
{
    CHBTrace trace(&trace08988950);
    if (trace.isEnabled(64))
        trace.debug(msg08988950, a, *b);
}

struct TraceEv {
    char *m_data;
};

extern const CHBTraceInfo trace0881754c __asm__("d_09cfc2e4");
extern const char msg0881754c[] __asm__("s_09654350");
class C0881754c {
public:
    void log(const TraceEv &ev) __asm__("FUN_0881754c");
};
void C0881754c::log(const TraceEv &ev)
{
    CHBTrace trace(&trace0881754c);
    if (trace.isEnabled(64))
        trace.debug(msg0881754c, ev.m_data + 17);
}

class Sub0897dcb4 {
public:
    void handle(const TraceEv &ev) __asm__("FUN_091b5780");
};
extern const CHBTraceInfo trace0897dcb4 __asm__("d_09d0620c");
extern const char msg0897dcb4[] __asm__("s_096f5234");
class C0897dcb4 {
public:
    void on(const TraceEv &ev) __asm__("FUN_0897dcb4");
    char m_0[0xe58];
    Sub0897dcb4 m_e58;
};
void C0897dcb4::on(const TraceEv &ev)
{
    CHBTrace trace(&trace0897dcb4);
    if (trace.isEnabled(64))
        trace.debug(msg0897dcb4, ev.m_data + 17);
    m_e58.handle(ev);
}

extern const CHBTraceInfo trace0897dc44 __asm__("d_09d06164");
extern const char msgA0897dc44[] __asm__("s_096f5184");
extern const char msgB0897dc44[] __asm__("s_096f51bc");
extern const char msgC0897dc44[] __asm__("s_096f5200");
void f0897dc44(int self, int v) __asm__("FUN_0897dc44");
void f0897dc44(int self, int v)
{
    CHBTrace trace(&trace0897dc44);
    if (v == 0x205)
        trace.info(msgA0897dc44);
    else if (v == 0x204)
        trace.info(msgB0897dc44);
    else
        trace.info(msgC0897dc44);
}

int cur0897c870(int self) __asm__("FUN_0806fb00");
void use0897c870(char *p, int v) __asm__("FUN_08990bac");
extern const CHBTraceInfo trace0897c870 __asm__("d_09d06320");
extern const char msg0897c870[] __asm__("s_096f4588");
void f0897c870(char *self) __asm__("FUN_0897c870");
void f0897c870(char *self)
{
    CHBTrace trace(&trace0897c870);
    trace.info(msg0897c870);
    int v = cur0897c870((int)self);
    use0897c870(*(char **)(self + 0x4e4), v);
}

extern const char msgErr08970bb8[] __asm__("s_096f0988");
extern const CHBTraceInfo trace08970bb8 __asm__("d_09d05ea4");
int get08970bb8(int a) __asm__("FUN_08968024");
void use08970bb8(int a) __asm__("FUN_0896f19c");
class C08970bb8 {
public:
    void on() __asm__("FUN_08970bb8");
    int m_0[2];
    int m_8;
};
void C08970bb8::on()
{
    CHBTrace trace(&trace08970bb8);
    if (get08970bb8(m_8) == 0)
        trace.error(msgErr08970bb8);
    else
        use08970bb8(get08970bb8(m_8));
}

extern const CHBTraceInfo trace08970da0 __asm__("d_09d05e68");
struct Obj08970da0 {
    char m_0[24];
    char m_18[4];
    int m_1c;
};
Obj08970da0 *find08970da0(void *self) __asm__("FUN_08970290");
int get08970da0(int a) __asm__("FUN_08968024");
int use08970da0(int a, int b, void *c, int d) __asm__("FUN_089700c0");
class C08970da0 {
public:
    void on() __asm__("FUN_08970da0");
    int m_0[2];
    int m_8;
};
void C08970da0::on()
{
    CHBTrace trace(&trace08970da0);
    Obj08970da0 *o = find08970da0(this);
    if (o)
        use08970da0(get08970da0(m_8), o->m_1c, o->m_18, 0);
}

extern const CHBTraceInfo trace0898f254 __asm__("d_09d06edc");
void g0898f254(char *p, int a, int b, int c, int s0, int s1, int s2) __asm__("FUN_08983954");
void f0898f254(char *self, int a, int b, int c, int s0, int s1, int s2) __asm__("FUN_0898f254");
void f0898f254(char *self, int a, int b, int c, int s0, int s1, int s2)
{
    CHBTrace trace(&trace0898f254);
    g0898f254(*(char **)(self + 44) + 0x25c, a, b, c, s0, s1, s2);
}

extern const CHBTraceInfo trace0898e2a0 __asm__("d_09d06fd8");
extern const char str0898e2a0[] __asm__("s_096ff788");
void a0898e2a0(char *p, int v) __asm__("FUN_0898e148");
void b0898e2a0(char *p) __asm__("FUN_0898e050");
void c0898e2a0(char *p, const CHBString &s) __asm__("FUN_0898e000");
void f0898e2a0(char *self) __asm__("FUN_0898e2a0");
void f0898e2a0(char *self)
{
    CHBTrace trace(&trace0898e2a0);
    a0898e2a0(self, 0);
    b0898e2a0(*(char **)(self + 44));
    char *o = *(char **)(self + 44);
    CHBString s(str0898e2a0);
    c0898e2a0(o, s);
}

extern const CHBTraceInfo trace0897ddb4 __asm__("d_09d06158");
extern const char msgA0897ddb4[] __asm__("s_096f5254");
extern const char msgB0897ddb4[] __asm__("s_096f5298");
extern const char msgC0897ddb4[] __asm__("s_096f52e4");
void a0897ddb4(char *p) __asm__("FUN_09226310");
void b0897ddb4(char *p) __asm__("FUN_09227204");
void f0897ddb4(char *self, int flag) __asm__("FUN_0897ddb4");
void f0897ddb4(char *self, int flag)
{
    CHBTrace trace(&trace0897ddb4);
    int *state = (int *)(*(char **)(self + 0x5d4) + 100);
    if (*state == 5) {
        if (flag) {
            trace.info(msgA0897ddb4);
            a0897ddb4(*(char **)(self + 0x4f4));
        } else {
            trace.info(msgB0897ddb4);
            b0897ddb4(*(char **)(self + 0x4f4));
        }
    } else
        trace.info(msgC0897ddb4);
}

extern const CHBTraceInfo trace08970f84 __asm__("d_09d05e20");
struct Slot08970f84 {
    char m_0[48];
    int m_30;
    int m_34;
};
Slot08970f84 *find08970f84(void *self) __asm__("FUN_089703c0");
int get08970f84(int a) __asm__("FUN_08968034");
void use08970f84(int a, int b) __asm__("FUN_08976c64");
class C08970f84 {
public:
    void on() __asm__("FUN_08970f84");
    int m_0[2];
    int m_8;
};
void C08970f84::on()
{
    CHBTrace trace(&trace08970f84);
    Slot08970f84 *s = find08970f84(this);
    if (s) {
        s->m_34 = 1;
        if (s->m_30)
            use08970f84(get08970f84(m_8), 14);
        else
            use08970f84(get08970f84(m_8), 15);
    }
}
