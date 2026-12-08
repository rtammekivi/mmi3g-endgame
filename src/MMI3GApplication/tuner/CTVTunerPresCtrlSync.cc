/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN6K0db8LC1Ev=0x089af1fc _ZN6K0db8LD1Ev=0x089afcd8 _ZN6K0db8EC1Ev=0x0907c9a8 _ZN6K0db8ED1Ev=0x0907ca08 _ZN6TVListC1ERKS_=0x08476558 _ZN6TVListD1Ev=0x08475038 */
#include "CHBTrace.h"

extern const CHBTraceInfo tiSync __asm__("d_09d086b8");
extern const char fmtSync[] __asm__("s_09716d4c");

struct TVElem {
    int m_0;
    int m_4;
    int m_8;
    unsigned char m_c;
};

struct TVList {
    TVList(const TVList &o);
    ~TVList();
    TVElem &at(int i) __asm__("FUN_089b457c");
    int m_count;
    int m_cap;
    TVElem *m_d;
    TVElem m_dflt;
};

struct K0db8L {
    K0db8L();
    ~K0db8L();
    void append(const struct K0db8E &e) __asm__("FUN_089b0d9c");
    int m_count;
    char m_d[24];
};

struct K0db8E {
    K0db8E();
    ~K0db8E();
    void set(const int &a, int b, int c, int d) __asm__("FUN_089b2ef0");
    char m_d[16];
};

struct TVData {
    char pad0[0xc0];
    TVList m_list;
    char pad1[0x210 - 0xc0 - sizeof(TVList)];
    int m_state;
};

class CTVTunerPresCtrl {
public:
    void syncList() __asm__("FUN_089b4d6c");
    int convertK(const int &v) __asm__("FUN_089b5c88");
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void notify(K0db8L &l);
    void done() __asm__("FUN_089b4994");
    char pad[0x368];
    TVData *m_data;
};

void CTVTunerPresCtrl::syncList()
{
    CHBTrace trace(&tiSync);
    TVData *d = m_data;
    int state = d->m_state;
    TVList list(d->m_list);
    if (state == 2) {
        K0db8L out;
        K0db8E e;
        int n = list.m_count;
        for (int i = 0; i < n; i++) {
            int mode = convertK(list.at(i).m_8);
            e.set(list.at(i).m_4, list.at(i).m_0, mode, list.at(i).m_c);
            out.append(e);
            if (trace.isEnabled(64)) {
                int t = list.at(i).m_4 + 17;
                trace.debug(fmtSync, list.at(i).m_0, mode, t);
            }
        }
        notify(out);
        done();
    }
}
