/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN9E08887868C1Ev=0x09072fbc _ZN7CHBListI9E08887868EC1Ei=0x08887868 _ZN9E089d6524C1Ev=0x089d639c _ZN7CHBListI9E089d6524EC1Ei=0x089d6524 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08887868 {
    int m[7];
    E08887868();
    ~E08887868();
};
template <> CHBList<E08887868>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08887868[m_capacity])), m_default()
{
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E089d6524 {
    int m[9];
    E089d6524();
    ~E089d6524();
};
template <> CHBList<E089d6524>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E089d6524[m_capacity])), m_default()
{
}
