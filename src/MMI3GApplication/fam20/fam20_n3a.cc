/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:          _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace0812ab44 __asm__("d_09a6cebc");
extern const char dbg0812ab44[] __asm__("s_093ee1d8");
extern const char w10812ab44[] __asm__("s_093ee200");
extern const char w20812ab44[] __asm__("s_093ee220");
void h0812ab44(char *, int) __asm__("FUN_0816e074");
void f0812ab44(char *self, const int &a) __asm__("FUN_0812ab44");
void f0812ab44(char *self, const int &a)
{
    CHBTrace trace(&trace0812ab44);
    if (trace.isEnabled(64))
        trace.debug(dbg0812ab44, a);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4760);
        (*(void (**)(char *, int))(*(char **)q + 4))(q, a);
    } else {
        trace.warning(w10812ab44);
        trace.warning(w20812ab44);
        h0812ab44(self + 20, 20);
    }
}

extern const CHBTraceInfo trace0812b2cc __asm__("d_09a6cebc");
extern const char dbg0812b2cc[] __asm__("s_093ee71c");
extern const char w10812b2cc[] __asm__("s_093ee744");
extern const char w20812b2cc[] __asm__("s_093ee76c");
void h0812b2cc(char *, int) __asm__("FUN_0816e074");
void f0812b2cc(char *self, const int &a) __asm__("FUN_0812b2cc");
void f0812b2cc(char *self, const int &a)
{
    CHBTrace trace(&trace0812b2cc);
    if (trace.isEnabled(64))
        trace.debug(dbg0812b2cc, a);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4760);
        (*(void (**)(char *, int))(*(char **)q + 44))(q, a);
    } else {
        trace.warning(w10812b2cc);
        trace.warning(w20812b2cc);
        h0812b2cc(self + 20, 15);
    }
}

extern const CHBTraceInfo trace0812c264 __asm__("d_09a6ce8c");
extern const char dbg0812c264[] __asm__("s_093eed6c");
extern const char w10812c264[] __asm__("s_093eed94");
extern const char w20812c264[] __asm__("s_093eedb4");
void h0812c264(char *, int) __asm__("FUN_0816e074");
void f0812c264(char *self, const int &a) __asm__("FUN_0812c264");
void f0812c264(char *self, const int &a)
{
    CHBTrace trace(&trace0812c264);
    if (trace.isEnabled(64))
        trace.debug(dbg0812c264, a);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4764);
        (*(void (**)(char *, int))(*(char **)q + 36))(q, a);
    } else {
        trace.warning(w10812c264);
        trace.warning(w20812c264);
        h0812c264(self + 20, 46);
    }
}

extern const CHBTraceInfo trace0812c43c __asm__("d_09a6ce8c");
extern const char dbg0812c43c[] __asm__("s_093eee48");
extern const char w10812c43c[] __asm__("s_093eee6c");
extern const char w20812c43c[] __asm__("s_093eee8c");
void h0812c43c(char *, int) __asm__("FUN_0816e074");
void f0812c43c(char *self, const int &a) __asm__("FUN_0812c43c");
void f0812c43c(char *self, const int &a)
{
    CHBTrace trace(&trace0812c43c);
    if (trace.isEnabled(64))
        trace.debug(dbg0812c43c, a);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4764);
        (*(void (**)(char *, int))(*(char **)q + 32))(q, a);
    } else {
        trace.warning(w10812c43c);
        trace.warning(w20812c43c);
        h0812c43c(self + 20, 48);
    }
}

extern const CHBTraceInfo trace0812e9c8 __asm__("d_09a6ce74");
extern const char dbg0812e9c8[] __asm__("s_093efe90");
extern const char w10812e9c8[] __asm__("s_093efebc");
extern const char w20812e9c8[] __asm__("s_093efee4");
void h0812e9c8(char *, int) __asm__("FUN_0816e074");
void f0812e9c8(char *self, const int &a) __asm__("FUN_0812e9c8");
void f0812e9c8(char *self, const int &a)
{
    CHBTrace trace(&trace0812e9c8);
    if (trace.isEnabled(64))
        trace.debug(dbg0812e9c8, a);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4756);
        (*(void (**)(char *, int))(*(char **)q + 4))(q, a);
    } else {
        trace.warning(w10812e9c8);
        trace.warning(w20812e9c8);
        h0812e9c8(self + 20, 54);
    }
}

