/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9E086ab764C1Ev=0x086ab764 _ZN7CHBListI9E086ab764EC1Ei=0x086abaac _ZN9E086c79ccC1Ev=0x086c79cc _ZN7CHBListI9E086c79ccEC1Ei=0x086c7aa8 _ZN9E086c8708C1Ev=0x086c8708 _ZN7CHBListI9E086c8708EC1Ei=0x086c89fc _ZN9E086f2784C1Ev=0x086f2784 _ZN7CHBListI9E086f2784EC1Ei=0x086f27a0 _ZN9E086fd968C1Ev=0x086fd968 _ZN7CHBListI9E086fd968EC1Ei=0x086fd988 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E086ab764 {
    int m[7];
    E086ab764();
    ~E086ab764();
};
template <> CHBList<E086ab764>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E086ab764[m_capacity])), m_default()
{
}

struct E086c79cc {
    int m[6];
    E086c79cc();
    ~E086c79cc();
};
template <> CHBList<E086c79cc>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E086c79cc[m_capacity])), m_default()
{
}

struct E086c8708 {
    int m[5];
    E086c8708();
    ~E086c8708();
};
template <> CHBList<E086c8708>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E086c8708[m_capacity])), m_default()
{
}

struct E086f2784 {
    int m[3];
    E086f2784();
    ~E086f2784();
};
template <> CHBList<E086f2784>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E086f2784[m_capacity])), m_default()
{
}

struct E086fd968 {
    int m[6];
    E086fd968();
    ~E086fd968();
};
template <> CHBList<E086fd968>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E086fd968[m_capacity])), m_default()
{
}
