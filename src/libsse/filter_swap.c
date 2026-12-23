#include "sse.h"

typedef struct {
    int rows;
    float gainMax;
    char pad0[100];
    float better, worse, muchWorse;
} SwapParams;

void filter_swap(const Complex *const trial, Complex *saved, Complex *const *const bank,
    Complex *const *const savedBank, const float *power, const float *target, const float *noise, const float *error,
    float *savedError, const float *echo, const float *echoNoise, float *gain, float *weight, int *score, int *age,
    const int *index, const int bins, const int n, const SwapParams *params)
{
    int i, j, k, points;
    int total = 0;
    float x, y;
    const int rows = params->rows;
    const float better = params->better, worse = params->worse, muchWorse = params->muchWorse,

                gainMax = params->gainMax;
    for (i = 0; i < n; i++) {
        k = index[i];
        points = score[i];
        if (points > 0)
            points--;
        if (points < 0)
            points++;
        if (echo[k] > echoNoise[k] * 3.0f && power[k] > noise[k] * 3.0f) {
            y = savedError[i];
            x = error[k];
            if (y > x) {
                points += 2;
                if (y > better * x)
                    points = 1000;
            }
            if (x > worse * y) {
                points -= 2;
                if (x > muchWorse * y)
                    points = -1000;
            }
        }
        score[i] = points;
        total += points;
    }
    if (total > 59) {
        for (i = 0; i < n; i++) {
            k = index[i];
            saved[i] = trial[k];
            savedError[i] = error[k];
            score[i] = 0;
            for (j = 0; j < rows; j++)
                savedBank[j][i] = bank[j][k];
        }
    }
    if (total <= -100) {
        if (total <= -900) {
            for (k = 0; k < bins; k++) {
                if (error[k] > power[k] * gain[k]) {
                    gain[k] = target[k] * error[k];
                    if (gain[k] > gainMax)
                        gain[k] = gainMax;
                    weight[k] = 1.0f;
                } else {
                    gain[k] *= 0.7f;
                    weight[k] = 1.0f;
                }
            }
        } else {
            for (k = 0; k < bins; k++) {
                gain[k] *= 1.4f;
                if (gain[k] > gainMax) {
                    gain[k] = gainMax;
                    weight[k] = 1.0f;
                }
            }
        }
        StarRec_PAL_memset(score, 0, n * 4);
    }
    for (k = 0; k < bins; k++) {
        if (age[k] > 80) {
            for (j = 0; j < rows; j++) {
                bank[j][k].re *= 0.7f;
                bank[j][k].im *= 0.7f;
            }
            age[k] = 0;
        }
    }
}
