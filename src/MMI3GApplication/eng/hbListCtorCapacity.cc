/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN9E085392d8C1Ev=0x085392d8 _ZN7CHBListI9E085392d8EC1Ei=0x08532888 _ZN9E08539b5cC1Ev=0x08539b5c _ZN7CHBListI9E08539b5cEC1Ei=0x085329b0 _ZN9E08fb92c8C1Ev=0x08fb92c8 _ZN7CHBListI9E08fb92c8EC1Ei=0x085336bc _ZN9E089c39a8C1Ev=0x089c39a8 _ZN7CHBListI9E089c39a8EC1Ei=0x089c444c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E085392d8 {
    int m[10];
    E085392d8();
    ~E085392d8();
};
template <> CHBList<E085392d8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E085392d8[m_capacity])), m_default()
{
}

struct E08539b5c {
    int m[14];
    E08539b5c();
    ~E08539b5c();
};
template <> CHBList<E08539b5c>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08539b5c[m_capacity])), m_default()
{
}

struct E08fb92c8 {
    int m[3];
    E08fb92c8();
    ~E08fb92c8();
};
template <> CHBList<E08fb92c8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08fb92c8[m_capacity])), m_default()
{
}

struct E089c39a8 {
    int m[17];
    E089c39a8();
    ~E089c39a8();
};
template <> CHBList<E089c39a8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E089c39a8[m_capacity])), m_default()
{
}
