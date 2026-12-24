#ifndef CKALMAN_H
#define CKALMAN_H

#pragma interface

extern "C" void *memset(void *destination, int value, unsigned size);
extern "C" void *memcpy(void *destination, const void *source, unsigned size);

class CSensorDataReader;
class CSensorDataWriter;

class CSensorStorage {
public:
    virtual void clear() = 0;
    virtual int load(CSensorDataReader &reader) = 0;
    virtual void save(CSensorDataWriter &writer) const = 0;
};

template <int N>
class CKalman {
public:
    CKalman();
    virtual void applyCorrection(int row) = 0;
    virtual void updateTransition();
    virtual void multiplyLeft();
    virtual void multiplyRight();

    void predict(int isTransitionKnown);
    void correct(int row, float innovation, float variance);
    void addRow(int row, int column);
    void addColumn(int row, int column);
    void takeWork();

protected:
    enum { Size = N };

    float m_covariance[N][N];
    float m_work[N][N];
    float m_transition[N][N];
    float m_correction[N];
    float m_noise[N];
    float m_344[N][N];
    float m_444[N];
};

#endif
