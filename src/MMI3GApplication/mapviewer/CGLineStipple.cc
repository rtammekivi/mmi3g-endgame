/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN13CGLineStippleC1Ev=0x080c488c _ZN13CGLineStippleC1Ejf=0x080c492c */
#include "CGLineStipple.h"

unsigned char CGLineStipple::runLength() const
{
    unsigned char amount = 0;
    if ((m_pattern != 0 && m_pattern != 0xffffffff) != 0) {
        unsigned bit = m_bit;
        const unsigned start = bit;
        const int isSet = (m_pattern & bit) != 0;
        do {
            if (bit == 0x80000000)
                bit = 1;
            else
                bit <<= 1;
            amount++;
            if (((m_pattern & bit) != 0) != isSet)
                break;
        } while (bit != start);
    }
    return amount;
}

CGLineStipple::CGLineStipple()
    : m_length(1.0f), m_pattern(0xffffffff), m_bit(1)
{
    reset();
}

CGLineStipple::CGLineStipple(unsigned pattern, float length)
    : m_length(length), m_pattern(pattern), m_bit(1)
{
    reset();
}

void CGLineStipple::restart()
{
    m_bit = 1;
    m_run = runLength() * m_length;
    m_covered = 0.0f;
    m_isStarted = 0;
}

void CGLineStipple::advance(float distance)
{
    m_covered += distance;
    while (m_covered >= m_length) {
        if (m_bit == 0x80000000)
            m_bit = 1;
        else
            m_bit <<= 1;
        m_covered -= m_length;
    }
    m_run = runLength() * m_length;
}
