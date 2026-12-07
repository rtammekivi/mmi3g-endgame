/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

typedef void (*Fn)(void *, int *, int);

extern const CHBTraceInfo t085d4e2c __asm__("d_09ce1b88");
extern const char m085d4e2ca[] __asm__("s_0958de08");
extern const char m085d4e2cb[] __asm__("s_0958de4c");
extern const char m085d4e2cc[] __asm__("s_0958de9c");
extern const char m085d4e2cd[] __asm__("s_0958ded8");

struct E085d4e2c {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
};

struct L085d4e2c {
    int m_count;
    int m_capacity;
    E085d4e2c *m_data;
    E085d4e2c m_default;
    E085d4e2c &operator[](int i) __asm__("FUN_085d4a44");
};

void f085d4e2c(char *self) __asm__("FUN_085d4e2c");

void f085d4e2c(char *self)
{
    CHBTrace trace(&t085d4e2c);
    int index = (unsigned char)self[88] - 1;
    if (index >= 0) {
        int *p = (int *)(self + 124);
        if ((p[6] == p[7] && p[6] != 0) || ((*(L085d4e2c *)(self + 56))[index].m_4 == 4 && (*(L085d4e2c *)(self + 56))[index].m_10 == 3) || (*(L085d4e2c *)(self + 56))[index].m_4 == 7 ||
            (*(L085d4e2c *)(self + 56))[index].m_4 == 0 || (*(L085d4e2c *)(self + 56))[index].m_4 == 6) {
            trace.info(m085d4e2ca, index);
            *(int *)(self + 0x134) = 1;
            int arg;
            void *o = *(void **)(self + 8);
            int vt = *(int *)o;
            arg = index;
            (*(Fn *)(vt + 20))(o, &arg, 0);
        } else {
            trace.info(m085d4e2cb);
            E085d4e2c &a = (*(L085d4e2c *)(self + 56))[index];
            E085d4e2c &b = (*(L085d4e2c *)(self + 56))[index];
            trace.info(m085d4e2cc, a.m_4, b.m_10);
        }
    } else {
        trace.info(m085d4e2cd);
    }
}
