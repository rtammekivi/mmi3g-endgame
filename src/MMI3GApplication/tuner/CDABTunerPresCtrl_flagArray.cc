/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZN13CDABFlagArrayC1Ej=0x088bbb5c */

#include "CDABTunerPresCtrl.h"

void CDABFlagArray::set(unsigned index)
{
    if (index < m_count)
        m_data[index / 32] |= 1 << (index % 32);
}

void CDABFlagArray::clear(unsigned index)
{
    if (index < m_count)
        m_data[index / 32] &= ~(1 << (index % 32));
}

void CDABFlagArray::clearAll()
{
    for (int i = m_count / 32 - 1; i >= 0; i--)
        m_data[i] = 0;
}

int CDABFlagArray::test(unsigned index) const
{
    if (index < m_count)
        return (m_data[index / 32] & (1 << (index % 32))) != 0;
    return 0;
}

CDABFlagArray::CDABFlagArray(unsigned count) : m_data(0), m_count(0)
{
    unsigned words = count / 32;
    if (count % 32)
        words++;
    m_data = new unsigned[words];
    m_count = words * 32;
    clearAll();
}
