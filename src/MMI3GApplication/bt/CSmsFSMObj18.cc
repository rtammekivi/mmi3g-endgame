/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace089712dc __asm__("d_09d05d78");
extern const char msgA089712dc[] __asm__("s_096f09e8");
extern const char msgB089712dc[] __asm__("s_096f0a20");

struct Obj18 {
    char m_0[0x11c];
    int m_11c;
    const int &flag() const { return m_11c; }
};

class CChk18 {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual int test4();
};

Obj18 *getObj18(int p) __asm__("FUN_08968034");
CChk18 *getChk18(int p) __asm__("FUN_08968046");
void setErr18(Obj18 *obj, int e) __asm__("FUN_08976c64");
int getVal18() __asm__("FUN_0896e7a4");
int isVal18(int v) __asm__("FUN_0896e560");

class CSmsF {
public:
    void f089712dc() __asm__("FUN_089712dc");
    void f08970620() __asm__("FUN_08970620");

private:
    char m_0[8];
    int m_8;
};

void CSmsF::f089712dc()
{
    CHBTrace trace(&trace089712dc);
    if (getChk18(m_8)->test4()) {
        trace.info(msgA089712dc);
        setErr18(getObj18(m_8), 21);
    } else {
        trace.info(msgB089712dc);
    }
}

extern const CHBTraceInfo trace08970620 __asm__("d_09d05f04");
extern const char msg08970620[] __asm__("s_096f0864");

void CSmsF::f08970620()
{
    CHBTrace trace(&trace08970620);
    if (!isVal18(getVal18()) || getObj18(m_8)->flag()) {
        trace.info(msg08970620);
        setErr18(getObj18(m_8), 0);
    }
}
