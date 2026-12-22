/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI9CHBStringE6removeEii=0x080b4860 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CHBString.h"
#include "CHBList.h"

template <> void CHBList<CHBString>::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 779))
        return;
    int to = first;
    int from = last + 1;
    while (from < m_count)
        m_data[to++] = m_data[from++];
    m_count -= last - first + 1;
}
