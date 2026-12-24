#ifndef CSENSORWHEEL_H
#define CSENSORWHEEL_H

class CSensorWheelMotion;

struct CSensorWheelTelegram {
    unsigned short m_flags;
    unsigned short m_count1;
    unsigned short m_count2;
    unsigned short m_count3;
    unsigned short m_count4;
    unsigned short m_time;
};

struct CSensorWheelData {
    unsigned short m_time;
    unsigned short m_2;
    unsigned short m_count1;
    unsigned short m_count2;
    unsigned short m_count3;
    unsigned short m_count4;
    unsigned short m_12;
};

class CSensorWheel {
public:
    CSensorWheel();
    void restart() __asm__("FUN_09374e78");
    void clear() __asm__("FUN_09374ea2");
    void update(const CSensorWheelData &data, CSensorWheelMotion &motion) __asm__("FUN_0937583c");
    void initialize() __asm__("FUN_09374dfc");
    void write(CSensorWheelTelegram &telegram) const __asm__("FUN_09374d9c");
    int checkCount(const CSensorWheelData &data) __asm__("FUN_09374eb0");
    int checkWheels() __asm__("FUN_09374fcc");
    float distance() const __asm__("FUN_0937517c");
    int axisDifference() const __asm__("FUN_0937576c");
    int updateCount() const __asm__("FUN_09375f48");
    float scale() const __asm__("FUN_09375f58");
    void trace() const __asm__("FUN_09375acc");
    void restore(int isValid, const CSensorWheelMotion &motion) __asm__("FUN_093757ac");
    int addCounts(unsigned short count1, unsigned short count2, unsigned short count3, unsigned short count4) __asm__("FUN_093751f4");
    void correctJitter(unsigned short *time) __asm__("FUN_093756a4");
    float period() const __asm__("FUN_09374d14");
    float metresPerCount() const __asm__("FUN_09374d78");
    unsigned short count(unsigned index) const __asm__("FUN_09375a58");

private:
    unsigned short m_count1;
    unsigned short m_count2;
    unsigned short m_count3;
    unsigned short m_count4;
    int m_hasData;
    int m_secondWheel;
    int m_secondAxis;
    unsigned short m_time;
    unsigned short m_delta1;
    unsigned short m_delta2;
    unsigned short m_delta3;
    unsigned short m_delta4;
    unsigned short m_lastCount1;
    unsigned short m_lastCount2;
    unsigned short m_lastCount3;
    unsigned short m_lastCount4;
    unsigned short m_lastTime;
    unsigned short m_oldCount1;
    unsigned short m_oldCount2;
    unsigned short m_oldCount3;
    unsigned short m_oldCount4;
    unsigned short m_oldTime;
    int m_52;
    int m_updateCount;
    float m_period;
    int m_invalidCount;
    unsigned m_jitterCount;
};

#endif
