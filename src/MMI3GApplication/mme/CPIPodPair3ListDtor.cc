/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CPIPodPair3D1Ev=0x087ba7c0 _ZN7CHBListI11CPIPodPair3ED2Ev=0x087bb19c _ZdaPv=0x0807e79c */
#include "CHBList.h"
#include "CHBString.h"

struct CPIPodInner3 {
    long long m_a;
    long long m_b;
    CHBString m_s;
    long long m_xy;
};

struct CPIPodPair3 {
    ~CPIPodPair3();

    long long m_a;
    CPIPodInner3 m_inner;
};

template CHBList<CPIPodPair3>::~CHBList();
