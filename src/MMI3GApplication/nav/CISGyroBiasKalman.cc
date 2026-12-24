/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN17CISGyroBiasKalmanC1Ev=0x0937a514 _ZN7CKalmanILi5EEC2Ev=0x0937a44c _ZTV17CISGyroBiasKalman=0x09a1b61c _ZN7CKalmanILi5EE7predictEi=0x0937b084 _ZN7CKalmanILi5EE7correctEiff=0x0937ab24 absolute=0x08049f68 */
#include "CISGyroBiasKalman.h"
#include "CSensorPhalanx.h"

extern "C" float absolute(float value);
extern const char formatBias[] __asm__("s_09a1b700");
extern const char textIllegalNumber[] __asm__("s_09a1b730");
extern const char textCoefficientsExceeded[] __asm__("s_09a1b75c");
extern const char textBiasExceeded[] __asm__("s_09a1b78c");
extern const char textNegativeVariances[] __asm__("s_09a1b7b4");
extern const char textUnlikelyBias[] __asm__("s_09a1b7dc");

CISGyroBiasKalman::CISGyroBiasKalman()
    : m_bias(0), m_isValid(0), m_temperature(0), m_from(0), m_to(0), m_t1(0), m_t2(0), m_t3(0), m_c0(0), m_c1(0), m_c2(0),
      m_c3(0), m_count(0), m_pending(0), m_variance(0), m_settledVariance(0), m_lastBias(0), m_lastTemperature(0)
{
}

void CISGyroBiasKalman::initializeCovariance()
{
    m_covariance[0][0] = 0.1f;
    m_covariance[1][1] = 0.1f;
    m_covariance[2][2] = 1e-3f;
    m_covariance[3][3] = 1e-6f;
    m_covariance[4][4] = 1e-9f;
    if (m_count > SettledCount)
        m_covariance[0][0] = 0.01f;
    int i;
    for (i = 0; i < Size; i++) {
        for (int j = 0; j < Size; j++)
            if (i != j)
                m_covariance[i][j] = 0;
        m_covariance[i][i] *= m_covariance[i][i];
    }
    m_noise[0] = 1e-6f;
    m_noise[1] = 1e-5f;
    m_noise[2] = 1e-6f;
    m_noise[3] = 1e-8f;
    m_noise[4] = 1e-10f;
    for (i = 0; i < Size; i++)
        m_noise[i] *= m_noise[i];
    m_variance = 0.0019038587f;
    m_settledVariance = 0.12184696f;
    m_temperature = 0;
}

int CISGyroBiasKalman::load(CSensorDataReader &reader)
{
    if (reader.identifier() == 1200) {
        m_count = reader.readInteger();
        return 1;
    }
    if (reader.identifier() == 1201) {
        m_from = reader.readShort();
        return 1;
    }
    if (reader.identifier() == 1202) {
        m_to = reader.readShort();
        return 1;
    }
    if (reader.identifier() == 1203)
        return 1;
    if (reader.identifier() == 1210) {
        m_c0 = reader.readFloat();
        return 1;
    }
    if (reader.identifier() == 1211) {
        m_c1 = reader.readFloat();
        return 1;
    }
    if (reader.identifier() == 1212) {
        m_c2 = reader.readFloat();
        return 1;
    }
    if (reader.identifier() == 1213) {
        m_c3 = reader.readFloat();
        return 1;
    }
    if (reader.identifier() == 1294) {
        initializeCovariance();
        evaluate();
        return 1;
    }
    return 0;
}

void CISGyroBiasKalman::trace() const
{
    sensorPhalanx()->trace(TRACE_ALWAYS, formatBias, m_count, m_from, m_to, m_temperature, m_c0, m_c1, m_c2, m_c3);
}

int CISGyroBiasKalman::check()
{
    if ((*(const int *)&m_bias & 0x7f800000) == 0x7f800000) {
        sensorPhalanx()->trace(TRACE_IMPORTANT, textIllegalNumber, m_bias);
        reset();
        return 0;
    }
    float low = polynomial(m_from);
    float high = polynomial(m_to);
    if (absolute(low) > 0.055850532f || absolute(high) > 0.055850532f) {
        sensorPhalanx()->trace(TRACE_IMPORTANT, textCoefficientsExceeded);
        reset();
        return 0;
    }
    if (absolute(m_bias) > 0.055850532f) {
        sensorPhalanx()->trace(TRACE_IMPORTANT, textBiasExceeded);
        reset();
        return 0;
    }
    for (int i = 0; i < Size; i++) {
        if (m_covariance[i][i] < 0) {
            sensorPhalanx()->trace(TRACE_IMPORTANT, textNegativeVariances);
            initializeCovariance();
            return 0;
        }
    }
    return 1;
}

int CISGyroBiasKalman::addBias(float bias)
{
    if (m_temperature == 0.0f)
        return 0;
    if (absolute(bias) > 0.055850532f) {
        sensorPhalanx()->trace(TRACE_WARNING, textUnlikelyBias, bias);
        return 0;
    }
    if (++m_pending > 2)
        return 0;
    if (m_count == 0)
        m_c0 = bias;
    m_count++;
    if (m_temperature < m_from || m_from == 0.0f)
        m_from = m_temperature;
    if (m_temperature > m_to || m_to == 0.0f)
        m_to = m_temperature;
    evaluate();
    m_transition[0][0] = -1.0f;
    m_transition[0][1] = 1.0f;
    m_transition[0][2] = m_t1;
    m_transition[0][3] = m_t2;
    m_transition[0][4] = m_t3;
    predict(1);
    correct(0, bias - m_bias, m_count > SettledCount ? m_settledVariance : m_variance);
    evaluate();
    m_lastBias = bias;
    m_lastTemperature = m_temperature;
    return check();
}
