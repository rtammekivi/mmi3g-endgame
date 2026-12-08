/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN9E0857427cC1Ev=0x085740c8 _ZN7CHBListI9E0857427cEC1Ei=0x0857427c _ZN9E085ad640C1Ev=0x080d4d00 _ZN7CHBListI9E085ad640EC1Ei=0x085ad640 _ZN9E085bd474C1Ev=0x085bd1a8 _ZN7CHBListI9E085bd474EC1Ei=0x085bd474 _ZN9E085bd4e4C1Ev=0x085bf414 _ZN7CHBListI9E085bd4e4EC1Ei=0x085bd4e4 _ZN9E085bd5c8C1Ev=0x085c0080 _ZN7CHBListI9E085bd5c8EC1Ei=0x085bd5c8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E0857427c {
    int m[11];
    E0857427c();
    ~E0857427c();
};
template <> CHBList<E0857427c>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0857427c[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E085ad640 {
    int m[6];
    E085ad640();
    ~E085ad640();
};
template <> CHBList<E085ad640>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E085ad640[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E085bd474 {
    int m[5];
    E085bd474();
    ~E085bd474();
};
template <> CHBList<E085bd474>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E085bd474[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E085bd4e4 {
    int m[12];
    E085bd4e4();
    ~E085bd4e4();
};
template <> CHBList<E085bd4e4>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E085bd4e4[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E085bd5c8 {
    int m[6];
    E085bd5c8();
    ~E085bd5c8();
};
template <> CHBList<E085bd5c8>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E085bd5c8[m_capacity])), m_default()
{
}
