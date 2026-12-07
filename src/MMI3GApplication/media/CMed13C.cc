/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CHBVariant64C1Ejj=0x08328e10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN13CHBVariant64SC1Ex=0x08328d38 _ZN13CHBVariant64SD1Ev=0x08305d40 _ZN13CPIPodEntry13D1Ev=0x087743ec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo trace087a4fe0 __asm__("d_09cf95e4");
extern const char sql087a4fe0[] __asm__("s_09603a6c");

class CHBVariant64 {
public:
    CHBVariant64(unsigned lo, unsigned hi);
    ~CHBVariant64();

private:
    int m_0;
    int m_4;
};

class Holder087a4fe0 {
public:
    int state() __asm__("FUN_087a4f10");
    void run(void *dms, const CHBString &sql, int a, int b, int c, int d, const CHBVariant64 &v, int e) __asm__("FUN_087a4f48");
};

class Key087a4fe0 {
public:
    unsigned get() __asm__("FUN_087b77a8");
};

class Cls087a4fe0 {
public:
    void f087a4fe0(const int &a, const int &b) __asm__("FUN_087a4fe0");

    char m_pad0[0x408];
    void *m_dms;
    char m_pad40c[0x46c - 0x40c];
    Key087a4fe0 m_46c;
    char m_pad46d[0x4ac - 0x46d];
    Holder087a4fe0 m_4ac;
};

void Cls087a4fe0::f087a4fe0(const int &a, const int &b)
{
    CHBTrace trace(&trace087a4fe0);
    int st = m_4ac.state();
    if (!st) {
        CHBString sql(sql087a4fe0);
        CHBVariant64 key(m_46c.get(), 0);
        m_4ac.run(m_dms, sql, a, b, st, st, key, -1);
    }
}

extern const CHBTraceInfo trace087ba8dc __asm__("d_09cf9e74");
extern const char sql087ba8dc[] __asm__("s_09610c14");
extern const char msg087ba8dc[] __asm__("s_096104e4");

class CHBVariant64S {
public:
    CHBVariant64S(long long v);
    ~CHBVariant64S();

private:
    int m_0;
    int m_4;
};

struct CPIPodEntry13 {
    ~CPIPodEntry13();
    long long m_id;
    CHBString m_name;
    CHBString m_title;
    int m_contentType;
    int m_length;
    int m_flags;
};

class Dms087ba8dc {
public:
    virtual void v0();
    virtual void v1();
    virtual int selectQuery(void *listener, const CHBString &query, int a, int b, int c, int d,
                            const CHBVariant64S *key, int e);
};

class Cls087ba8dc {
public:
    CPIPodEntry13 lastEntry(char *path) __asm__("FUN_087ba894");
    void f087ba8dc() __asm__("FUN_087ba8dc");

    char m_pad0[44];
    int m_44;
    char m_pad30[0x408 - 48];
    Dms087ba8dc *m_dms;
    char m_pad40c[0x41c - 0x40c];
    char m_41c[4];
};

void Cls087ba8dc::f087ba8dc()
{
    CHBTrace trace(&trace087ba8dc);
    int cookie = m_44;
    if (!cookie) {
        CHBString sql(sql087ba8dc);
        CHBVariant64S key(lastEntry(m_41c).m_id);
        if (m_dms)
            m_44 = m_dms->selectQuery((char *)this + 4, sql, 0, -1, cookie, cookie, &key, -1);
        else
            trace.error(msg087ba8dc);
    }
}
