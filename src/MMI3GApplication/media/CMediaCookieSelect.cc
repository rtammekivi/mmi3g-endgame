/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBVariant64SC1Ex=0x08328d38 _ZN13CHBVariant64SD1Ev=0x08305d40 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo trace087d28d8 __asm__("d_09cfa5b8");
extern const char sql087d28d8[] __asm__("s_09628234");
extern const char msg087d28d8[] __asm__("s_09627f5c");
extern const char fmt087d28d8[] __asm__("s_09628214");

class CHBVariant64S {
public:
    CHBVariant64S(long long v);
    ~CHBVariant64S();

private:
    int m_0;
    int m_4;
};

class Dms087d28d8 {
public:
    virtual void v0();
    virtual void v1();
    virtual int selectQuery(void *listener, const CHBString &query, int a, int b, int c, int d,
                            const CHBVariant64S *key, int e);
};

class Cookie087d28d8 {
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
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual int bind(const CHBVariant64S *key);
};

struct Sub087d28d8 {
    char m_pad0[56];
    Cookie087d28d8 *m_cookie;
};

class Cls087d28d8 {
public:
    void f087d28d8(const long long &id) __asm__("FUN_087d28d8");

    char m_pad0[40];
    Dms087d28d8 *m_dms;
    char m_pad2c[0x13c - 44];
    Sub087d28d8 m_13c;
};

void Cls087d28d8::f087d28d8(const long long &id)
{
    CHBTrace trace(&trace087d28d8);
    if (m_dms == 0) {
        trace.error(msg087d28d8);
        return;
    }
    trace.info(fmt087d28d8, id);
    CHBVariant64S key(id);
    Sub087d28d8 *s = &m_13c;
    Cookie087d28d8 *cookie = s->m_cookie;
    if (cookie == 0)
        s->m_cookie = (Cookie087d28d8 *)m_dms->selectQuery((char *)this + 20, CHBString(sql087d28d8), 0, -1, 0, 0, &key, -1);
    else
        cookie->bind(&key);
}

extern const CHBTraceInfo trace087d27f0 __asm__("d_09cfa570");
extern const char sql087d27f0[] __asm__("s_09628200");

struct Sub087d27f0 {
    char m_pad0[52];
    Cookie087d28d8 *m_cookie;
};

class Cls087d27f0 {
public:
    void f087d27f0(const long long &id) __asm__("FUN_087d27f0");

    char m_pad0[40];
    Dms087d28d8 *m_dms;
    char m_pad2c[0x13c - 44];
    Sub087d27f0 m_13c;
};

void Cls087d27f0::f087d27f0(const long long &id)
{
    CHBTrace trace(&trace087d27f0);
    if (m_dms == 0) {
        trace.error(msg087d28d8);
        return;
    }
    CHBVariant64S key(id);
    Sub087d27f0 *s = &m_13c;
    Cookie087d28d8 *cookie = s->m_cookie;
    if (cookie == 0)
        s->m_cookie = (Cookie087d28d8 *)m_dms->selectQuery((char *)this + 20, CHBString(sql087d27f0), 0, -1, 0, 0, &key, -1);
    else
        cookie->bind(&key);
}
