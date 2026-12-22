/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c */
#include "CISPos.h"

int CISPosMatchValue::add(int value)
{
    m_values[m_index] = value;
    if (value > 360)
        m_values[m_index] = 360;
    m_index++;
    if (m_index > MaximumAmount - 1)
        m_index = 0;
    m_amount++;
    if (m_amount > MaximumAmount - 1)
        m_amount = MaximumAmount;
    int sum = 0;
    int *next = &m_values[m_index];
    for (int i = 0; i < m_amount; i++) {
        next--;
        if (next < m_values)
            next += MaximumAmount;
        sum += *next;
    }
    m_average = sum / m_amount;
    if (m_maximum)
        m_mean = (sum + m_maximum * m_amount) / m_amount >> 1;
    else
        m_mean = m_average;
    if (m_mean > m_maximum)
        m_maximum = m_mean;
    return m_mean;
}

void CISPosMatchValue::decrease(int value)
{
    m_maximum -= value;
    if (m_maximum < 0)
        m_maximum = 0;
    if (m_maximum > 360)
        m_maximum = 360;
    add(m_maximum);
}

void CISPosMatchValue::reduce(int value)
{
    m_maximum -= value;
    if (m_maximum < 0)
        m_maximum = 0;
}

void CISPosMatchValue::inherit(const CISPosMatchValue *other)
{
    if (other) {
        reset();
        m_maximum = other->m_maximum;
        add(other->m_mean);
    } else {
        reset();
    }
}
