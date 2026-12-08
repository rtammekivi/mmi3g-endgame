/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN3RowC1Ev=0x08f5b518 _ZN3RowD1Ev=0x08f5b550 _ZN7VariantC1Ev=0x08328cc4 _ZN7VariantD1Ev=0x08305d40 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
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
