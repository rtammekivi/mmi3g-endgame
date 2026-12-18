/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN9E08d1627cC1Ev=0x08d16258 _ZN7CHBListI9E08d1627cEC1Ei=0x08d1627c _ZN9E08d5bde0C1Ev=0x08d5bdcc _ZN7CHBListI9E08d5bde0EC1Ei=0x08d5bde0 _ZN9E08daf494C1Ev=0x08daf47c _ZN7CHBListI9E08daf494EC1Ei=0x08daf494 _ZN9E08dafb70C1Ev=0x08dafabc _ZN7CHBListI9E08dafb70EC1Ei=0x08dafb70 _ZN9E08db0a2cC1Ev=0x08db0a14 _ZN7CHBListI9E08db0a2cEC1Ei=0x08db0a2c _ZN9E08dbbbc4C1Ev=0x08dbbbac _ZN7CHBListI9E08dbbbc4EC1Ei=0x08dbbbc4 _ZN9E08ddf394C1Ev=0x0861e660 _ZN7CHBListI9E08ddf394EC1Ei=0x08ddf394 _ZN9E08e30154C1Ev=0x08e310a8 _ZN7CHBListI9E08e30154EC1Ei=0x08e30154 _ZN9E08e3b264C1Ev=0x08e3b674 _ZN7CHBListI9E08e3b264EC1Ei=0x08e3b264 _ZN9E08e3b83cC1Ev=0x08e3c238 _ZN7CHBListI9E08e3b83cEC1Ei=0x08e3b83c _ZN9E08e3c760C1Ev=0x08e3c57c _ZN7CHBListI9E08e3c760EC1Ei=0x08e3c760 _ZN9E08e46984C1Ev=0x08e46bf4 _ZN7CHBListI9E08e46984EC1Ei=0x08e46984 _ZN9E08e6c55cC1Ev=0x08e6c546 _ZN7CHBListI9E08e6c55cEC1Ei=0x08e6c55c _ZN9E08f5ccd8C1Ev=0x0832cfb4 _ZN7CHBListI9E08f5ccd8EC1Ei=0x08f5ccd8 _ZN9E08f6057cC1Ev=0x08f60560 _ZN7CHBListI9E08f6057cEC1Ei=0x08f6057c _ZN9E08f60f9cC1Ev=0x08f5b138 _ZN7CHBListI9E08f60f9cEC1Ei=0x08f60f9c _ZN9E08faa748C1Ev=0x08474848 _ZN7CHBListI9E08faa748EC1Ei=0x08faa748 _ZN9E08faa7b8C1Ev=0x08475474 _ZN7CHBListI9E08faa7b8EC1Ei=0x08faa7b8 _ZN9E08fcc0e8C1Ev=0x0882c4a0 _ZN7CHBListI9E08fcc0e8EC1Ei=0x08fcc0e8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08d1627c {
    int m[8];
    E08d1627c();
    ~E08d1627c();
};
template <> CHBList<E08d1627c>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08d1627c[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08d5bde0 {
    int m[2];
    E08d5bde0();
    ~E08d5bde0();
};
template <> CHBList<E08d5bde0>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08d5bde0[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08daf494 {
    int m[4];
    E08daf494();
    ~E08daf494();
};
template <> CHBList<E08daf494>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08daf494[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08dafb70 {
    int m[16];
    E08dafb70();
    ~E08dafb70();
};
template <> CHBList<E08dafb70>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08dafb70[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08db0a2c {
    int m[4];
    E08db0a2c();
    ~E08db0a2c();
};
template <> CHBList<E08db0a2c>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08db0a2c[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08dbbbc4 {
    int m[4];
    E08dbbbc4();
    ~E08dbbbc4();
};
template <> CHBList<E08dbbbc4>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08dbbbc4[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08ddf394 {
    int m[2];
    E08ddf394();
    ~E08ddf394();
};
template <> CHBList<E08ddf394>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08ddf394[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08e30154 {
    int m[8];
    E08e30154();
    ~E08e30154();
};
template <> CHBList<E08e30154>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08e30154[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08e3b264 {
    int m[4];
    E08e3b264();
    ~E08e3b264();
};
template <> CHBList<E08e3b264>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08e3b264[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08e3b83c {
    int m[4];
    E08e3b83c();
    ~E08e3b83c();
};
template <> CHBList<E08e3b83c>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08e3b83c[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08e3c760 {
    int m[8];
    E08e3c760();
    ~E08e3c760();
};
template <> CHBList<E08e3c760>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08e3c760[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08e46984 {
    int m[4];
    E08e46984();
    ~E08e46984();
};
template <> CHBList<E08e46984>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08e46984[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08e6c55c {
    int m[2];
    E08e6c55c();
    ~E08e6c55c();
};
template <> CHBList<E08e6c55c>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08e6c55c[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08f5ccd8 {
    int m[2];
    E08f5ccd8();
    ~E08f5ccd8();
};
template <> CHBList<E08f5ccd8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08f5ccd8[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08f6057c {
    int m[2];
    E08f6057c();
    ~E08f6057c();
};
template <> CHBList<E08f6057c>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08f6057c[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08f60f9c {
    int m[4];
    E08f60f9c();
    ~E08f60f9c();
};
template <> CHBList<E08f60f9c>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08f60f9c[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08faa748 {
    int m[4];
    E08faa748();
    ~E08faa748();
};
template <> CHBList<E08faa748>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08faa748[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08faa7b8 {
    int m[8];
    E08faa7b8();
    ~E08faa7b8();
};
template <> CHBList<E08faa7b8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08faa7b8[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08fcc0e8 {
    int m[4];
    E08fcc0e8();
    ~E08fcc0e8();
};
template <> CHBList<E08fcc0e8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08fcc0e8[m_capacity])), m_default()
{
}
