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

extern const CHBTraceInfo trace087ba5dc __asm__("d_09cf9eec");
extern const char s087ba5dca[] __asm__("s_09610ba8");
extern const char s087ba5dcb[] __asm__("s_09610bc0");
extern const char s087ba5dcc[] __asm__("s_09610bdc");

class Obj087ba5dc {
public:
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
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14(void *p);
};

long long find087ba5dc(char *self, const long long *k) __asm__("FUN_087ba524");
void use087ba5dc(void *a, void *b) __asm__("FUN_087d869c");
void fn087ba5dc(char *self, ResultSet *rs) __asm__("FUN_087ba5dc");

void fn087ba5dc(char *self, ResultSet *rs)
{
    CHBTrace trace(&trace087ba5dc);
    if ((rs == *(ResultSet **)(self + 40)) & (rs != 0)) {
        if (rs->count()) {
            Row row;
            Variant v;
            rs->row(0, row);
            v = row.get(0);
            if (trace.isEnabled(64))
                trace.debug(s087ba5dca, v.toUInt64());
            unsigned long long id = *(unsigned *)(self + 0x418);
            if (id == v.toUInt64()) {
                char *q = self + 0x37c;
                v = row.get(1);
                long long key = *(unsigned *)(self + 0x418);
                long long r = find087ba5dc(self, &key);
                *(long long *)(q + 20) = r;
                trace.info(s087ba5dcb, r);
                unsigned long long u = row.get(2).toUInt64();
                char *p3 = self + 0x3bc;
                unsigned long long m = *(unsigned long long *)(p3 + 40);
                if (m < u)
                    m = u;
                *(unsigned long long *)(p3 + 40) = m;
                Obj087ba5dc *o = *(Obj087ba5dc **)(self + 0x300);
                if (o)
                    o->v14(self + 0x390);
                use087ba5dc(self + 0x1a0, self + 0x390);
            }
        } else
            trace.info(s087ba5dcc);
    }
}

extern const CHBTraceInfo trace087bbb6c __asm__("d_09cfa15c");
extern const char s087bbb6ca[] __asm__("s_09611004");
extern const char s087bbb6cb[] __asm__("s_09610c2c");
extern const char s087bbb6cc[] __asm__("s_09611024");
extern const char s087bbb6cd[] __asm__("s_09611050");
extern const char s087bbb6ce[] __asm__("s_0960fe54");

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

struct List087bbb6c {
    void add(Key087a60d0 *k) __asm__("FUN_08778968");
};

class Cls087bbb6c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void *p);
    void stopQuery(int *cookie) __asm__("FUN_0879cea0");
    void f(ResultSet *rs) __asm__("FUN_087bbb6c");
};

void Cls087bbb6c::f(ResultSet *rs)
{
    CHBTrace trace(&trace087bbb6c);
    char *self = (char *)this;
    char *p = self + 0x47c;
    if (*(ResultSet **)(p + 4) == rs && *(ResultSet **)(p + 4) != 0) {
        trace.info(s087bbb6ca);
        if ((*(ResultSet **)(p + 4))->count()) {
            Row row;
            Variant v;
            CHBString str(s087bbb6ce);
            (*(ResultSet **)(p + 4))->row(0, row);
            v = row.get(0);
            unsigned long long id = v.toUInt64();
            trace.info(s087bbb6cb, id);
            v = row.get(1);
            str = v.toString();
            Key087a60d0 key;
            key.m_id = id;
            key.m_16 = 4;
            key.m_s8 = str;
            key.m_s12 = s087bbb6ce;
            key.m_20 = 0;
            ((List087bbb6c *)(self + 0x41c))->add(&key);
            v7((self + 0x41c));
        } else
            trace.warning(s087bbb6cc);
        stopQuery((int *)(self + 0x480));
    } else
        trace.error(s087bbb6cd);
}
