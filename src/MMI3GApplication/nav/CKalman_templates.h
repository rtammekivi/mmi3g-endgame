#ifndef CKALMAN_TEMPLATES_H
#define CKALMAN_TEMPLATES_H

#include "CKalman.h"

template <int N>
CKalman<N>::CKalman()
{
    memset(m_covariance, 0, sizeof m_covariance);
    memset(m_work, 0, sizeof m_work);
    memset(m_transition, 0, sizeof m_transition);
    memset(m_correction, 0, sizeof m_correction);
    memset(m_noise, 0, sizeof m_noise);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            m_covariance[i][j] = 0;
            m_work[i][j] = 0;
            m_transition[i][j] = 0;
            m_344[i][j] = 0;
        }
        m_correction[i] = 0;
        m_noise[i] = 0;
        m_444[i] = 0;
    }
}

template <int N>
void CKalman<N>::correct(int row, float innovation, float variance)
{
    float sum = m_covariance[row][row] + variance;
    if (sum == 0)
        return;
    float gain[N][N];
    int i;
    float factor = 1 / sum;
    for (i = 0; i < N; i++)
        gain[row][i] = m_covariance[row][i] * factor;
    for (i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            m_work[i][j] = gain[row][j] * m_covariance[i][row];
    for (i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            m_covariance[i][j] -= m_work[i][j];
    for (i = 0; i < N; i++)
        m_correction[i] = gain[row][i] * innovation;
    applyCorrection(row);
}

template <int N>
void CKalman<N>::addRow(int row, int column)
{
    for (int i = 0; i < N; i++)
        m_work[row][i] += m_transition[row][column] * m_covariance[column][i];
}

template <int N>
void CKalman<N>::addColumn(int row, int column)
{
    float factor = m_transition[row][column];
    for (int i = 0; i < N; i++)
        m_covariance[i][row] += m_work[i][column] * factor;
}

template <int N>
void CKalman<N>::takeWork()
{
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            m_covariance[i][j] = m_work[i][j];
}

#endif
