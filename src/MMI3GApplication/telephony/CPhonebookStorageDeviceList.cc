/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9THBVectorI23CPhonebookStorageDeviceEC1Ev=0x089a2530 _ZN9THBVectorI23CPhonebookStorageDeviceE6removeEii=0x089a11bc _ZNK9THBVectorI23CPhonebookStorageDeviceE10checkRangeEiii=0x08084924 */

#include "CPhonebookStorage.h"

template <class T> THBVector<T>::THBVector() : m_count(0), m_capacity(0), m_data(0), m_default()
{
}

template <class T> void THBVector<T>::remove(int first, int last)
{
    if (checkRange(first, last, 779)) {
        int i = last + 1;
        int j = first;
        while (i < m_count)
            m_data[j++] = m_data[i++];
        m_count -= (last - first + 1);
    }
}

template THBVector<CPhonebookStorageDevice>::THBVector();
template void THBVector<CPhonebookStorageDevice>::remove(int first, int last);
