/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11Rec0897c3a8C1Ev=0x08736b54 _ZN11Rec0897c3a8D1Ev=0x08736bd4 _ZN11Rec0897c308C1EPv=0x087366f8 _ZN11Rec0897c308D1Ev=0x08736718 */
#include "CHBString.h"

extern const char text96f4328[] __asm__("s_096f4328");
void release(void *p) __asm__("FUN_0921d068");

struct Rec0897c3a8 {
    int m_kind;
    CHBString m_a;
    CHBString m_b;
    int m_flag;
    Rec0897c3a8();
    ~Rec0897c3a8();
};

class CSmsD {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void send(const Rec0897c3a8 &r);
    void f0897c3a8() __asm__("FUN_0897c3a8");
};

void CSmsD::f0897c3a8()
{
    Rec0897c3a8 rec;
    rec.m_kind = 0;
    rec.m_a = text96f4328;
    rec.m_b = text96f4328;
    rec.m_flag = 1;
    send(rec);
}

struct Rec0897c308 {
    int m_kind;
    int m_value;
    int m_c;
    int m_d;
    Rec0897c308(void *src);
    ~Rec0897c308();
};

class CSmsE {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void send(const Rec0897c308 &r);
    void f0897c308(const int *a) __asm__("FUN_0897c308");

private:
    char m_pad[104];
    char m_6c[1];
    char m_pad6d[1379];
    void *m_5d0;
};

void CSmsE::f0897c308(const int *a)
{
    Rec0897c308 rec(m_6c);
    rec.m_value = *a;
    if (*a == 4)
        rec.m_kind = 1;
    send(rec);
    if (m_5d0)
        release(m_5d0);
}