extern const CHBTraceInfo trace0812ea7c __asm__("d_09a6ce74");
extern const char dbg0812ea7c[] __asm__("s_093eff04");
extern const char w10812ea7c[] __asm__("s_093eff34");
extern const char w20812ea7c[] __asm__("s_093eff60");
void h0812ea7c(char *, int) __asm__("FUN_0816e074");
void f0812ea7c(char *self, const int &a) __asm__("FUN_0812ea7c");
void f0812ea7c(char *self, const int &a)
{
    CHBTrace trace(&trace0812ea7c);
    if (trace.isEnabled(64))
        trace.debug(dbg0812ea7c, a);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4756);
        (*(void (**)(char *, int))(*(char **)q + 8))(q, a);
    } else {
        trace.warning(w10812ea7c);
        trace.warning(w20812ea7c);
        h0812ea7c(self + 20, 55);
    }
}

extern const CHBTraceInfo trace0812eb30 __asm__("d_09a6ce74");
extern const char dbg0812eb30[] __asm__("s_093eff80");
extern const char w10812eb30[] __asm__("s_093effb0");
extern const char w20812eb30[] __asm__("s_093effdc");
void h0812eb30(char *, int) __asm__("FUN_0816e074");
void f0812eb30(char *self, const int &a) __asm__("FUN_0812eb30");
void f0812eb30(char *self, const int &a)
{
    CHBTrace trace(&trace0812eb30);
    if (trace.isEnabled(64))
        trace.debug(dbg0812eb30, a);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4756);
        (*(void (**)(char *, int))(*(char **)q + 12))(q, a);
    } else {
        trace.warning(w10812eb30);
        trace.warning(w20812eb30);
        h0812eb30(self + 20, 57);
    }
}

extern const CHBTraceInfo trace0812f168 __asm__("d_09a6ce5c");
extern const char dbg0812f168[] __asm__("s_093f0238");
extern const char w10812f168[] __asm__("s_093f0260");
extern const char w20812f168[] __asm__("s_093f0284");
void h0812f168(char *, int) __asm__("FUN_0816e074");
void f0812f168(char *self, const int &a) __asm__("FUN_0812f168");
void f0812f168(char *self, const int &a)
{
    CHBTrace trace(&trace0812f168);
    if (trace.isEnabled(64))
        trace.debug(dbg0812f168, a);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4756);
        (*(void (**)(char *, int))(*(char **)q + 36))(q, a);
    } else {
        trace.warning(w10812f168);
        trace.warning(w20812f168);
        h0812f168(self + 20, 70);
    }
}

extern const CHBTraceInfo trace0812f5f8 __asm__("d_09a6ce5c");
extern const char dbg0812f5f8[] __asm__("s_093f04c4");
extern const char w10812f5f8[] __asm__("s_093f04f8");
extern const char w20812f5f8[] __asm__("s_093f0528");
void h0812f5f8(char *, int) __asm__("FUN_0816e074");
void f0812f5f8(char *self, const int &a) __asm__("FUN_0812f5f8");
void f0812f5f8(char *self, const int &a)
{
    CHBTrace trace(&trace0812f5f8);
    if (trace.isEnabled(64))
        trace.debug(dbg0812f5f8, a);
    char *p = *(char **)(self + 4796);
    if ((*(int (**)(char *))(*(char **)p + 8))(p)) {
        char *q = *(char **)(self + 4756);
        (*(void (**)(char *, int))(*(char **)q + 60))(q, a);
    } else {
        trace.warning(w10812f5f8);
        trace.warning(w20812f5f8);
        h0812f5f8(self + 20, 73);
    }
}
