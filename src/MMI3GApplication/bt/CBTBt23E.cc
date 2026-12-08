/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i0897f794 __asm__("d_09d0635c");
int look0897f794(void *o, void *p) __asm__("FUN_080949b0");
void post0897f794(void *o, int id) __asm__("FUN_091b39c0");
void clear0897f794(void *o) __asm__("FUN_0897bdd0");

struct Elem0897f794 {
    int a;
    int count;
};

struct List0897f794 {
    int count;
    Elem0897f794 *at(int i) __asm__("FUN_0882c708");
};

struct Other0897f794 {
    char pad[20];
    void *m20;
};

struct S0897f794 {
    void f0897f794(Other0897f794 *other) __asm__("FUN_0897f794");
};

void S0897f794::f0897f794(Other0897f794 *other)
{
    char *self = (char *)this;
    CHBTrace trace(&i0897f794);
    if (look0897f794(other->m20, self + 0xee4)) {
        List0897f794 *list = (List0897f794 *)(self + 0x108);
        int i = 0;
        while (i < list->count) {
            Elem0897f794 *e = list->at(i++);
            e->count++;
        }
        post0897f794(self, 0xc0000008);
    } else if (look0897f794(other->m20, self + 0xff8)) {
        clear0897f794(self + 0x484);
        clear0897f794(self + 0x424);
    }
}
