/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN9E086c9cdcC1Ev=0x086c9bfc _ZN7CHBListI9E086c9cdcEC1Ei=0x086c9cdc _ZN9E086fda84C1Ev=0x08121244 _ZN7CHBListI9E086fda84EC1Ei=0x086fda84 _ZN9E08823730C1Ev=0x0868ad8c _ZN7CHBListI9E08823730EC1Ei=0x08823730 _ZN9E08884e74C1Ev=0x0887ec0c _ZN7CHBListI9E08884e74EC1Ei=0x08884e74 _ZN9E088a2b00C1Ev=0x088a2ae4 _ZN7CHBListI9E088a2b00EC1Ei=0x088a2b00 _ZN9E088a3444C1Ev=0x088a3430 _ZN7CHBListI9E088a3444EC1Ei=0x088a3444 _ZN9E088a3514C1Ev=0x088a3500 _ZN7CHBListI9E088a3514EC1Ei=0x088a3514 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E086c9cdc {
    int m[8];
    E086c9cdc();
    ~E086c9cdc();
};
template <> CHBList<E086c9cdc>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E086c9cdc[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E086fda84 {
    int m[2];
    E086fda84();
    ~E086fda84();
};
template <> CHBList<E086fda84>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E086fda84[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08823730 {
    int m[2];
    E08823730();
    ~E08823730();
};
template <> CHBList<E08823730>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08823730[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08884e74 {
    int m[2];
    E08884e74();
    ~E08884e74();
};
template <> CHBList<E08884e74>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08884e74[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E088a2b00 {
    int m[2];
    E088a2b00();
    ~E088a2b00();
};
template <> CHBList<E088a2b00>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E088a2b00[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E088a3444 {
    int m[2];
    E088a3444();
    ~E088a3444();
};
template <> CHBList<E088a3444>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E088a3444[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E088a3514 {
    int m[2];
    E088a3514();
    ~E088a3514();
};
template <> CHBList<E088a3514>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E088a3514[m_capacity])), m_default()
{
}
