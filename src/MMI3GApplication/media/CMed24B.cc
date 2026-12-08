/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN3RowC1Ev=0x08f5b518 _ZN3RowD1Ev=0x08f5b550 _ZN7VariantC1Ev=0x08328cc4 _ZN7VariantD1Ev=0x08305d40 */
#include "CHBTrace.h"

struct String {
    char *p;
};

struct Variant {
    char v[8];
    Variant() __asm__("FUN_08328cc4");
    ~Variant() __asm__("FUN_08305d40");
    Variant &operator=(const Variant &v) __asm__("FUN_0832900c");
    long long toInt64() const __asm__("FUN_083290cc");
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

struct Sink087b8398 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual int put(const int &a, const unsigned &b);
};

extern const CHBTraceInfo trace087b8398 __asm__("d_09cfa108");
extern const char s087b8398a[] __asm__("s_09610128");
extern const char s087b8398b[] __asm__("s_09610154");

struct Cls087b8398 {
    void f(ResultSet *rs) __asm__("FUN_087b8398");
    void g(void *p) __asm__("FUN_0879cea0");

    char m_pad0[0x300];
    Sink087b8398 *m_300;
    char m_pad304[0x364 - 0x304];
    int m_364;
    int m_368;
    char m_pad36c[0x47c - 0x36c];
    struct {
        int m_0, m_4, m_8, m_12, m_16;
        ResultSet *m_20;
    } m_sub;
};

void Cls087b8398::f(ResultSet *rs)
{
    CHBTrace trace(&trace087b8398);
    if (m_sub.m_20 == rs && m_sub.m_20) {
        trace.info(s087b8398a);
        if (m_sub.m_20->count()) {
            Row row;
            Variant v;
            m_sub.m_20->row(0, row);
            v = row.get(0);
            int n = v.toInt64();
            int t = m_364 + n - m_368 - 1;
            m_368 = m_368 * 2 + 1;
            m_364 = t;
            if (t < 0) {
                m_368 += t;
                m_364 = 0;
            }
        }
        if (m_300) {
            m_sub.m_8 = m_300->put(m_364, m_368);
        }
        g(&m_sub.m_20);
    } else
        trace.error(s087b8398b);
}

extern const CHBTraceInfo trace087b8244 __asm__("d_09cfa114");
extern const char s087b8244a[] __asm__("s_096100b4");
extern const char s087b8244b[] __asm__("s_096100dc");

struct Cls087b8244 {
    void f(ResultSet *rs) __asm__("FUN_087b8244");
    void g(void *p) __asm__("FUN_0879cea0");

    char m_pad0[0x300];
    Sink087b8398 *m_300;
    char m_pad304[0x35c - 0x304];
    int m_35c;
    int m_360;
    int m_364;
    int m_368;
    char m_pad36c[0x47c - 0x36c];
    struct {
        int m_0, m_4, m_8, m_12;
        ResultSet *m_16;
    } m_sub;
};

void Cls087b8244::f(ResultSet *rs)
{
    CHBTrace trace(&trace087b8244);
    if (m_sub.m_16 == rs && m_sub.m_16) {
        trace.info(s087b8244a);
        if (m_sub.m_16->count()) {
            Row row;
            Variant v;
            m_sub.m_16->row(0, row);
            v = row.get(0);
            int n = v.toInt64();
            int t = m_364 + n - m_368 + m_35c - 1;
            m_368 = m_368 * 2 + 1;
            m_364 = t;
            if (t < 0) {
                m_368 += t;
                m_364 = 0;
            }
        }
        if (m_300)
            m_sub.m_8 = m_300->put(m_364, m_368);
        g(&m_sub.m_16);
    } else
        trace.error(s087b8244b);
}
