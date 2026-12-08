/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN3RowC1Ev=0x08f5b518 _ZN3RowD1Ev=0x08f5b550 _ZN7VariantC1Ev=0x08328cc4 _ZN7VariantD1Ev=0x08305d40 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11Key087a60d0C1Ev=0x09077a40 _ZN11Key087a60d0D1Ev=0x087743ec */
#include "CHBString.h"
#include "CHBTrace.h"

struct Variant {
    char v[8];
    Variant() __asm__("FUN_08328cc4");
    ~Variant() __asm__("FUN_08305d40");
    Variant &operator=(const Variant &v) __asm__("FUN_0832900c");
    long long toInt64() const __asm__("FUN_083290cc");
    unsigned long long toUInt64() const __asm__("FUN_0832914c");
    unsigned toUInt() const __asm__("FUN_083290aa");
    CHBString toString() const __asm__("FUN_08329238");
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

extern const CHBTraceInfo trace087cd8fc __asm__("d_09cfa384");
extern const char s087cd8fca[] __asm__("s_09625d70");
extern const char s087cd8fcb[] __asm__("s_09625d9c");
extern const char s087cd8fcc[] __asm__("s_09625e14");
extern const char s087cd8fcd[] __asm__("s_09625b8c");

struct Cls087cd8fc {
    void f(int *p, ResultSet *rs) __asm__("FUN_087cd8fc");

    char m_pad0[16];
    ResultSet *m_16;
    char m_pad20[44];
    int m_64;
    int m_68;
};

void Cls087cd8fc::f(int *p, ResultSet *rs)
{
    CHBTrace trace(&trace087cd8fc);
    char *self = (char *)this;
    if ((rs == m_16) & (rs != 0)) {
        if (*p == 0) {
            if (rs->count()) {
                Row row;
                Variant v;
                rs->row(0, row);
                v = row.get(0);
                m_68 = v.toUInt();
                trace.info(s087cd8fca, m_68);
                (*(void (**)(void *, int))(*(char **)self + 80))(self, 1);
            } else {
                trace.error(s087cd8fcb);
                (*(void (**)(void *, int))(*(char **)self + 80))(self, 2);
            }
        } else {
            trace.error(s087cd8fcc, *p);
            (*(void (**)(void *, int))(*(char **)self + 80))(self, 2);
        }
    } else
        trace.error(s087cd8fcd);
}

extern const CHBTraceInfo trace087cd298 __asm__("d_09cfa3f0");
extern const char s087cd298a[] __asm__("s_09625ae8");
extern const char s087cd298b[] __asm__("s_09625b20");
extern const char s087cd298c[] __asm__("s_09625b4c");
extern const char s087cd298d[] __asm__("s_09625b8c");

struct Cls087cd298 {
    void f(int *p, ResultSet *rs) __asm__("FUN_087cd298");

    char m_pad0[16];
    ResultSet *m_16;
    int m_20;
    int m_24;
    CHBString m_28;
};

void Cls087cd298::f(int *p, ResultSet *rs)
{
    CHBTrace trace(&trace087cd298);
    char *self = (char *)this;
    if ((rs == m_16) & (rs != 0)) {
        if (*p == 0) {
            if (rs->count()) {
                Row row;
                Variant v;
                rs->row(0, row);
                v = row.get(1);
                m_28 = v.toString();
                if (trace.isEnabled(64))
                    trace.debug(s087cd298a, m_20, m_24, m_28.c_str());
            } else
                trace.warning(s087cd298b, m_20, m_24);
            (*(void (**)(void *, int))(*(char **)self + 80))(self, 1);
        } else {
            trace.error(s087cd298c, *p);
            (*(void (**)(void *, int))(*(char **)self + 80))(self, 2);
        }
    } else
        trace.error(s087cd298d);
}

class Obj087a15a4 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void *p);
    virtual void v7(unsigned v);
};

extern const CHBTraceInfo trace087a15a4 __asm__("d_09cf9554");
extern const char s087a15a4a[] __asm__("s_0960221c");
extern const char s087a15a4b[] __asm__("s_09602240");
extern const char s087a15a4c[] __asm__("s_09602264");

struct Cls087a15a4 {
    void f(ResultSet *rs) __asm__("FUN_087a15a4");

    char m_pad0[52];
    Obj087a15a4 *m_obj;
    char m_pad56[0x1dc - 56];
    int m_1dc;
    char m_1e0[4];
};

