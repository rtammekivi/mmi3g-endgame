#ifndef CSENSORWHEELMOTION_H
#define CSENSORWHEELMOTION_H

class CSensorWheelMotion {
public:
    CSensorWheelMotion();
    void invalidate() __asm__("FUN_09381964");
    void initialize() __asm__("FUN_093818e0");
    void add(float time, float counts, int difference) __asm__("FUN_09381aa4");
    void evaluate(float time) __asm__("FUN_09381984");

    int isValid() const { return m_isValid; }
    float distance() const
    {
        if (m_isValid)
            return m_distance;
        return 0;
    }
    float angle() const
    {
        if (m_isValid)
            return m_angle;
        return 0;
    }

    int m_isValid;
    float m_distance;
    float m_angle;

    float speed() const { return m_speed; }
    float acceleration() const { return m_acceleration; }
    float turnRate() const { return m_turnRate; }

private:
    enum { SampleCount = 10 };

    short m_ignoredCount;
    float m_speed;
    float m_lastSpeed;
    float m_acceleration;
    int m_28;
    int m_32;
    float m_36;
    float m_turnRate;
    float m_distances[SampleCount];
    int m_differences[SampleCount];
    float m_times[SampleCount];
    unsigned short m_sampleCount;
    unsigned short m_nextSample;
    int m_lastWheelSpeed;
};

class CSensorStandstill {
public:
    CSensorStandstill();
    void update(const CSensorWheelMotion &motion) __asm__("FUN_09381850");
    int isActive() const { return m_state != 0; }
    void countDown()
    {
        if (m_state > 0)
            m_state--;
    }

private:
    int m_state;
};

#endif
