/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10IntList42CC1Ev=0x080642b0 _ZN10IntList42CD1Ev=0x0804d4b0 */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0898825c __asm__("d_09d06a38");
extern const char msgA0898825c[] __asm__("s_096fc7bc");
extern const char msgB0898825c[] __asm__("s_096fc7d8");
extern const char msgC0898825c[] __asm__("s_096fc7e8");
extern const char msgD0898825c[] __asm__("s_096fc7f8");
extern const char msgE0898825c[] __asm__("s_096fc814");
extern const char msgF0898825c[] __asm__("s_096fc830");
extern const char msgG0898825c[] __asm__("s_096fc84c");
extern const char msgH0898825c[] __asm__("s_096fc868");

struct IntList42C {
    IntList42C() __asm__("FUN_080642b0");
    ~IntList42C() __asm__("FUN_0804d4b0");
    int m_count;
    int m_[3];
};

static inline char *base42C(char *self)
{
    char *q = *(char **)(self + 28) + 0xaac;
    return q;
}
static inline char *st42C(char *self)
{
    char *a = base42C(self);
    char *q = a + 0x13c;
    return q;
}

void slot42C(char *self, char *slot, IntList42C *l) __asm__("FUN_0898811c");
void flush42C(char *self, IntList42C *l) __asm__("FUN_089881b0");

void f0898825c(char *self, const int *arg) __asm__("FUN_0898825c");
void f0898825c(char *self, const int *arg)
{
    CHBTrace trace(&trace0898825c);
    IntList42C list;
    trace.info(msgA0898825c, *arg);
    if (*(int *)(st42C(self) + 24) == 2) {
        trace.info(msgB0898825c);
        slot42C(self, base42C(self) + 0x70, &list);
    }
    if (*(int *)(st42C(self) + 28) == 2) {
        trace.info(msgC0898825c);
        slot42C(self, base42C(self) + 0x94, &list);
    }
    if (*(int *)(st42C(self) + 32) == 2) {
        trace.info(msgD0898825c);
        slot42C(self, base42C(self) + 0xb8, &list);
    }
    if (*(int *)(st42C(self) + 36) == 2) {
        trace.info(msgE0898825c);
        slot42C(self, base42C(self) + 0xdc, &list);
    }
    if (*(int *)(st42C(self) + 40) == 2) {
        trace.info(msgF0898825c);
        slot42C(self, base42C(self) + 0x100, &list);
    }
    if (*(int *)(st42C(self) + 44) == 2) {
        trace.info(msgG0898825c);
        slot42C(self, base42C(self) + 0x124, &list);
    }
    if (list.m_count > 0)
        flush42C(self, &list);
    else
        trace.info(msgH0898825c);
}
