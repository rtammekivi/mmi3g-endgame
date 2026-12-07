/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _Znaj=0x0807e760 _ZN7CHBListI9E090c79b0EC1Ei=0x090c79b0 _ZN9E090c79b0C1Ev=0x090c792c _ZN7CHBListI9E090e4430EC1Ei=0x090e4430 _ZN9E090e4430C1Ev=0x08574b88 _ZN7CHBListI9E090e44a0EC1Ei=0x090e44a0 _ZN9E090e44a0C1Ev=0x08569d58 _ZN7CHBListI9E090e4510EC1Ei=0x090e4510 _ZN9E090e4510C1Ev=0x085647e4 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E090c79b0 {
    int m[5];
    E090c79b0();
    ~E090c79b0();
};
template <> CHBList<E090c79b0>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E090c79b0[m_capacity])), m_default()
{
}

struct E090e4430 {
    int m[15];
    E090e4430();
    ~E090e4430();
};
template <> CHBList<E090e4430>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E090e4430[m_capacity])), m_default()
{
}

struct E090e44a0 {
    int m[29];
    E090e44a0();
    ~E090e44a0();
};
template <> CHBList<E090e44a0>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E090e44a0[m_capacity])), m_default()
{
}

struct E090e4510 {
    int m[5];
    E090e4510();
    ~E090e4510();
};
template <> CHBList<E090e4510>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E090e4510[m_capacity])), m_default()
{
}

