/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN3RowC1Ev=0x08f5b518 _ZN3RowD1Ev=0x08f5b550 _ZN7VariantD1Ev=0x08305d40 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

struct Variant {
    char v[8];
    ~Variant() __asm__("FUN_08305d40");
    unsigned long long toUInt64() const __asm__("FUN_0832914c");
};

struct Row {
    char r[12];
    Row() __asm__("FUN_08f5b518");
    ~Row() __asm__("FUN_08f5b550");
    Variant get(int col) const __asm__("FUN_08f5b5a8");
};

struct Status {
    char s[4];
    Status(const Status &);
};

struct ResultSet {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned count();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual Status row(unsigned i, Row &r);
};

struct Ent087b51a0 {
    char m_0[32];
    unsigned long long m_32;
    char m_40[64];
};

struct Lst087b51a0 {
    int m_count;
    Ent087b51a0 *at(int i) __asm__("FUN_087b2c68");
};

extern const CHBTraceInfo trace087b51a0 __asm__("d_09cf9c78");
extern const char s087b51a0A[] __asm__("s_0960d014");
extern const char s087b51a0B[] __asm__("s_0960d040");
extern const char s087b51a0C[] __asm__("s_0960d078");
extern const char s087b51a0D[] __asm__("s_0960d0b4");
extern const long long g087b51a0 __asm__("d_0960d0c4");

struct Sub087b51a0 {
    int h(long long a, int b, int c, const CHBString &s, int d, int e, int f, int g, int h, int i)
        __asm__("FUN_087b4d90");
};

void obj087b51a0(void *o) __asm__("FUN_0877ea5c");

struct Cls087b51a0 {
    void f(int unused, ResultSet *rs) __asm__("FUN_087b51a0");

    char m_0[32];
    Lst087b51a0 m_32;
    char m_pad36[0xa4 - 36];
    Sub087b51a0 m_a4;
    char m_pad_a5[0xdc - 0xa5];
    void *m_dc;
};

void Cls087b51a0::f(int unused, ResultSet *rs)
{
    CHBTrace trace(&trace087b51a0);
    int n = rs->count();
    int ok = 1;
    if (n > 0) {
        Row row;
        if (trace.isEnabled(8)) {
            for (int i = 0; i < n; i++) {
                rs->row(i, row);
                trace.info(s087b51a0A, i, row.get(0).toUInt64());
            }
        }
        for (int j = 0; j < m_32.m_count; j++) {
            int found = 0;
            for (int k = 0; k < n; k++) {
                rs->row(k, row);
                if (m_32.at(j)->m_32 == 0 || m_32.at(j)->m_32 == row.get(0).toUInt64()) {
                    trace.info(s087b51a0B, m_32.at(j)->m_32);
                    found = 1;
                }
            }
            if (found != 1) {
                trace.info(s087b51a0C, m_32.at(j)->m_32);
                ok = 0;
            }
        }
    } else
        ok = 0;
    if (!ok) {
        m_a4.h(g087b51a0, 0, -1, CHBString(s087b51a0D), ok, -1, ok, ok, ok, -1);
    } else {
        *(int *)((char *)this + 124 + 24) = 1;
        obj087b51a0(m_dc);
    }
}
