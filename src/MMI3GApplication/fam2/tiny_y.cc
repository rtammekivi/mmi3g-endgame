/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN9E08548b3cC1Ev=0x08548b28 _ZN7CHBListI9E08548b3cEC1Ei=0x08548b3c _ZN9E085c2738C1Ev=0x085c271c _ZN7CHBListI9E085c2738EC1Ei=0x085c2738 _ZN9E085c9f18C1Ev=0x085c9efc _ZN7CHBListI9E085c9f18EC1Ei=0x085c9f18 _ZN9E085cb354C1Ev=0x08328cc4 _ZN7CHBListI9E085cb354EC1Ei=0x085cb354 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08548b3c {
    int m[2];
    E08548b3c();
    ~E08548b3c();
};
template <> CHBList<E08548b3c>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08548b3c[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E085c2738 {
    int m[2];
    E085c2738();
    ~E085c2738();
};
template <> CHBList<E085c2738>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E085c2738[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E085c9f18 {
    int m[2];
    E085c9f18();
    ~E085c9f18();
};
template <> CHBList<E085c9f18>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E085c9f18[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E085cb354 {
    int m[2];
    E085cb354();
    ~E085cb354();
};
template <> CHBList<E085cb354>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E085cb354[m_capacity])), m_default()
{
}
