/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _Znaj=0x0807e760 _ZN7CHBListI9E0881fa04EC1Ei=0x0881fa04 _ZN9E0881fa04C1Ev=0x0881f9e8 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E0881fa04 {
    int m[2];
    E0881fa04();
    ~E0881fa04();
};
template <> CHBList<E0881fa04>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0881fa04[m_capacity])), m_default()
{
}
