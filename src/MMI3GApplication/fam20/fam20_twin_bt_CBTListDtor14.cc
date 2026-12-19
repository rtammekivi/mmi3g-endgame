/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN9E08562f74C1Ev=0x08560a74 _ZN7CHBListI9E08562f74EC1Ei=0x08562f74 _ZN9E08962f24C1Ev=0x0907b086 _ZN7CHBListI9E08962f24EC1Ei=0x08962f24 _ZN9E08d31f88C1Ev=0x08d30f68 _ZN7CHBListI9E08d31f88EC1Ei=0x08d31f88 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E08562f74 {
    int m[2];
    E08562f74();
};
template <> CHBList<E08562f74>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08562f74[m_capacity])), m_default()
{
}


struct E08962f24 {
    int m[2];
    E08962f24();
};
template <> CHBList<E08962f24>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08962f24[m_capacity])), m_default()
{
}


struct E08d31f88 {
    int m[2];
    E08d31f88();
};
template <> CHBList<E08d31f88>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08d31f88[m_capacity])), m_default()
{
}