void Cls087a15a4::f(ResultSet *rs)
{
    CHBTrace trace(&trace087a15a4);
    Row row;
    rs->row(0, row);
    unsigned a = row.get(0).toUInt();
    m_obj->v7(a);
    unsigned b = row.get(1).toUInt();
    unsigned c = row.get(2).toUInt();
    unsigned ok = (b == 1) & (c == 1);
    if (ok) {
        trace.info(s087a15a4a);
        m_1dc = 1;
    } else {
        trace.info(s087a15a4b);
        m_1dc = 0;
    }
    m_obj->v6(m_1e0);
    if (trace.isEnabled(64))
        trace.debug(s087a15a4c, row.get(0).toUInt());
}

class Qry087d24d8 {
public:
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
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void done(const long long &key, const CHBString &name);
};

extern const CHBTraceInfo trace087d24d8 __asm__("d_09cfa510");
extern const char s087d24d8a[] __asm__("s_09628098");
extern const char s087d24d8b[] __asm__("s_09627fa4");
extern const char s087d24d8c[] __asm__("s_096280b4");

struct Sub087d24d8 {
    char m_pad0[52];
    Qry087d24d8 *m_q;
};

struct Cls087d24d8 {
    void f() __asm__("FUN_087d24d8");

    char m_pad0[52];
    Qry087d24d8 *m_52;
};

void Cls087d24d8::f()
{
    CHBTrace trace(&trace087d24d8);
    Sub087d24d8 *sub = (Sub087d24d8 *)((char *)this + 0x13c);
    if (!sub->m_q) {
        trace.error(s087d24d8a);
        return;
    }
    unsigned n = sub->m_q->count();
    long long key = 0;
    CHBString name(s087d24d8b);
    if (n) {
        Row row;
        Variant v;
        sub->m_q->row(0, row);
        v = row.get(0);
        key = v.toInt64();
        v = row.get(1);
        name = v.toString();
    } else
        trace.warning(s087d24d8c);
    m_52->done(key, name);
}

extern const CHBTraceInfo trace087b87cc __asm__("d_09cf9f34");
extern const char s087b87cca[] __asm__("s_096102d8");
extern const char s087b87ccb[] __asm__("s_096102f0");
extern const char s087b87ccc[] __asm__("s_09610308");

struct Cls087b87cc {
    void f(ResultSet *rs) __asm__("FUN_087b87cc");
    void g(void *p) __asm__("FUN_0879cea0");

    char m_pad0[0x4a8];
    ResultSet *m_4a8;
};

void Cls087b87cc::f(ResultSet *rs)
{
    CHBTrace trace(&trace087b87cc);
    if ((rs == m_4a8) & (rs != 0)) {
        unsigned n = rs->count();
        if (n) {
            Row row;
            Variant v;
            for (unsigned i = 0; i < n; i++) {
                rs->row(i, row);
                v = row.get(0);
                if (trace.isEnabled(64))
                    trace.debug(s087b87cca, v.toUInt64());
                rs->row(i, row);
                v = row.get(1);
                if (trace.isEnabled(64))
                    trace.debug(s087b87ccb, v.toUInt64());
            }
        } else
            trace.info(s087b87ccc);
        g(&m_4a8);
    }
}

extern const CHBTraceInfo trace087b84e8 __asm__("d_09cf9fc4");
extern const char s087b84e8a[] __asm__("s_0960fe54");
extern const char s087b84e8b[] __asm__("s_096101b8");
extern const char s087b84e8c[] __asm__("s_096101e0");

struct Sub087b84e8 {
    char m_pad0[32];
    Qry087d24d8 *m_32;
};

struct Cls087b84e8 {
    void f(Qry087d24d8 *rs) __asm__("FUN_087b84e8");
    void g(void *p) __asm__("FUN_0879cea0");

    char m_pad0[0x3a0];
    int m_3a0;
    char m_pad3a4[0x40c - 0x3a4];
    Qry087d24d8 *m_40c;
    char m_pad410[0x47c - 0x410];
    Sub087b84e8 m_sub;
};

void Cls087b84e8::f(Qry087d24d8 *rs)
{
    CHBTrace trace(&trace087b84e8);
    if ((rs == m_sub.m_32) & (rs != 0)) {
        unsigned n = m_sub.m_32->count();
        long long key = 0;
        CHBString name(s087b84e8a);
        if (n) {
            Row row;
            Variant v;
            m_sub.m_32->row(0, row);
            v = row.get(0);
            key = v.toInt64();
            v = row.get(1);
            name = v.toString();
        } else
            trace.warning(s087b84e8b);
        m_40c->done(key, name);
        m_3a0 = 0;
        g(&m_sub.m_32);
    } else
        trace.error(s087b84e8c);
}

