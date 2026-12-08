/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo trace0897fa50 __asm__("d_09d060d4");
extern const char msgA0897fa50[] __asm__("s_096f6674");
extern const char msgB0897fa50[] __asm__("s_096f668c");
extern const char msgC0897fa50[] __asm__("s_096f66a0");
extern const char msgD0897fa50[] __asm__("s_096f66b4");
extern const char msgE0897fa50[] __asm__("s_096f66e0");
extern const char msgF0897fa50[] __asm__("s_096f6710");
extern const char msgG0897fa50[] __asm__("s_096f6740");
extern const char msgH0897fa50[] __asm__("s_096f6770");
extern const char msgI0897fa50[] __asm__("s_096f679c");
extern const char msgJ0897fa50[] __asm__("s_096f67c8");
extern const char msgK0897fa50[] __asm__("s_096f6814");
extern const char msgL0897fa50[] __asm__("s_096f6834");

struct List42H {
    int m_count;
};

void ctor42H(char *o) __asm__("FUN_087370b8");
void dtor42H(char *o) __asm__("FUN_08737078");
int find42H(void *o, int *a, int *b) __asm__("FUN_0898fa7c");
const CHBString *at42H(List42H *l, int i) __asm__("FUN_080643b4");
const int *sel42H(void *o) __asm__("FUN_080d91c8");

static inline CHBString &strOf(char *l)
{
    return *(CHBString *)(l + 84);
}
static inline int *subOf(char *l)
{
    return (int *)(l + 64);
}

typedef void (*Fn42H)(char *, int *, char *);

void f0897fa50(char *self, int a, int b, int, List42H *list, int, void *s2) __asm__("FUN_0897fa50");
void f0897fa50(char *self, int a, int b, int, List42H *list, int, void *s2)
{
    CHBTrace trace(&trace0897fa50);
    int res;
    char L[88];
    ctor42H(L);
    trace.info(msgA0897fa50);
    for (int i = 0; i < list->m_count;)
        strOf(L).append(*at42H(list, i++));
    if (trace.isEnabled(64))
        trace.debug(msgB0897fa50, strOf(L).c_str());
    trace.info(msgC0897fa50);
    switch (*sel42H(s2)) {
    case 0:
        subOf(L)[4] = 0;
        trace.info(msgD0897fa50);
        break;
    case 1:
        subOf(L)[4] = 1;
        trace.info(msgE0897fa50);
        break;
    case 2:
        subOf(L)[4] = 2;
        trace.info(msgF0897fa50);
        break;
    case 3:
        subOf(L)[4] = 3;
        trace.info(msgG0897fa50);
        break;
    case 4:
        subOf(L)[4] = 4;
        trace.info(msgH0897fa50);
        break;
    case 5:
        subOf(L)[4] = 5;
        trace.info(msgI0897fa50);
        break;
    default:
        subOf(L)[4] = 5;
        trace.info(msgI0897fa50);
        break;
    }
    if (strOf(L).length()) {
        subOf(L)[4] = 0;
        trace.info(msgJ0897fa50);
    }
    trace.info(msgK0897fa50);
    res = find42H(*(void **)(self + 0x4e4), &a, &b);
    trace.info(msgL0897fa50, res);
    ((Fn42H) * (int *)(*(char **)self + 0xdc))(self, &res, L);
    dtor42H(L);
}
