/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceInfo9d05eb0 __asm__("d_09d05eb0");
extern const CHBTraceInfo traceInfo9d05e98 __asm__("d_09d05e98");
extern const CHBTraceInfo traceInfo9d05e8c __asm__("d_09d05e8c");
extern const char text96f0988[] __asm__("s_096f0988");

struct Session;
void *getObj(void *o) __asm__("FUN_08968024");
void apply158(void *o, void *s) __asm__("FUN_0896f158");
void apply618(void *o, void *s) __asm__("FUN_0896f618");
void apply994(void *o, void *s) __asm__("FUN_0896f994");

class CSmsB {
public:
    Session *getSession() __asm__("FUN_089701f8");
    void f08970c20() __asm__("FUN_08970c20");
    void f08970ca0() __asm__("FUN_08970ca0");
    void f08970d20() __asm__("FUN_08970d20");

private:
    char m_pad[8];
    void *m_8;
};

void CSmsB::f08970c20()
{
    CHBTrace trace(&traceInfo9d05eb0);
    if (getObj(m_8) == 0)
        trace.error(text96f0988);
    else {
        Session *s = getSession();
        if (s)
            apply158(getObj(m_8), (char *)s + 24);
    }
}

void CSmsB::f08970ca0()
{
    CHBTrace trace(&traceInfo9d05e98);
    if (getObj(m_8) == 0)
        trace.error(text96f0988);
    else {
        Session *s = getSession();
        if (s)
            apply618(getObj(m_8), (char *)s + 24);
    }
}

void CSmsB::f08970d20()
{
    CHBTrace trace(&traceInfo9d05e8c);
    if (getObj(m_8) == 0)
        trace.error(text96f0988);
    else {
        Session *s = getSession();
        if (s)
            apply994(getObj(m_8), (char *)s + 24);
    }
}

void post(void *o, int id, void *arg) __asm__("FUN_0839085c");
struct Sub0898ccdc {
    char m_pad[48];
    void *m_30;
};

class CSmsF {
public:
    void f0898ccdc() __asm__("FUN_0898ccdc");

private:
    char m_pad[124];
    Sub0898ccdc m_7c;
};

void CSmsF::f0898ccdc()
{
    if (m_7c.m_30) {
        post(m_7c.m_30, 0xc0000005, this);
        post(m_7c.m_30, 0x80000004, this);
    }
}
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file96f4310[] __asm__("s_096f4310");
int fwd(void *o, void *self, int a, int b, int c, int d, int e, int f) __asm__("FUN_084d8844");

class CSmsG {
public:
    int f0897bf08(int a, int b, int c, int d, int e, int f) __asm__("FUN_0897bf08");

private:
    char m_pad[20];
    void *m_14;
};

int CSmsG::f0897bf08(int a, int b, int c, int d, int e, int f)
{
    if (m_14)
        return fwd(m_14, this, a, b, c, d, e, f);
    hbAssertFailed(0x782, file96f4310);
    return 0;
}
class CSmsL {
public:
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5();
    virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11();
    virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15(); virtual void p16(); virtual void p17();
    virtual void p18(); virtual void p19(); virtual void p20(); virtual void p21(); virtual void p22(); virtual void p23();
    virtual void p24(); virtual void p25(); virtual void p26(); virtual void p27(); virtual void p28();
    virtual void call29(const int &a, int b);
    void f0898da44(int b) __asm__("FUN_0898da44");
};

void CSmsL::f0898da44(int b)
{
    call29(0, b);
}
