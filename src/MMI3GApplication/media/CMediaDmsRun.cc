/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"
extern const CHBTraceInfo trace087d327c __asm__("d_09cfa5a0");
extern const CHBTraceInfo trace087d3340 __asm__("d_09cfa594");
extern const char sql087d327c[] __asm__("s_0962831c");
extern const char fmt087d327c[] __asm__("s_09628324");
extern const char in087d3340[] __asm__("s_0962835c");
extern const char fmt087d3340[] __asm__("s_09628384");
struct Player {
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
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void *handleB();
    virtual void *handleA();
};
struct Dms {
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
    virtual void v19();
    virtual void runB(const long long &id, const long long &key, const CHBString &sql, void *h, const long long &z);
    virtual void runA(const long long &id, const long long &key, const CHBString &sql, void *h, const long long &z);
};
struct C {
    void fa(const long long &id) __asm__("FUN_087d327c");
    void fb(const long long &id) __asm__("FUN_087d3340");
    unsigned cookieU(void *h) __asm__("FUN_087d3148");
    int cookieS(void *h) __asm__("FUN_087d3148");
    char pad0[52];
    Player *m_34;
    char pad38[0xf4 - 56];
    int m_f4;
    Dms *dms() { return (Dms *)m_34; }
};
void C::fa(const long long &id) {
    CHBTrace trace(&trace087d327c);
    void *h = m_34->handleA();
    unsigned cookie = cookieU(h);
    CHBString sql(sql087d327c);
    dms()->runA(id, cookie, sql, h, 0);
    trace.info(fmt087d327c, (unsigned long long)cookie, id);
}
void C::fb(const long long &id) {
    CHBTrace trace(&trace087d3340);
    trace.info(in087d3340, id);
    void *h = m_34->handleB();
    int cookie = cookieS(h);
    m_f4 = cookie;
    CHBString sql(sql087d327c);
    dms()->runB(id, cookie, sql, h, 0);
    trace.info(fmt087d3340, (long long)cookie, id);
}
