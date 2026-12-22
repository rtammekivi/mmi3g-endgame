/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CCallLsObjC1Ev=0x08f7c480 _ZN10CCallLsObjD1Ev=0x08f7c3f8 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace_bd18 __asm__("d_09cddca4");
extern const char s_bd18_1[] __asm__("s_09530758");
extern const char s_bd18_2[] __asm__("s_09530790");
extern const int g_timer_bd18 __asm__("d_093d7ab4");

struct IntListBD {
    int m_count;
    int size() const { return m_count; }
    const int &at(int i) const __asm__("FUN_080a0610");
    IntListBD &operator=(const IntListBD &) __asm__("FUN_0832d5f8");
    char m[12];
};

struct StrListBD {
    int m_count;
    int size() const { return m_count; }
    const CHBString &at(int i) const __asm__("FUN_0806c590");
    StrListBD &operator=(const StrListBD &) __asm__("FUN_080b1208");
    char m[12];
};

struct List1BD {
    int m_count;
    int size() const { return m_count; }
    const int &at(int i) const __asm__("FUN_084ab284");
    List1BD &operator=(const List1BD &) __asm__("FUN_084ab958");
    char m[12];
};

struct List2BD {
    int m_count;
    int size() const { return m_count; }
    const int &at(int i) const __asm__("FUN_084ab2b8");
    List2BD &operator=(const List2BD &) __asm__("FUN_084aba34");
    char m[12];
};

struct List7BD {
    int m_count;
    int size() const { return m_count; }
    const int &at(int i) const __asm__("FUN_084ab2ec");
    List7BD &operator=(const List7BD &) __asm__("FUN_084abb10");
    char m[12];
};

struct List8BD {
    int m_count;
    int size() const { return m_count; }
    const int &at(int i) const __asm__("FUN_084ab320");
    List8BD &operator=(const List8BD &) __asm__("FUN_084abbec");
    char m[12];
};

struct List9BD {
    int m_count;
    int size() const { return m_count; }
    const int &at(int i) const __asm__("FUN_084ab354");
    List9BD &operator=(const List9BD &) __asm__("FUN_084abcc8");
    char m[12];
};

struct CCallLsObj {
    CCallLsObj();
    ~CCallLsObj();
    IntListBD m_0;
    List1BD m_10;
    List2BD m_20;
    StrListBD m_30;
    IntListBD m_40;
    StrListBD m_50;
    IntListBD m_60;
    List7BD m_70;
    List8BD m_80;
    List9BD m_90;
};

extern "C" void F08094afc(void *, int, int) __asm__("FUN_08094afc");
extern "C" void F08094a38(void *) __asm__("FUN_08094a38");

class CBDBase {
public:
    virtual void b0();
    char m[16];
};

class CBDSub {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9();
    virtual void s10(const CCallLsObj &);
    virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(int);
    void notifyErr(unsigned int) __asm__("FUN_084d3fb4");
    char m[0x278 - 24];
};

class C084abd18 : public CBDBase, public CBDSub {
public:
    void Evnt_PhoneEvCalllist(const IntListBD &l0, const List1BD &l1, const List2BD &l2,
                              const StrListBD &l3, const IntListBD &l4, const StrListBD &l5,
                              const IntListBD &l6, const List7BD &l7, const List8BD &l8,
                              const List9BD &l9, int gcfResult) __asm__("FUN_084abd18");
    int hasActiveCall(const CCallLsObj &cl) __asm__("FUN_084ab094");

private:
    void *m_278;
    int m_27c;
    int m_280;
};

void C084abd18::Evnt_PhoneEvCalllist(const IntListBD &l0, const List1BD &l1, const List2BD &l2,
                                     const StrListBD &l3, const IntListBD &l4, const StrListBD &l5,
                                     const IntListBD &l6, const List7BD &l7, const List8BD &l8,
                                     const List9BD &l9, int gcfResult)
{
    CHBTrace trace(&trace_bd18);
    CCallLsObj cl;
    trace.info(s_bd18_1, gcfResult);
    if (gcfResult == 0) {
        if (l0.size() == l1.size() && l0.size() == l2.size() && l0.size() == l3.size() &&
            l0.size() == l4.size() && l0.size() == l5.size() && l0.size() == l6.size() &&
            l0.size() == l7.size() && l0.size() == l8.size() && l0.size() == l9.size()) {
            for (int i = 0; i < l0.size(); i++) {
                const int &a0 = l0.at(i);
                const int &a1 = l1.at(i);
                const int &a2 = l2.at(i);
                const char *a3 = l3.at(i).c_str();
                const int &a4 = l4.at(i);
                const char *a5 = l5.at(i).c_str();
                const int &a6 = l6.at(i);
                const int &a7 = l7.at(i);
                const int &a8 = l8.at(i);
                const int &a9 = l9.at(i);
                trace.info(s_bd18_2, a0, a1, a2, a3, a4, a5, a6, a7, a8, a9);
            }
        }
        cl.m_0 = l0;
        cl.m_10 = l1;
        cl.m_20 = l2;
        cl.m_30 = l3;
        cl.m_40 = l4;
        cl.m_50 = l5;
        cl.m_60 = l6;
        cl.m_70 = l7;
        cl.m_80 = l8;
        cl.m_90 = l9;
        if (hasActiveCall(cl)) {
            if (m_27c == 0) {
                m_27c = 1;
                m_280 = 0;
                F08094afc(m_278, 1000, g_timer_bd18);
                s14(0);
            }
        } else {
            if (m_27c != 0) {
                m_27c = 0;
                F08094a38(m_278);
                notifyErr(0xc000000aU);
            }
        }
        s10(cl);
    }
}
