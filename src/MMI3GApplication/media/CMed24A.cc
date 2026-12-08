/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d00 _ZN12CHBVariant64D1Ev=0x08305d40 */
#include "CHBString.h"
#include "CHBTrace.h"

class CHBVariant64 {
public:
    CHBVariant64(int v);
    ~CHBVariant64();

private:
    int m_0;
    int m_4;
};

class Dms087d22c4 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual int req(void *listener, const CHBString &s, int a, int b, int c, int d, const CHBVariant64 *v, int e);
};

struct E087d22c4 {
    char m_pad0[48];
    CHBString m_name;
};

struct List087d22c4 {
    E087d22c4 *at(int i) __asm__("FUN_087d1b98");
};

int valid087d22c4(E087d22c4 *e) __asm__("FUN_087d190e");

extern const CHBTraceInfo trace087d22c4 __asm__("d_09cfa540");
extern const char s087d22c4a[] __asm__("s_09627f2c");
extern const char s087d22c4b[] __asm__("s_09627f5c");
extern const char s087d22c4c[] __asm__("s_09627f70");
extern const char s087d22c4d[] __asm__("s_09627fa4");
extern const char s087d22c4e[] __asm__("s_09627fa8");

struct Cls087d22c4 {
    void f(int id) __asm__("FUN_087d22c4");
    void g(void *p) __asm__("FUN_0879cea0");

    char m_pad0[20];
    char m_20[20];
    Dms087d22c4 *m_dms;
    char m_pad44[12];
    List087d22c4 m_list;
    char m_pad56[0x180 - 57];
    int m_180;
};

void Cls087d22c4::f(int id)
{
    CHBTrace trace(&trace087d22c4);
    trace.info(s087d22c4a, id);
    if (!m_dms) {
        trace.error(s087d22c4b);
        return;
    }
    E087d22c4 *e = m_list.at(id);
    if (!valid087d22c4(e)) {
        trace.warning(s087d22c4c, id);
        return;
    }
    bool differs = e->m_name != CHBString(s087d22c4d);
    if (differs) {
        g(&m_180);
        CHBVariant64 v(id);
        m_180 = m_dms->req(m_20, e->m_name, 0, -1, 0, 0, &v, -1);
    } else
        trace.warning(s087d22c4e, id);
}
