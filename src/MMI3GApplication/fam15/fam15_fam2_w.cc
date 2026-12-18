/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN9E08d2fb5cC1Ev=0x08d2fb2c _ZN7CHBListI9E08d2fb5cEC1Ei=0x08d2fb5c _ZN9E08d36218C1Ev=0x08d316c8 _ZN7CHBListI9E08d36218EC1Ei=0x08d36218 _ZN9E08d97e60C1Ev=0x08d88174 _ZN7CHBListI9E08d97e60EC1Ei=0x08d97e60 _ZN9E08d99a08C1Ev=0x0833ca18 _ZN7CHBListI9E08d99a08EC1Ei=0x08d99a08 _ZN9E08daf6f0C1Ev=0x08daf6d8 _ZN7CHBListI9E08daf6f0EC1Ei=0x08daf6f0 _ZN9E08db0064C1Ev=0x08dafdfc _ZN7CHBListI9E08db0064EC1Ei=0x08db0064 _ZN9E08db04b8C1Ev=0x08db0450 _ZN7CHBListI9E08db04b8EC1Ei=0x08db04b8 _ZN9E08db06d0C1Ev=0x08db06b8 _ZN7CHBListI9E08db06d0EC1Ei=0x08db06d0 _ZN9E08db1298C1Ev=0x08db1224 _ZN7CHBListI9E08db1298EC1Ei=0x08db1298 _ZN9E08db1580C1Ev=0x08db156c _ZN7CHBListI9E08db1580EC1Ei=0x08db1580 _ZN9E08dbbec8C1Ev=0x08dbbeb4 _ZN7CHBListI9E08dbbec8EC1Ei=0x08dbbec8 _ZN9E08de2e88C1Ev=0x08de2e6c _ZN7CHBListI9E08de2e88EC1Ei=0x08de2e88 _ZN9E08e32680C1Ev=0x08e331cc _ZN7CHBListI9E08e32680EC1Ei=0x08e32680 _ZN9E08e335e8C1Ev=0x08e33d6c _ZN7CHBListI9E08e335e8EC1Ei=0x08e335e8 _ZN9E08e3404cC1Ev=0x08e34614 _ZN7CHBListI9E08e3404cEC1Ei=0x08e3404c _ZN9E08e371c8C1Ev=0x08e37a10 _ZN7CHBListI9E08e371c8EC1Ei=0x08e371c8 _ZN9E08e37d8cC1Ev=0x08e385a0 _ZN7CHBListI9E08e37d8cEC1Ei=0x08e37d8c _ZN9E08e3a620C1Ev=0x08e394b8 _ZN7CHBListI9E08e3a620EC1Ei=0x08e3a620 _ZN9E08ea0d80C1Ev=0x08e9f16c _ZN7CHBListI9E08ea0d80EC1Ei=0x08ea0d80 _ZN9E08f61f6cC1Ev=0x08f61b94 _ZN7CHBListI9E08f61f6cEC1Ei=0x08f61f6c _ZN9E08f7e1acC1Ev=0x08f7de78 _ZN7CHBListI9E08f7e1acEC1Ei=0x08f7e1ac _ZN9E092817ccC1Ev=0x092a3338 _ZN7CHBListI9E092817ccEC1Ei=0x092817cc _ZN9E09281928C1Ev=0x092a31ec _ZN7CHBListI9E09281928EC1Ei=0x09281928 _ZN9E092e3ac4C1Ev=0x092e0e20 _ZN7CHBListI9E092e3ac4EC1Ei=0x092e3ac4 _ZN9E092e7194C1Ev=0x092e7174 _ZN7CHBListI9E092e7194EC1Ei=0x092e7194 _ZN9E092fa5b8C1Ev=0x093523f0 _ZN7CHBListI9E092fa5b8EC1Ei=0x092fa5b8 _ZN9E0933311cC1Ev=0x09333100 _ZN7CHBListI9E0933311cEC1Ei=0x0933311c _ZN9E09338af8C1Ev=0x09336df8 _ZN7CHBListI9E09338af8EC1Ei=0x09338af8 _ZN9E0934256cC1Ev=0x09341df8 _ZN7CHBListI9E0934256cEC1Ei=0x0934256c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08d2fb5c {
    int m[14];
    E08d2fb5c();
    ~E08d2fb5c();
};
template <> CHBList<E08d2fb5c>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08d2fb5c[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08d36218 {
    int m[10];
    E08d36218();
    ~E08d36218();
};
template <> CHBList<E08d36218>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08d36218[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08d97e60 {
    int m[5];
    E08d97e60();
    ~E08d97e60();
};
template <> CHBList<E08d97e60>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08d97e60[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08d99a08 {
    int m[17];
    E08d99a08();
    ~E08d99a08();
};
template <> CHBList<E08d99a08>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08d99a08[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08daf6f0 {
    int m[7];
    E08daf6f0();
    ~E08daf6f0();
};
template <> CHBList<E08daf6f0>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08daf6f0[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08db0064 {
    int m[10];
    E08db0064();
    ~E08db0064();
};
template <> CHBList<E08db0064>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08db0064[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08db04b8 {
    int m[7];
    E08db04b8();
    ~E08db04b8();
};
template <> CHBList<E08db04b8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08db04b8[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08db06d0 {
    int m[5];
    E08db06d0();
    ~E08db06d0();
};
template <> CHBList<E08db06d0>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08db06d0[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08db1298 {
    int m[5];
    E08db1298();
    ~E08db1298();
};
template <> CHBList<E08db1298>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08db1298[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08db1580 {
    int m[11];
    E08db1580();
    ~E08db1580();
};
template <> CHBList<E08db1580>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08db1580[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08dbbec8 {
    int m[11];
    E08dbbec8();
    ~E08dbbec8();
};
template <> CHBList<E08dbbec8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08dbbec8[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08de2e88 {
    int m[6];
    E08de2e88();
    ~E08de2e88();
};
template <> CHBList<E08de2e88>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08de2e88[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08e32680 {
    int m[5];
    E08e32680();
    ~E08e32680();
};
template <> CHBList<E08e32680>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08e32680[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08e335e8 {
    int m[9];
    E08e335e8();
    ~E08e335e8();
};
template <> CHBList<E08e335e8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08e335e8[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08e3404c {
    int m[3];
    E08e3404c();
    ~E08e3404c();
};
template <> CHBList<E08e3404c>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08e3404c[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08e371c8 {
    int m[26];
    E08e371c8();
    ~E08e371c8();
};
template <> CHBList<E08e371c8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08e371c8[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08e37d8c {
    int m[3];
    E08e37d8c();
    ~E08e37d8c();
};
template <> CHBList<E08e37d8c>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08e37d8c[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08e3a620 {
    int m[9];
    E08e3a620();
    ~E08e3a620();
};
template <> CHBList<E08e3a620>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08e3a620[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08ea0d80 {
    int m[3];
    E08ea0d80();
    ~E08ea0d80();
};
template <> CHBList<E08ea0d80>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08ea0d80[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08f61f6c {
    int m[3];
    E08f61f6c();
    ~E08f61f6c();
};
template <> CHBList<E08f61f6c>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08f61f6c[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08f7e1ac {
    int m[7];
    E08f7e1ac();
    ~E08f7e1ac();
};
template <> CHBList<E08f7e1ac>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08f7e1ac[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E092817cc {
    int m[13];
    E092817cc();
    ~E092817cc();
};
template <> CHBList<E092817cc>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E092817cc[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E09281928 {
    int m[9];
    E09281928();
    ~E09281928();
};
template <> CHBList<E09281928>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E09281928[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E092e3ac4 {
    int m[6];
    E092e3ac4();
    ~E092e3ac4();
};
template <> CHBList<E092e3ac4>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E092e3ac4[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E092e7194 {
    int m[7];
    E092e7194();
    ~E092e7194();
};
template <> CHBList<E092e7194>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E092e7194[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E092fa5b8 {
    int m[3];
    E092fa5b8();
    ~E092fa5b8();
};
template <> CHBList<E092fa5b8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E092fa5b8[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E0933311c {
    int m[6];
    E0933311c();
    ~E0933311c();
};
template <> CHBList<E0933311c>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0933311c[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E09338af8 {
    int m[18];
    E09338af8();
    ~E09338af8();
};
template <> CHBList<E09338af8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E09338af8[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E0934256c {
    int m[17];
    E0934256c();
    ~E0934256c();
};
template <> CHBList<E0934256c>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0934256c[m_capacity])), m_default()
{
}
