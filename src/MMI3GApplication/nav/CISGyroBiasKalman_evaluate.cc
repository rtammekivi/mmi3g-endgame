/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CISGyroBiasKalman.h"
#include "CSensorPhalanx.h"

extern const char g_reset[] __asm__("s_09a1b6dc");

void CISGyroBiasKalman::reset()
{
    sensorPhalanx()->trace(3, g_reset);
    m_bias = 0;
    m_isValid = 0;
    m_temperature = 0;
    m_from = 0;
    m_to = 0;
    m_t1 = 0;
    m_t2 = 0;
    m_t3 = 0;
    m_c0 = 0;
    m_c1 = 0;
    m_c2 = 0;
    m_variance = 0;
    m_c3 = 0;
    m_count = 0;
    m_pending = 0;
    m_settledVariance = 0;
    m_lastBias = 0;
    m_lastTemperature = 0;
    initializeCovariance();
}

void CISGyroBiasKalman::evaluate()
{
    if (m_temperature < m_from)
        m_t1 = m_from;
    else if (m_temperature > m_to)
        m_t1 = m_to;
    else
        m_t1 = m_temperature;
    m_t2 = m_t1 * m_t1;
    m_t3 = m_t2 * m_t1;
    m_bias = m_c0 + m_c1 * m_t1 + m_c2 * m_t2 + m_c3 * m_t3;
    m_isValid = m_count > ValidCount && m_temperature > 0;
}

void CISGyroBiasKalman::setCoefficients(int count, short temperature, short from, short to, float c0, float c1, float c2, float c3)
{
    m_count = count;
    m_from = from;
    m_to = to;
    m_c0 = c0;
    m_c1 = c1;
    m_c2 = c2;
    m_c3 = c3;
    evaluate();
}
