/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN9E0808c6c4C1Ev=0x08063a9c _ZN7CHBListI9E0808c6c4EC1Ei=0x0808c6c4 _ZN9E080e0994C1Ev=0x080f41e4 _ZN7CHBListI9E080e0994EC1Ei=0x080e0994 _ZN9E0818301cC1Ev=0x08df5798 _ZN7CHBListI9E0818301cEC1Ei=0x0818301c _ZN9E081b1be4C1Ev=0x08e49fb0 _ZN7CHBListI9E081b1be4EC1Ei=0x081b1be4 _ZN9E081b1c54C1Ev=0x08e4a318 _ZN7CHBListI9E081b1c54EC1Ei=0x081b1c54 _ZN9E08309a28C1Ev=0x0831846c _ZN7CHBListI9E08309a28EC1Ei=0x08309a28 _ZN9E0830c3d8C1Ev=0x0830c3bc _ZN7CHBListI9E0830c3d8EC1Ei=0x0830c3d8 _ZN9E0830d3a0C1Ev=0x0830d384 _ZN7CHBListI9E0830d3a0EC1Ei=0x0830d3a0 _ZN9E0830d478C1Ev=0x0830d45c _ZN7CHBListI9E0830d478EC1Ei=0x0830d478 _ZN9E083151b0C1Ev=0x08332cf4 _ZN7CHBListI9E083151b0EC1Ei=0x083151b0 _ZN9E08333828C1Ev=0x0832b36c _ZN7CHBListI9E08333828EC1Ei=0x08333828 _ZN9E083d1ab8C1Ev=0x083d1a9c _ZN7CHBListI9E083d1ab8EC1Ei=0x083d1ab8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E0808c6c4 {
    int m[3];
    E0808c6c4();
    ~E0808c6c4();
};
template <> CHBList<E0808c6c4>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0808c6c4[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E080e0994 {
    int m[14];
    E080e0994();
    ~E080e0994();
};
template <> CHBList<E080e0994>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E080e0994[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E0818301c {
    int m[21];
    E0818301c();
    ~E0818301c();
};
template <> CHBList<E0818301c>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0818301c[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E081b1be4 {
    int m[12];
    E081b1be4();
    ~E081b1be4();
};
template <> CHBList<E081b1be4>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E081b1be4[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E081b1c54 {
    int m[7];
    E081b1c54();
    ~E081b1c54();
};
template <> CHBList<E081b1c54>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E081b1c54[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08309a28 {
    int m[13];
    E08309a28();
    ~E08309a28();
};
template <> CHBList<E08309a28>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08309a28[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E0830c3d8 {
    int m[5];
    E0830c3d8();
    ~E0830c3d8();
};
template <> CHBList<E0830c3d8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0830c3d8[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E0830d3a0 {
    int m[3];
    E0830d3a0();
    ~E0830d3a0();
};
template <> CHBList<E0830d3a0>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0830d3a0[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E0830d478 {
    int m[3];
    E0830d478();
    ~E0830d478();
};
template <> CHBList<E0830d478>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0830d478[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E083151b0 {
    int m[6];
    E083151b0();
    ~E083151b0();
};
template <> CHBList<E083151b0>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E083151b0[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08333828 {
    int m[3];
    E08333828();
    ~E08333828();
};
template <> CHBList<E08333828>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08333828[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E083d1ab8 {
    int m[6];
    E083d1ab8();
    ~E083d1ab8();
};
template <> CHBList<E083d1ab8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E083d1ab8[m_capacity])), m_default()
{
}
