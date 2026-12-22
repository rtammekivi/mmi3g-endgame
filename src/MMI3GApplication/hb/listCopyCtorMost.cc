/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN7CHBListI9E08732fecEC1ERKS1_=0x08732fec _Z10hbListCopyI9E08732fecEvPT_PKS1_i=0x08732f70 _ZN9E08732fecC1Ev=0x0907bbfc _ZN9E08732fecC1ERKS_=0x0907bc30 _ZN7CHBListI9E08733288EC1ERKS1_=0x08733288 _Z10hbListCopyI9E08733288EvPT_PKS1_i=0x0873320c _ZN9E08733288C1Ev=0x0907bcd8 _ZN9E08733288C1ERKS_=0x0907bd10 _ZN7CHBListI9E08733524EC1ERKS1_=0x08733524 _Z10hbListCopyI9E08733524EvPT_PKS1_i=0x087334a8 _ZN9E08733524C1Ev=0x0907c17c _ZN9E08733524C1ERKS_=0x0907c1bc _ZN7CHBListI9E0870d6acEC1ERKS1_=0x0870d6ac _Z10hbListCopyI9E0870d6acEvPT_PKS1_i=0x085cd784 _ZN9E0870d6acC1Ev=0x085cc16c */
#include "CHBList.h"

struct E08732fec {
    E08732fec();
    E08732fec(const E08732fec &o);
    char m_d[8];
};

template CHBList<E08732fec>::CHBList(const CHBList &other);

struct E08733288 {
    E08733288();
    E08733288(const E08733288 &o);
    char m_d[8];
};

template CHBList<E08733288>::CHBList(const CHBList &other);

struct E08733524 {
    E08733524();
    E08733524(const E08733524 &o);
    char m_d[12];
};

template CHBList<E08733524>::CHBList(const CHBList &other);

struct E0870d6ac {
    E0870d6ac();
    int m_0[12];
    short m_48;
};

template CHBList<E0870d6ac>::CHBList(const CHBList &other);
