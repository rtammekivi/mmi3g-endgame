/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _Znaj=0x0807e760 _ZN7CHBListI9E08640cecEC1Ei=0x08640cec _ZN9E08640cecC1Ev=0x08640b4c _ZN7CHBListI9E086563e4EC1Ei=0x086563e4 _ZN9E086563e4C1Ev=0x08656320 _ZN7CHBListI9E08657fe8EC1Ei=0x08657fe8 _ZN9E08657fe8C1Ev=0x0865b154 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E08640cec {
    int m[111];
    E08640cec();
    ~E08640cec();
};
template <> CHBList<E08640cec>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08640cec[m_capacity])), m_default()
{
}

struct E086563e4 {
    int m[33];
    E086563e4();
    ~E086563e4();
};
template <> CHBList<E086563e4>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E086563e4[m_capacity])), m_default()
{
}

struct E08657fe8 {
    int m[56];
    E08657fe8();
    ~E08657fe8();
};
template <> CHBList<E08657fe8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08657fe8[m_capacity])), m_default()
{
}

