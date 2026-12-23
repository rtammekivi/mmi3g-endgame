/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc _ZN16CKdvMetaArrayPosC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeaderP16SKdvMetaArrayPos=0x08ed69a6 _ZN16CKdvMetaArrayPosD1Ev=0x08ed6994 _ZN13CKdvMetaArrayC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeader=0x08ed7124 _ZN13CKdvMetaArrayC1EP16CKdvSubArrayPoolPK19SKdvMetaArrayHeader=0x08ed713a _ZN13CKdvMetaArrayD1Ev=0x08ed7150 _ZN21CKdvMetaArrayIteratorC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeaderi=0x08ed743c */
#include "CKdvMetaArray.h"

CKdvMetaArrayIterator CKdvMetaArray::begin() const
{
    return CKdvMetaArrayIterator(m_pool, m_header, 0);
}

CKdvMetaArrayIterator CKdvMetaArray::end() const
{
    return CKdvMetaArrayIterator(m_pool, m_header, -1);
}

static inline int isSame(const SKdvMetaArrayPos *first, const SKdvMetaArrayPos *second)
{
    return first->m_position == second->m_position;
}

int CKdvMetaArrayIterator::operator!=(const CKdvMetaArrayIterator &other) const
{
    return isSame(m_current.m_position, other.m_current.m_position) ^ 1;
}
