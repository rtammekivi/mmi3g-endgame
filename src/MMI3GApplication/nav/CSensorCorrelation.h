#ifndef CSENSORCORRELATION_H
#define CSENSORCORRELATION_H

class CSensorCorrelation {
public:
    CSensorCorrelation();
    void clear() __asm__("FUN_09380fe0");
    void add(float x, float y) __asm__("FUN_09381010");
    float covariance() const __asm__("FUN_09381064");
    float varianceX() const __asm__("FUN_093810e4");
    float varianceY() const __asm__("FUN_0938115c");
    float correlation() const __asm__("FUN_093811d8");
    unsigned count() const __asm__("FUN_09375b3c");

private:
    float m_sumX;
    float m_sumY;
    float m_sumXX;
    float m_sumXY;
    float m_sumYY;
    unsigned m_count;
};

#endif
