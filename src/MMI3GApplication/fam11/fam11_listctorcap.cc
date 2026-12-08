/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _Znaj=0x0807e760 _ZN7CHBListI9E0860f324EC1Ei=0x0860f324 _ZN9E0860f324C1Ev=0x08609ac0 _ZN7CHBListI9E08644d3cEC1Ei=0x08644d3c _ZN9E08644d3cC1Ev=0x086df27c _ZN7CHBListI9E0864b1a8EC1Ei=0x0864b1a8 _ZN9E0864b1a8C1Ev=0x0864acb8 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E0860f324 {
    int m[3];
    E0860f324();
    ~E0860f324();
};
template <> CHBList<E0860f324>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0860f324[m_capacity])), m_default()
{
}

struct E08644d3c {
    int m[20];
    E08644d3c();
    ~E08644d3c();
};
template <> CHBList<E08644d3c>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08644d3c[m_capacity])), m_default()
{
}

struct E0864b1a8 {
    int m[14];
    E0864b1a8();
    ~E0864b1a8();
};
template <> CHBList<E0864b1a8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0864b1a8[m_capacity])), m_default()
{
}

