/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64D1Ev=0x08305d40 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo trace087c354c __asm__("d_09cfa24c");
extern const char sql087c354c[] __asm__("s_09613ebc");
extern const long long key087c354c __asm__("s_09613ecc");

class CHBVariant64 {
public:
    CHBVariant64(long long v);
    ~CHBVariant64();

private:
    int m_0;
    int m_4;
};

class Owner087c354c {
public:
    unsigned add(long long key, int a, int b, const CHBString &sql, int c, int d, int e, int f, const CHBVariant64 *v, int g)
        __asm__("FUN_087bf720");

    char m_raw[0x3c];
};

class Cls087c354c {
public:
    void f087c354c(const long long &id) __asm__("FUN_087c354c");

    char m_pad0[0x4c0];
    Owner087c354c m_owner;
    unsigned m_current;
};

void Cls087c354c::f087c354c(const long long &id)
{
    CHBTrace trace(&trace087c354c);
    CHBVariant64 key(id);
    CHBString sql(sql087c354c);
    m_current = m_owner.add(key087c354c, 4, -1, sql, 0, -1, 0, 0, &key, -1);
}