class Obj087a1418 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(int a);
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18(unsigned a);
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26(void *p);
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual int *v34();
};

extern const CHBTraceInfo trace087a1418 __asm__("d_09cf9560");
extern const char s087a1418a[] __asm__("s_09602190");
extern const char s087a1418b[] __asm__("s_096021c4");
extern const char s087a1418c[] __asm__("s_096021f8");

struct Sub087a1418 {
    char m_pad0[24];
    int m_24;
    char m_pad28[4];
    int m_32;
};

struct Cls087a1418 {
    void f(ResultSet *rs) __asm__("FUN_087a1418");
    void g(void *p) __asm__("FUN_0879cea0");

    char m_pad0[52];
    Obj087a1418 *m_obj;
    char m_pad56[0xf0 - 56];
    int m_f0;
    char m_pad_f4[0x18c - 0xf4];
    char m_18c[0x1bc - 0x18c];
    Sub087a1418 m_sub;
};

void Cls087a1418::f(ResultSet *rs)
{
    CHBTrace trace(&trace087a1418);
    Sub087a1418 *sub = &m_sub;
    sub->m_24 = 0;
    if (rs->count()) {
        Row row;
        rs->row(0, row);
        unsigned long long a = row.get(0).toUInt64();
        unsigned long long b = row.get(1).toUInt64();
        trace.info(s087a1418a, a, b);
        if (a > 0) {
            if (a == b)
                sub->m_24 = 1;
        } else
            trace.warning(s087a1418b);
    } else
        trace.warning(s087a1418c);
    g(m_18c);
    if (m_f0 == 1) {
        char *q = (char *)&m_sub;
        __asm__("" : "+r"(q));
        *(int *)(q + 32) = *(int *)(q + 24);
        m_obj->v18(0xc0000005);
        m_obj->v7(*m_obj->v34());
    }
    m_obj->v26(&m_sub.m_24);
}

extern const CHBTraceInfo trace087a4130 __asm__("d_09cf956c");
extern const char s087a4130a[] __asm__("s_0960318c");
extern const char s087a4130b[] __asm__("s_096031f4");

struct Sub087a4130 {
    char m_pad0[20];
    unsigned long long m_20;
    unsigned long long m_28;
    unsigned long long m_36;
    unsigned long long m_44;
    unsigned long long m_52;
};

struct Cls087a4130 {
    void f(ResultSet *rs) __asm__("FUN_087a4130");
    void g(void *p) __asm__("FUN_0879cea0");
    void h() __asm__("FUN_087a3a90");

    char m_pad0[0x17c];
    Sub087a4130 m_sub;
};

void Cls087a4130::f(ResultSet *rs)
{
    CHBTrace trace(&trace087a4130);
    if (rs->count()) {
        Row row;
        rs->row(0, row);
        m_sub.m_20 = row.get(0).toUInt64();
        m_sub.m_28 = row.get(1).toUInt64();
        m_sub.m_36 = row.get(2).toUInt64();
        m_sub.m_44 = row.get(3).toUInt64();
        m_sub.m_52 = row.get(4).toUInt64();
        trace.info(s087a4130a, m_sub.m_20, m_sub.m_28, m_sub.m_36, m_sub.m_44, m_sub.m_52);
    } else
        trace.warning(s087a4130b);
    g((char *)this + 0x188);
    h();
}

extern const CHBTraceInfo trace087a8020 __asm__("d_09cf96cc");
extern const char s087a8020a[] __asm__("s_096046dc");
extern const char s087a8020b[] __asm__("s_096046f4");
extern const char s087a8020c[] __asm__("s_0960471c");

class Rs087a8020 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void release();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned count();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual Status row(unsigned i, Row &r);
};

struct Sub087a8020 {
    int m_0;
    int m_4;
    int m_8;
    long long m_12;
    int m_20;
    int m_24;
    int m_28;
};

struct Cls087a8020 {
    void f() __asm__("FUN_087a8020");
    void a(void *p, void *q, const int &k) __asm__("FUN_087a7e44");
    void b(const unsigned long long &v) __asm__("FUN_087a6b44");

    char m_pad0[32];
    Rs087a8020 *m_32;
    char m_pad36[64 - 36];
    Sub087a8020 m_sub;
};

