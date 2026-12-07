/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

typedef void (*Fn)(void *);

extern const CHBTraceInfo t085d4d6c __asm__("d_09ce19e4");
extern const char m085d4d6c[] __asm__("s_0958ddf4");
char *g085d4d6c(void *p) __asm__("FUN_0874feda");
int h085d4d6c(char *p, char *q, int i) __asm__("FUN_08c63968");

struct E085d4d6c {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
};

struct L085d4d6c {
    int m_count;
    int m_capacity;
    E085d4d6c *m_data;
    E085d4d6c m_default;
    E085d4d6c &operator[](int i) __asm__("FUN_085d4a44");
};

void f085d4d6c(char *self) __asm__("FUN_085d4d6c");

void f085d4d6c(char *self)
{
    CHBTrace trace(&t085d4d6c);
    void *o = *(void **)(self + 44);
    if (o) {
        int n = *(int *)(g085d4d6c(o) + 0x1ac);
        if (*(int *)(self + 56) >= n) {
            for (int i = 0; i < n; i++) {
                E085d4d6c &e = (*(L085d4d6c *)(self + 56))[i];
                char *p = g085d4d6c(*(void **)(self + 44));
                e.m_8 = h085d4d6c(p, p + 0x248, i);
                trace.info(m085d4d6c, i, (*(L085d4d6c *)(self + 56))[i].m_8);
            }
            (*(Fn *)(*(int *)self + 64 + 48))(self);
        }
    }
}
