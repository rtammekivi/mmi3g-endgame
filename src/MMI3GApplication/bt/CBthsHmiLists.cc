/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN8CHmiListI8CHmiRecAEC1Ei=0x0882b550 _ZN8CHmiListI8CHmiRecBEC1Ei=0x0882b5c0 _ZN8CHmiRecAC1Ev=0x0907c05c _ZN8CHmiRecBC1Ev=0x0907bd8c */
#include "CHBList.h"

struct CHmiRecA {
    CHmiRecA() __asm__("FUN_0907c05c");
    ~CHmiRecA() {}
    char m_0[16];
};

struct CHmiRecB {
    CHmiRecB() __asm__("FUN_0907bd8c");
    ~CHmiRecB() {}
    char m_0[16];
};

struct CHmiListBase {
    int m_count;
    int m_capacity;
    CHmiListBase(int capacity) { hbListInit(this, capacity); }
};

template <class T> struct CHmiList : CHmiListBase {
    T *m_data;
    T m_default;
    CHmiList(int capacity) : CHmiListBase(capacity), m_data(new T[m_capacity]) {}
};

template CHmiList<CHmiRecA>::CHmiList(int capacity);
template CHmiList<CHmiRecB>::CHmiList(int capacity);
