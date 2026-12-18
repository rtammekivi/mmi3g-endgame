#ifndef NDR_KALMAN_H
#define NDR_KALMAN_H

#include <string.h>

class CIFFDataBlock;

class CPersistent {
public:
    virtual void Save(CIFFDataBlock *b) = 0;
    virtual void Clear() = 0;
    virtual int Load(CIFFDataBlock *b) = 0;
};

template <int N> class CKalman {
public:
    CKalman();
    virtual void Correct(int i) = 0;
    virtual void Transition() = 0;
    virtual void PredictState();
    virtual void PredictCov();
    void AddRow(int i, int j);
    void AddCol(int i, int j);
    void AddNoise(int n);
    void Predict(int n);
    void Measure(int i, float innov, float r);

    float mP[N][N];
    float mPold[N][N];
    float mA[N][N];
    float mDx[N];
    float mQ[N];
    float mH[N][N];
    float mV[N];
};

template <int N> CKalman<N>::CKalman() : mP(), mPold(), mA(), mDx(), mQ()
{
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            mP[i][j] = 0.0f;
            mPold[i][j] = 0.0f;
            mA[i][j] = 0.0f;
            mH[i][j] = 0.0f;
        }
        mDx[i] = 0.0f;
        mQ[i] = 0.0f;
        mV[i] = 0.0f;
    }
}

template <int N> void CKalman<N>::PredictState()
{
    memcpy(mPold, mP, sizeof(mPold));
}

template <int N> void CKalman<N>::AddRow(int i, int j)
{
    int k;
    for (k = 0; k < N; k++)
        mPold[i][k] += mA[i][j] * mP[j][k];
}

template <int N> void CKalman<N>::PredictCov()
{
    int i, j;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            mP[i][j] = mPold[i][j];
}

template <int N> void CKalman<N>::AddCol(int i, int j)
{
    int k;
    for (k = 0; k < N; k++)
        mP[k][i] += mA[i][j] * mPold[k][j];
}

template <int N> void CKalman<N>::AddNoise(int n)
{
    int i;
    for (i = 0; i < N; i++)
        mP[i][i] += mQ[i] * n;
}

template <int N> void CKalman<N>::Predict(int n)
{
    Transition();
    PredictState();
    PredictCov();
    AddNoise(n);
}

template <int N> void CKalman<N>::Measure(int i, float innov, float r)
{
    float k[N][N];
    float s = mP[i][i] + r;
    if (s == 0.0f)
        return;
    s = 1.0f / s;
    for (int j = 0; j < N; j++)
        k[i][j] = mP[i][j] * s;
    for (int j = 0; j < N; j++)
        for (int l = 0; l < N; l++)
            mPold[j][l] = mP[j][i] * k[i][l];
    for (int j = 0; j < N; j++)
        for (int l = 0; l < N; l++)
            mP[j][l] -= mPold[j][l];
    for (int j = 0; j < N; j++)
        mDx[j] = k[i][j] * innov;
    Correct(i);
}

#endif
