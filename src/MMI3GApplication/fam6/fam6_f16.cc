/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN9E0881fbf0C1Ev=0x0881fbf0 _ZN7CHBListI9E0881fbf0EC1Ei=0x08821344 _ZN9E090731b8C1Ev=0x090731b8 _ZN7CHBListI9E090731b8EC1Ei=0x0887d660 _ZN9E08894b38C1Ev=0x08894b38 _ZN7CHBListI9E08894b38EC1Ei=0x08895508 _ZN9E088394e4C1Ev=0x088394e4 _ZN7CHBListI9E088394e4EC1Ei=0x08895578 _ZN9E09076a28C1Ev=0x09076a28 _ZN7CHBListI9E09076a28EC1Ei=0x088b2088 _ZN9E0907b0ccC1Ev=0x0907b0cc _ZN7CHBListI9E0907b0ccEC1Ei=0x08962eb4 _ZN9E08968b88C1Ev=0x08968b88 _ZN7CHBListI9E08968b88EC1Ei=0x089630d8 _ZN9E089cd4e0C1Ev=0x089cd4e0 _ZN7CHBListI9E089cd4e0EC1Ei=0x089d25e4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E0881fbf0 {
    int m[20];
    E0881fbf0();
    ~E0881fbf0();
};
template <> CHBList<E0881fbf0>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0881fbf0[m_capacity])), m_default()
{
}

struct E090731b8 {
    int m[9];
    E090731b8();
    ~E090731b8();
};
template <> CHBList<E090731b8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E090731b8[m_capacity])), m_default()
{
}

struct E08894b38 {
    int m[7];
    E08894b38();
    ~E08894b38();
};
template <> CHBList<E08894b38>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08894b38[m_capacity])), m_default()
{
}

struct E088394e4 {
    int m[3];
    E088394e4();
    ~E088394e4();
};
template <> CHBList<E088394e4>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E088394e4[m_capacity])), m_default()
{
}

struct E09076a28 {
    int m[9];
    E09076a28();
    ~E09076a28();
};
template <> CHBList<E09076a28>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E09076a28[m_capacity])), m_default()
{
}

struct E0907b0cc {
    int m[9];
    E0907b0cc();
    ~E0907b0cc();
};
template <> CHBList<E0907b0cc>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0907b0cc[m_capacity])), m_default()
{
}

struct E08968b88 {
    int m[5];
    E08968b88();
    ~E08968b88();
};
template <> CHBList<E08968b88>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08968b88[m_capacity])), m_default()
{
}

struct E089cd4e0 {
    int m[7];
    E089cd4e0();
    ~E089cd4e0();
};
template <> CHBList<E089cd4e0>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E089cd4e0[m_capacity])), m_default()
{
}
