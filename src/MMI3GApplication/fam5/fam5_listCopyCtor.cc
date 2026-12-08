/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI9E0870d850EC1ERKS1_=0x0870d850 _Z10hbListCopyI9E0870d850EvPT_PKS1_i=0x08591fe4 _ZN9E0870d850C1Ev=0x08591b10 _ZN9E0870d850C1ERKS_=0x0870a0d4 _ZN7CHBListI9E0872abc0EC1ERKS1_=0x0872abc0 _Z10hbListCopyI9E0872abc0EvPT_PKS1_i=0x0861534c _ZN9E0872abc0C1Ev=0x0907b514 _ZN9E0872abc0C1ERKS_=0x0907b568 _ZN7CHBListI9E08732b74EC1ERKS1_=0x08732b74 _Z10hbListCopyI9E08732b74EvPT_PKS1_i=0x08732af8 _ZN9E08732b74C1Ev=0x0907bd8c _ZN9E08732b74C1ERKS_=0x0907be0c _ZN7CHBListI9E08732d08EC1ERKS1_=0x08732d08 _Z10hbListCopyI9E08732d08EvPT_PKS1_i=0x08732c8c _ZN9E08732d08C1Ev=0x0907c05c _ZN9E08732d08C1ERKS_=0x0907c0bc _ZN7CHBListI9E08732e9cEC1ERKS1_=0x08732e9c _Z10hbListCopyI9E08732e9cEvPT_PKS1_i=0x08732e20 _ZN9E08732e9cC1Ev=0x0907b8c4 _ZN9E08732e9cC1ERKS_=0x0907b950 _ZN7CHBListI9E087333d4EC1ERKS1_=0x087333d4 _Z10hbListCopyI9E087333d4EvPT_PKS1_i=0x08733358 _ZN9E087333d4C1Ev=0x0907bef4 _ZN9E087333d4C1ERKS_=0x0907bf74 _ZN7CHBListI9E0873bf18EC1ERKS1_=0x0873bf18 _Z10hbListCopyI9E0873bf18EvPT_PKS1_i=0x0873be9c _ZN9E0873bf18C1Ev=0x0873bddc _ZN9E0873bf18C1ERKS_=0x0873bd88 */
#include "CHBList.h"

struct E0870d850 {
    E0870d850();
    E0870d850(const E0870d850 &o);
    ~E0870d850();
    char m_d[8];
};

template CHBList<E0870d850>::CHBList(const CHBList &other);

struct E0872abc0 {
    E0872abc0();
    E0872abc0(const E0872abc0 &o);
    ~E0872abc0();
    char m_d[8];
};

template CHBList<E0872abc0>::CHBList(const CHBList &other);

struct E08732b74 {
    E08732b74();
    E08732b74(const E08732b74 &o);
    ~E08732b74();
    char m_d[16];
};

template CHBList<E08732b74>::CHBList(const CHBList &other);

struct E08732d08 {
    E08732d08();
    E08732d08(const E08732d08 &o);
    ~E08732d08();
    char m_d[16];
};

template CHBList<E08732d08>::CHBList(const CHBList &other);

struct E08732e9c {
    E08732e9c();
    E08732e9c(const E08732e9c &o);
    ~E08732e9c();
    char m_d[32];
};

template CHBList<E08732e9c>::CHBList(const CHBList &other);

struct E087333d4 {
    E087333d4();
    E087333d4(const E087333d4 &o);
    ~E087333d4();
    char m_d[16];
};

template CHBList<E087333d4>::CHBList(const CHBList &other);

struct E0873bf18 {
    E0873bf18();
    E0873bf18(const E0873bf18 &o);
    ~E0873bf18();
    char m_d[8];
};

template CHBList<E0873bf18>::CHBList(const CHBList &other);

