/* cflags: -Os -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-exceptions -fno-rtti -fno-builtin -fcheck-new */
/* asmtree-syms: _ZN13THBVectorBaseC2Ei=0x08042c2c _ZN13THBVectorBaseC1Ei=0x08042c48 _ZNK13THBVectorBase11checkInsertEiPKvi=0x08042c64 _ZNK13THBVectorBase11checkRemoveEiii=0x08042c8c _ZNK13THBVectorBase8checkPutEii=0x08042cb2 _ZNK13THBVectorBase8checkGetEii=0x08042cc6 _ZNK13THBVectorBase17calculateCapacityEi=0x08042cfc _ZN13THBVectorBase8exchangeERS_S0_=0x08042d22 */
#include <stdio.h>
#include <stdlib.h>
#include "THBVector.h"

THBVectorBase::THBVectorBase(int capacity)
{
    m_size = 0;
    m_capacity = capacity;
    if (m_capacity <= 0)
        m_capacity = 4;
}

int THBVectorBase::checkInsert(int index, const void *element, int line) const
{
    return index >= 0 && index <= m_size && element != 0;
}

int THBVectorBase::checkRemove(int from, int to, int line) const
{
    return from >= 0 && to < m_size && from <= to;
}

int THBVectorBase::checkPut(int size, int line) const
{
    return size >= 0;
}

int THBVectorBase::checkGet(int index, int line) const
{
    if (index < 0 || index >= m_size) {
        printf("THBVector::checkget Invalid parameter!");
        exit(1);
    }
    return 1;
}

int THBVectorBase::calculateCapacity(int size) const
{
    int capacity = m_capacity;

    if (capacity < size) {
        if (capacity < 4)
            capacity = 4;
        while (capacity < size)
            capacity *= 2;
    }
    return capacity;
}

void THBVectorBase::exchange(THBVectorBase &a, THBVectorBase &b)
{
    int tmp = a.m_size;
    a.m_size = b.m_size;
    b.m_size = tmp;
    tmp = a.m_capacity;
    a.m_capacity = b.m_capacity;
    b.m_capacity = tmp;
}
