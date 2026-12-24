/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CSensorCorrelation.h"

float squareRoot(float value) __asm__("FUN_08049788");

float CSensorCorrelation::covariance() const
{
    if (m_count == 0)
        return 0;
    return m_sumXY / m_count - m_sumX * m_sumY / (m_count * m_count);
}

float CSensorCorrelation::varianceX() const
{
    if (m_count == 0)
        return 0;
    return m_sumXX / m_count - m_sumX * m_sumX / (m_count * m_count);
}

float CSensorCorrelation::varianceY() const
{
    if (m_count == 0)
        return 0;
    return m_sumYY / m_count - m_sumY * m_sumY / (m_count * m_count);
}

float CSensorCorrelation::correlation() const
{
    if (m_count == 0)
        return 0;
    float variance = varianceX() * varianceY();
    if (variance > 0)
        return covariance() / squareRoot(variance);
    return 0;
}
