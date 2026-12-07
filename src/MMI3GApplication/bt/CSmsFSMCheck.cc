/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const char text96f083c[] __asm__("s_096f083c");
extern const char text96f0850[] __asm__("s_096f0850");
struct Sub {
    int m_0[3];
    int m_c;
};
struct Obj {
    char m_0[0x118];
    Sub *m_118;
    Sub *const &sub() const { return m_118; }
};
Obj *getObj(int p) __asm__("FUN_08968034");
void setErr(Obj *obj, int e) __asm__("FUN_08976c64");

extern const CHBTraceInfo traceInfo9d05f4c __asm__("d_09d05f4c");

Sub *f08970290(char *self) __asm__("FUN_08970290");
Sub *f08970290(char *self)
{
    CHBTrace trace(&traceInfo9d05f4c);
    Sub *result = 0;
    Sub *p = getObj(*(int *)(self + 8))->sub();
    if (!p)
        trace.error(text96f083c);
    else {
        p = getObj(*(int *)(self + 8))->sub();
        if (p->m_c != 4) {
            trace.error(text96f0850);
            setErr(getObj(*(int *)(self + 8)), 5);
        } else
            result = p;
    }
    return result;
}

extern const CHBTraceInfo traceInfo9d05f40 __asm__("d_09d05f40");

Sub *f08970328(char *self) __asm__("FUN_08970328");
Sub *f08970328(char *self)
{
    CHBTrace trace(&traceInfo9d05f40);
    Sub *result = 0;
    Sub *p = getObj(*(int *)(self + 8))->sub();
    if (!p)
        trace.error(text96f083c);
    else {
        p = getObj(*(int *)(self + 8))->sub();
        if (p->m_c != 5) {
            trace.error(text96f0850);
            setErr(getObj(*(int *)(self + 8)), 5);
        } else
            result = p;
    }
    return result;
}

extern const CHBTraceInfo traceInfo9d05f28 __asm__("d_09d05f28");

Sub *f089703c0(char *self) __asm__("FUN_089703c0");
Sub *f089703c0(char *self)
{
    CHBTrace trace(&traceInfo9d05f28);
    Sub *result = 0;
    Sub *p = getObj(*(int *)(self + 8))->sub();
    if (!p)
        trace.error(text96f083c);
    else {
        p = getObj(*(int *)(self + 8))->sub();
        if (p->m_c != 6) {
            trace.error(text96f0850);
            setErr(getObj(*(int *)(self + 8)), 5);
        } else
            result = p;
    }
    return result;
}

extern const CHBTraceInfo traceInfo9d05f34 __asm__("d_09d05f34");

Sub *f08970458(char *self) __asm__("FUN_08970458");
Sub *f08970458(char *self)
{
    CHBTrace trace(&traceInfo9d05f34);
    Sub *result = 0;
    Sub *p = getObj(*(int *)(self + 8))->sub();
    if (!p)
        trace.error(text96f083c);
    else {
        p = getObj(*(int *)(self + 8))->sub();
        if (p->m_c != 7) {
            trace.error(text96f0850);
            setErr(getObj(*(int *)(self + 8)), 5);
        } else
            result = p;
    }
    return result;
}

extern const CHBTraceInfo traceInfo9d05f1c __asm__("d_09d05f1c");

Sub *f089704f0(char *self) __asm__("FUN_089704f0");
Sub *f089704f0(char *self)
{
    CHBTrace trace(&traceInfo9d05f1c);
    Sub *result = 0;
    Sub *p = getObj(*(int *)(self + 8))->sub();
    if (!p)
        trace.error(text96f083c);
    else {
        p = getObj(*(int *)(self + 8))->sub();
        if (p->m_c != 8) {
            trace.error(text96f0850);
            setErr(getObj(*(int *)(self + 8)), 5);
        } else
            result = p;
    }
    return result;
}

extern const CHBTraceInfo traceInfo9d05f10 __asm__("d_09d05f10");

Sub *f08970588(char *self) __asm__("FUN_08970588");
Sub *f08970588(char *self)
{
    CHBTrace trace(&traceInfo9d05f10);
    Sub *result = 0;
    Sub *p = getObj(*(int *)(self + 8))->sub();
    if (!p)
        trace.error(text96f083c);
    else {
        p = getObj(*(int *)(self + 8))->sub();
        if (p->m_c != 9) {
            trace.error(text96f0850);
            setErr(getObj(*(int *)(self + 8)), 5);
        } else
            result = p;
    }
    return result;
}
