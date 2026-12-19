/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN7CHBListI9R080939b0E6removeEii=0x080939b0 _ZN7CHBListI9R08996ffcE6removeEii=0x08996ffc _ZN7CHBListI9R08d145a0E6removeEii=0x08d145a0 _ZN7CHBListI9R08da2010E6removeEii=0x08da2010 */
#include "CHBList.h"

struct R080939b0 {
    int m_d[3];
};

template <> void CHBList<R080939b0>::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 779))
        return;
    int i = last + 1;
    int j = first;
    while (i < m_count)
        m_data[j++] = m_data[i++];
    m_count += first - last - 1;
}


struct R08996ffc {
    int m_d[3];
};

template <> void CHBList<R08996ffc>::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 779))
        return;
    int i = last + 1;
    int j = first;
    while (i < m_count)
        m_data[j++] = m_data[i++];
    m_count += first - last - 1;
}


struct R08d145a0 {
    int m_d[3];
};

template <> void CHBList<R08d145a0>::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 779))
        return;
    int i = last + 1;
    int j = first;
    while (i < m_count)
        m_data[j++] = m_data[i++];
    m_count += first - last - 1;
}


struct R08da2010 {
    int m_d[3];
};

template <> void CHBList<R08da2010>::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 779))
        return;
    int i = last + 1;
    int j = first;
    while (i < m_count)
        m_data[j++] = m_data[i++];
    m_count += first - last - 1;
}

