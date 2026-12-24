#ifndef CISGYROBIASKALMAN_H
#define CISGYROBIASKALMAN_H

#pragma interface

#include "CKalman.h"

class CISGyroBiasKalman : public CKalman<5>, public CSensorStorage {
public:
    CISGyroBiasKalman();
    virtual void applyCorrection(int row);
    virtual void updateTransition();
    virtual void multiplyLeft();
    virtual void multiplyRight();
    virtual void clear() __asm__("FUN_0937a73c");
    virtual int load(CSensorDataReader &reader) __asm__("FUN_0937a854");
    virtual void save(CSensorDataWriter &writer) const;

    void reset() __asm__("FUN_0937a6a0");
    void initializeCovariance() __asm__("FUN_0937a594");
    void evaluate() __asm__("FUN_0937a75c");
    void setCoefficients(int count, short temperature, short from, short to, float c0, float c1, float c2, float c3)
        __asm__("FUN_0937a80c");
    void trace() const __asm__("FUN_0937aa5c");
    int check() __asm__("FUN_0937ac24");
    int addBias(float bias) __asm__("FUN_0937b0c0");
    void range(int &from, int &current, int &to) const __asm__("FUN_0937aff8");
    void coefficients(float &c0, float &c1, float &c2, float &c3) const __asm__("FUN_0937b01a");

    int setTemperature(short temperature) __asm__("FUN_0937adc4");
    int isInRange() const __asm__("FUN_0937b3bc");
    int isUsed() const { return m_count > 0; }
    int isValid() const { return m_isValid; }
    float bias() const { return m_bias; }
    float biasVariance() const { return m_covariance[0][0]; }
    short temperature() const { return m_temperature; }

private:
    enum { SettledCount = 100, ValidCount = 9 };

    float polynomial(float temperature) const
    {
        return m_c0 + m_c1 * temperature + m_c2 * temperature * temperature + m_c3 * temperature * temperature * temperature;
    }

    float m_bias;
    int m_isValid;
    short m_temperature;
    short m_from;
    short m_to;
    float m_t1;
    float m_t2;
    float m_t3;
    float m_c0;
    float m_c1;
    float m_c2;
    float m_c3;
    int m_count;
    int m_pending;
    float m_variance;
    float m_settledVariance;
    float m_lastBias;
    short m_lastTemperature;
};

#endif