void Cls087a8020::f()
{
    CHBTrace trace(&trace087a8020);
    trace.info(s087a8020a);
    if (m_32->count()) {
        Row row;
        m_32->row(0, row);
        unsigned u = row.get(0).toUInt();
        trace.info(s087a8020b, u);
        if (m_sub.m_24 == u && m_sub.m_20 == m_sub.m_28) {
            a(&m_sub.m_4, &m_sub.m_12, 1);
            b(m_sub.m_12);
        } else if (u == 0 && m_sub.m_28 == 0) {
            a(&m_sub.m_4, &m_sub.m_12, 0);
            b(m_sub.m_12);
        } else {
            a(&m_sub.m_4, &m_sub.m_12, 2);
            b(m_sub.m_12);
        }
    } else
        trace.warning(s087a8020c);
    m_32->release();
    m_32 = 0;
}

extern const CHBTraceInfo trace087a82f0 __asm__("d_09cf96e4");
extern const char s087a82f0a[] __asm__("s_096047b0");
extern const char s087a82f0b[] __asm__("s_096047c8");
extern const char s087a82f0c[] __asm__("s_096047f4");

struct Sub087a82f0 {
    int m_0;
    long long m_4 __attribute__((aligned(4)));
    long long m_12 __attribute__((aligned(4)));
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
};

struct Cls087a82f0 {
    void f() __asm__("FUN_087a82f0");
    void a(void *p, void *q, const int &k) __asm__("FUN_087a7e44");
    void b(const unsigned long long &v) __asm__("FUN_087a6b44");
    void c(const unsigned long long &v) __asm__("FUN_087a727c");

    char m_pad0[28];
    Rs087a8020 *m_28;
    char m_pad32[64 - 32];
    Sub087a82f0 m_sub;
};

void Cls087a82f0::f()
{
    CHBTrace trace(&trace087a82f0);
    trace.info(s087a82f0a);
    if (m_28->count()) {
        Row row;
        m_28->row(0, row);
        m_sub.m_28 = row.get(0).toUInt();
        unsigned u = row.get(1).toUInt();
        if (m_sub.m_40)
            m_sub.m_20 = u;
        trace.info(s087a82f0b, m_sub.m_28, m_sub.m_20);
        if (m_sub.m_28 != 0 && m_sub.m_28 != m_sub.m_20) {
            a(&m_sub.m_4, &m_sub.m_12, 2);
            b(m_sub.m_12);
        } else if (m_sub.m_24) {
            c(m_sub.m_4);
        } else {
            a(&m_sub.m_4, &m_sub.m_12, m_sub.m_28 != 0);
            b(m_sub.m_12);
        }
    } else
        trace.warning(s087a82f0c);
    m_28->release();
    m_28 = 0;
}

extern const CHBTraceInfo trace087a7584 __asm__("d_09cf96fc");
extern const char s087a7584a[] __asm__("s_09604420");
extern const char s087a7584b[] __asm__("s_09604430");
extern const char s087a7584c[] __asm__("s_096042ec");

struct Sub087a7584 {
    int m_0;
    long long m_4 __attribute__((aligned(4)));
    long long m_12 __attribute__((aligned(4)));
    int m_20;
    int m_24;
    int m_28;
};

struct Cls087a7584 {
    void f() __asm__("FUN_087a7584");
    void b(const unsigned long long &v) __asm__("FUN_087a6b44");
    void c(const unsigned long long &v) __asm__("FUN_087a727c");
    void d(const unsigned long long &v) __asm__("FUN_087a73f0");

    char m_pad0[24];
    Rs087a8020 *m_24;
    char m_pad28[64 - 28];
    Sub087a7584 m_sub;
};

void Cls087a7584::f()
{
    CHBTrace trace(&trace087a7584);
    trace.info(s087a7584a);
    if (m_24->count()) {
        Row row;
        m_24->row(0, row);
        m_sub.m_24 = row.get(0).toUInt();
        m_sub.m_20 = row.get(1).toUInt();
        m_sub.m_12 = row.get(2).toUInt64();
        trace.info(s087a7584b, m_sub.m_24, m_sub.m_20, m_sub.m_12);
        if (m_sub.m_24 == 0 && m_sub.m_20 == 0) {
            m_24->release();
            m_24 = 0;
            b(m_sub.m_12);
            return;
        }
        if (m_sub.m_20 == 0) {
            m_sub.m_28 = 0;
            c(m_sub.m_4);
        } else
            d(m_sub.m_4);
    } else
        trace.warning(s087a7584c);
    m_24->release();
    m_24 = 0;
}

