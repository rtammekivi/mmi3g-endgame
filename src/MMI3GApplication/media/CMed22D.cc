/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t087cc30c __asm__("d_09cfa2c4");
extern const char s0_087cc30c[] __asm__("s_09624da0");
extern const char s1_087cc30c[] __asm__("s_09624dd8");
extern const char s2_087cc30c[] __asm__("s_09624e28");
extern const char s3_087cc30c[] __asm__("s_09624e64");

struct Obj087cc30c {
    char m_pad[4];
};

struct Ref087cc30c {
    Obj087cc30c *m_0;
    int m_4;
};

struct A087cc30c {
    int check() __asm__("FUN_087cda44");
};

struct B087cc30c {
    int get() __asm__("FUN_087937b0");
    void put(int a) __asm__("FUN_087ce718");
};

struct Cls087cc30c {
    void f() __asm__("FUN_087cc30c");
    void g() __asm__("FUN_087cc190");

    char m_pad0[28];
    int m_1c;
    Ref087cc30c *m_20;
    char m_pad24[0x50 - 0x24];
    A087cc30c m_50;
    char m_pad51[0x98 - 0x51];
    B087cc30c m_98;
    char m_pad99[0x130 - 0x99];
    int m_130;
    int m_134;
};

typedef void (*Fn087cc30c)(Obj087cc30c *, int);

void Cls087cc30c::f()
{
    CHBTrace trace(&t087cc30c);
    if (m_20->m_4 == 0 && !m_50.check()) {
        int v = m_98.get();
        if (!v) {
            if (m_130 != 0) {
                if (m_1c) {
                    trace.info(s0_087cc30c);
                    m_130 = v;
                    m_98.put(m_1c);
                } else {
                    Obj087cc30c *o = m_20->m_0;
                    char *vt = *(char **)o + 64;
                    (*(Fn087cc30c *)(vt + 8))(o, 0x80000000);
                    trace.error(s1_087cc30c);
                }
            } else if (m_134) {
                trace.info(s2_087cc30c);
                g();
            } else
                trace.info(s3_087cc30c);
        }
    }
}
