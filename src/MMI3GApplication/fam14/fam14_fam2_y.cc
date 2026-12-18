/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN9E0806ec48C1Ev=0x080604c8 _ZN7CHBListI9E0806ec48EC1Ei=0x0806ec48 _ZN9E080d6160C1Ev=0x080fa5a0 _ZN7CHBListI9E080d6160EC1Ei=0x080d6160 _ZN9E0815e4d4C1Ev=0x08d65de4 _ZN7CHBListI9E0815e4d4EC1Ei=0x0815e4d4 _ZN9E0818416cC1Ev=0x08184154 _ZN7CHBListI9E0818416cEC1Ei=0x0818416c _ZN9E081846e4C1Ev=0x081846ce _ZN7CHBListI9E081846e4EC1Ei=0x081846e4 _ZN9E08309998C1Ev=0x0832fff8 _ZN7CHBListI9E08309998EC1Ei=0x08309998 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E0806ec48 {
    int m[4];
    E0806ec48();
    ~E0806ec48();
};
template <> CHBList<E0806ec48>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0806ec48[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E080d6160 {
    int m[4];
    E080d6160();
    ~E080d6160();
};
template <> CHBList<E080d6160>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E080d6160[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E0815e4d4 {
    int m[16];
    E0815e4d4();
    ~E0815e4d4();
};
template <> CHBList<E0815e4d4>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0815e4d4[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E0818416c {
    int m[2];
    E0818416c();
    ~E0818416c();
};
template <> CHBList<E0818416c>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0818416c[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E081846e4 {
    int m[2];
    E081846e4();
    ~E081846e4();
};
template <> CHBList<E081846e4>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E081846e4[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08309998 {
    int m[2];
    E08309998();
    ~E08309998();
};
template <> CHBList<E08309998>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08309998[m_capacity])), m_default()
{
}