extern const CHBTraceInfo trace087a60d0 __asm__("d_09cf9684");
extern const char s087a60d0a[] __asm__("s_096040e8");
extern const char s087a60d0b[] __asm__("s_09604108");

struct Key087a60d0 {
    long long m_id __attribute__((aligned(4)));
    CHBString m_s8;
    CHBString m_s12;
    int m_16;
    int m_20;
    int m_24;
    Key087a60d0();
    ~Key087a60d0();
};

struct Cls087a60d0 {
    char m_pad0[4];
    void *m_4;
    char m_pad8[8];
    Rs087a8020 *m_16;
};

void fn087a60d0(Cls087a60d0 *self, ResultSet *rs) __asm__("FUN_087a60d0");
void use087a60d0(void *p, Key087a60d0 *k) __asm__("FUN_087786b4");

void fn087a60d0(Cls087a60d0 *self, ResultSet *rs)
{
    CHBTrace trace(&trace087a60d0);
    unsigned n = rs->count();
    trace.info(s087a60d0a, n);
    if (n) {
        Row row;
        for (unsigned i = 0; i < n; i++) {
            rs->row(i, row);
            Key087a60d0 key;
            key.m_s8 = row.get(0).toString();
            key.m_s12 = row.get(1).toString();
            key.m_16 = row.get(2).toUInt();
            key.m_id = row.get(3).toInt64();
            use087a60d0(self->m_4, &key);
        }
    } else
        trace.info(s087a60d0b);
    self->m_16->release();
    self->m_16 = 0;
}

extern const CHBTraceInfo trace087b30f0 __asm__("d_09cf9c3c");
extern const char s087b30f0a[] __asm__("s_0960c680");
extern const char s087b30f0b[] __asm__("s_0960c6e0");
extern const char s087b30f0c[] __asm__("s_0960c71c");

struct E12087b30f0 {
    long long m_0 __attribute__((aligned(4)));
    int m_8;
};

struct L12087b30f0 {
    int m_count;
    int m_cap;
    E12087b30f0 *m_d;
    E12087b30f0 m_dflt;
    E12087b30f0 *at(int i) __asm__("FUN_08777c78");
};

struct El087b30f0 {
    long long m_0 __attribute__((aligned(4)));
    char m_pad8[16];
    long long m_24 __attribute__((aligned(4)));
    long long m_32 __attribute__((aligned(4)));
    char m_pad40[24];
    L12087b30f0 m_64;
};

struct Lst087b30f0 {
    int m_count;
    El087b30f0 *at(int i) __asm__("FUN_087b2c68");
};

struct Cls087b30f0 {
    void f(int *p, ResultSet *rs) __asm__("FUN_087b30f0");

    char m_pad0[32];
    Lst087b30f0 m_lst;
    char m_pad36[124 - 36];
    char m_124[24];
    int m_148;
    char m_pad152[0xdc - 152];
};

void fn087b30f0(char *self0, int *p, ResultSet *rs) __asm__("FUN_087b30f0");
void use087b30f0(void *p) __asm__("FUN_0877ea5c");

static inline int cnt087b30f0(L12087b30f0 *l) { return l->m_count; }

void fn087b30f0(char *self0, int *p, ResultSet *rs)
{
    register char *self __asm__("r12") = self0;
    __asm__("" : "+r"(self));
    CHBTrace trace(&trace087b30f0);
    trace.warning(s087b30f0a);
    long long key = 0;
    int bad = *p != 0;
    __asm__("" : "+r"(bad));
    if (bad)
        trace.error(s087b30f0b);
    else if (rs->count()) {
        Row row;
        rs->row(0, row);
        key = row.get(0).toInt64();
    }
    Lst087b30f0 *l;
    for (int i = 0; l = (Lst087b30f0 *)(self + 32), i < *(int *)(self + 32); i++) {
        if (l->at(i)->m_0 == key) {
            trace.info(s087b30f0c, l->at(i)->m_0);
            l->at(i)->m_32 = 0;
        } else {
            l->at(i)->m_24 = 0;
            l->at(i)->m_32 = 0;
            for (int j = 0; j < cnt087b30f0(&((Lst087b30f0 *)(self + 32))->at(i)->m_64);)
                ((Lst087b30f0 *)(self + 32))->at(i)->m_64.at(j++)->m_0 = 0;
        }
    }
    *(int *)(self + 124 + 24) = 1;
    use087b30f0(*(void **)(self + 0xdc));
}
