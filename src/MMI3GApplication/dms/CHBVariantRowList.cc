/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN7CHBListI13CHBVariantRowEC1Ei=0x083275b0 _ZN13CHBVariantRowC1Ev=0x08327590 _Znaj=0x0807e760 */
#include "CHBVariant.h"
#include "CHBList.h"

void *operator new[](unsigned size) throw();

template <> CHBList<CHBVariantRow>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new CHBVariantRow[m_capacity])), m_default()
{
}
