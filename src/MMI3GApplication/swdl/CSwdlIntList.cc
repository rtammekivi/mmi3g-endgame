/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  */
#include "CSwdlTypes.h"



int areEqual(const int *a, const int *b, int count) __asm__("FUN_08609a84");

int CSwdlIntList::operator==(const CSwdlIntList &list) const
{
    int isEqual = 0;
    if (m_count == list.m_count) {
        if (m_count == 0)
            isEqual = 1;
        else
            isEqual = areEqual(m_data, list.m_data, m_count);
    }
    return isEqual;
}
