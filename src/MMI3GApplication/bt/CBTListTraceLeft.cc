/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

struct NameList {
    int m_count;
    int m_cap;
    CHBString *m_d;
    CHBString m_dflt;
    CHBString *at(int i) __asm__("FUN_080643b4");
};

typedef void (*ListVFn)(char *, NameList *, const int &);

extern const CHBTraceInfo trace0897eac8 __asm__("d_09d06188");
extern const char msg0897eac8[] __asm__("s_096f5dbc");
void f0897eac8(char *self) __asm__("FUN_0897eac8");
void f0897eac8(char *self)
{
    CHBTrace trace(&trace0897eac8);
    NameList *l = (NameList *)(self + 0x198);
    for (int i = 0; i < l->m_count; i++) {
        if (trace.isEnabled(64))
            trace.debug(msg0897eac8, l->at(i)->c_str());
    }
    ((ListVFn)(*(int **)self)[0x114 / 4])(self, l, 0);
}

struct KeyList {
    int m_count;
};
int *keyAt(KeyList *l, int i) __asm__("FUN_080a0610");
int *valAt(void *l, int i) __asm__("FUN_084ab284");
extern const CHBTraceInfo trace0897e6e8 __asm__("d_09d060a4");
int f0897e6e8(char *self, int key) __asm__("FUN_0897e6e8");
int f0897e6e8(char *self, int key)
{
    CHBTrace trace(&trace0897e6e8);
    char *o = *(char **)(*(char **)(self + 0x4e4) + 20);
    int state = *(int *)(o + 0x194);
    char *base = o + 0x9c;
    if (state == 2) {
        for (int i = 0; i < ((KeyList *)base)->m_count; i++) {
            if (*keyAt((KeyList *)base, i) == key)
                return *valAt(base + 16, i);
        }
    }
    return 0;
}
