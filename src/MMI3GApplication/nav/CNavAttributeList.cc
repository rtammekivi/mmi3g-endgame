/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memmove=0x0804929c _ZN13CNavAttributeC1Ev=0x08f35502 */
#include "CNavAttributeList.h"

extern "C" void *memmove(void *target, const void *source, unsigned int size);

CNavAttribute::CNavAttribute() : m_type(None), m_wide(0)
{
}

CNavAttribute CNavAttributeList::first() const
{
    if (isEmpty())
        return CNavAttribute();
    return m_attributes[0];
}

void CNavAttributeList::removeFirst()
{
    if (isEmpty())
        return;
    if (m_count == 1) {
        m_count = 0;
        return;
    }
    m_count--;
    memmove(m_attributes, m_attributes + 1, m_count * sizeof(CNavAttribute));
}
