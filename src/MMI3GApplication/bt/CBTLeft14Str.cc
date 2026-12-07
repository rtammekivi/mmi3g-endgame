/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9Entry0881C1ERK9CHBStringRKi=0x0881f968 _ZN9Entry0881D1Ev=0x0881f990 _ZN9Entry0898C1ERK9CHBStringRKi=0x08989090 _ZN9Entry0898D1Ev=0x08980ecc */
#include "CHBString.h"

class Entry0881 {
public:
    Entry0881(const CHBString &s, const int &v);
    ~Entry0881();
    Entry0881 &operator=(const Entry0881 &o) __asm__("FUN_0881f9a8");

private:
    CHBString m_s;
    int m_v;
};

Entry0881 &Entry0881::operator=(const Entry0881 &o)
{
    if (this != &o) {
        m_s = o.m_s;
        m_v = o.m_v;
    }
    return *this;
}

struct Table0881ff90 {
    int find(const Entry0881 &e) __asm__("FUN_0881ff38");
    int lookup(const CHBString &s) __asm__("FUN_0881ff90");
};

int Table0881ff90::lookup(const CHBString &s)
{
    int v = 0;
    Entry0881 e(s, v);
    return find(e);
}

class Entry0898 {
public:
    Entry0898(const CHBString &s, const int &v);
    ~Entry0898();

private:
    CHBString m_s;
    int m_v;
};

struct Table0898b27c {
    int find(const Entry0898 &e) __asm__("FUN_0898b224");
    int lookup(const CHBString &s) __asm__("FUN_0898b27c");
};

int Table0898b27c::lookup(const CHBString &s)
{
    int v = 0;
    Entry0898 e(s, v);
    return find(e);
}
