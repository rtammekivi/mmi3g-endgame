/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _Znaj=0x0807e760 _ZN7CHBListI9E08777400EC1Ei=0x08777400 _ZN9E08777400C1Ev=0x09077a40 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E08777400 {
    int m[7];
    E08777400();
    ~E08777400();
};
template <> CHBList<E08777400>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08777400[m_capacity])), m_default()
{
}
