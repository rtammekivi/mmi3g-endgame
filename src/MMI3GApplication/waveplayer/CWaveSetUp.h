#ifndef CWAVESETUP_H
#define CWAVESETUP_H

#pragma interface

class CWaveSetUp {
public:
    CWaveSetUp();
    virtual ~CWaveSetUp();
    CWaveSetUp &operator=(const CWaveSetUp &other) __asm__("FUN_0854ec24");
    int operator==(const CWaveSetUp &other) const __asm__("FUN_08546a18");
    int index() const { return m_index; }
    unsigned char indexByte() const { return m_index; }
    int repeatCount() const { return m_repeatCount; }
    int pulsTime() const { return m_pulsTime; }
    unsigned short pulsTimeWord() const { return m_pulsTime; }
    int pauseTime() const { return m_pauseTime; }
    void setIndex(const unsigned char &index) { m_index = index; }
    void setRepeatCount(const unsigned short &repeatCount) { m_repeatCount = repeatCount; }
    void setPulsTime(const unsigned short &pulsTime) { m_pulsTime = pulsTime; }
    void clearPulsTime()
    {
        const unsigned short pulsTime = 0;
        setPulsTime(pulsTime);
    }
    void setPauseTime(const unsigned short &pauseTime) { m_pauseTime = pauseTime; }
    void set(unsigned char index, unsigned short repeatCount, unsigned short pulsTime,
             unsigned short pauseTime)
    {
        setIndex(index);
        setRepeatCount(repeatCount);
        setPulsTime(pulsTime);
        setPauseTime(pauseTime);
    }

private:
    unsigned char m_index;
    unsigned short m_repeatCount;
    unsigned short m_pulsTime;
    unsigned short m_pauseTime;
};

class CWaveSynthesizer {
public:
    CWaveSynthesizer();
    virtual ~CWaveSynthesizer();
    CWaveSynthesizer &operator=(const CWaveSynthesizer &other) __asm__("FUN_0854eafc");
    int operator==(const CWaveSynthesizer &other) const
    {
        bool equal = false;
        if (this != &other) {
            if (sine() == other.sine() && samplerate() == other.samplerate() && frequency() == other.frequency())
                equal = true;
        } else {
            equal = true;
        }
        return equal;
    }
    int sine() const { return m_sine; }
    int samplerate() const { return m_samplerate; }
    int frequency() const { return m_frequency; }
    void setSine(const int &sine) { m_sine = sine; }
    void setSamplerate(const int &samplerate) { m_samplerate = samplerate; }
    void setFrequency(const unsigned short &frequency) { m_frequency = frequency; }

private:
    int m_sine;
    int m_samplerate;
    unsigned short m_frequency;
};

#endif
