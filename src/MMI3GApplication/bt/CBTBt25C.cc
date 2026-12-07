/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct Ent25 {
    int key;
    char *name;
};

struct List25 {
    int count;
    Ent25 *at(int i) __asm__("FUN_08985708");
    void remove(int a, int b) __asm__("FUN_089890a8");
};

extern const CHBTraceInfo trace089894dc __asm__("d_09d06b70");
extern const char msg089894dc[] __asm__("s_096fd200");

void f089894dc(int self, List25 *l, const int *key) __asm__("FUN_089894dc");

void f089894dc(int self, List25 *l, const int *key)
{
    CHBTrace trace(&trace089894dc);
    for (int i = 0; i < l->count; i++) {
        if (l->at(i)->key == *key) {
            if (trace.isEnabled(64))
                trace.debug(msg089894dc, l->at(i)->name + 17);
            l->remove(i, i);
            break;
        }
    }
}
