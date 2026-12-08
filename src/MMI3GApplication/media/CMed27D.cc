/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN3RowC1Ev=0x08f5b518 _ZN3RowD1Ev=0x08f5b550 _ZN7VariantD1Ev=0x08305d40 */
#include "CHBTrace.h"

struct Variant {
    char v[8];
    ~Variant() __asm__("FUN_08305d40");
    long long toInt64() const __asm__("FUN_083290cc");
    unsigned toUInt() const __asm__("FUN_083290aa");
    int toInt() const __asm__("FUN_08329088");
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

struct Peer087a8bac {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};

extern const CHBTraceInfo trace087a8bac __asm__("d_09cf966c");
extern const char s087a8bacA[] __asm__("s_09604a7c");
extern const char s087a8bacB[] __asm__("s_09604108");

struct Cls087a8bac {
    void f(ResultSet *rs) __asm__("FUN_087a8bac");
    int g5970(const unsigned *a) __asm__("FUN_087a5970");
    void g792c(long long id, const unsigned *a, const int *b, int c, int *d) __asm__("FUN_087a792c");
    void g869c(const unsigned long long &id, const unsigned &a, int c, const int &b, int d, int *p, int one) __asm__("FUN_087a869c");

    char m_pad0[52];
    Peer087a8bac *m_52;
    Peer087a8bac *m_56;
    char m_pad60[4];
    char m_64[40];
    int m_104;
};

void Cls087a8bac::f(ResultSet *rs)
{
    CHBTrace trace(&trace087a8bac);
    unsigned n = rs->count();
    trace.info(s087a8bacA, n);
    if (n) {
        Row row;
        rs->row(0, row);
        long long id = row.get(0).toInt64();
        unsigned a = row.get(1).toUInt();
        int c = 0;
        if (row.get(2).toUInt())
            c = 1;
        int b = row.get(3).toInt();
        int d = 0;
        if (row.get(4).toUInt())
            d = 1;
        int *q = (int *)m_64;
        q[10] = g5970(&a);
        if (m_56 == (Peer087a8bac *)rs)
            g792c(id, &a, &b, c, (int *)(m_64 + 40));
        else
            g869c(id, a, c, b, d, (int *)(m_64 + 40), 1);
    } else
        trace.info(s087a8bacB);
    if (m_56 == (Peer087a8bac *)rs) {
        m_56->v4();
        m_56 = 0;
    } else {
        m_52->v4();
        m_52 = 0;
    }
}
