/* asmtree-syms: _ZTV7CKalman=0x08094950 _ZN7CKalmanC2Ev=0x08073394 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include <math.h>
#include <string.h>
#include "../CIFFDataBlock.h"
#include "../SenTrace.h"

class CPersistent {
public:
    virtual void Save(CIFFDataBlock *b) = 0;
    virtual void Clear() = 0;
    virtual int Load(CIFFDataBlock *b) = 0;
};

class CKalman {
public:
    CKalman();
    virtual void Correct(int i) = 0;
    virtual void Transition() = 0;
    virtual void PredictState() __asm__("FUN_08073d40");
    virtual void PredictCov() __asm__("FUN_08073e00");
    void AddRow(int i, int j) __asm__("FUN_08073d5c");
    void AddCol(int i, int j) __asm__("FUN_08073e38");
    void AddNoise(int n) __asm__("FUN_08073f1c");
    void Predict(int n) __asm__("FUN_08073f5c");
    void Measure(int i, float innov, float r) __asm__("FUN_080739e8");

    float mP[5][5];
    float mPold[5][5];
    float mA[5][5];
    float mDx[5];
    float mQ[5];
    float mH[5][5];
    float mV[5];
};

CKalman::CKalman()
{
    int i, j;
    memset(mP, 0, sizeof(mP));
    memset(mPold, 0, sizeof(mPold));
    memset(mA, 0, sizeof(mA));
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            mP[i][j] = 0.0f;
            mA[i][j] = 0.0f;
            mH[i][j] = 0.0f;
            mPold[i][j] = 0.0f;
        }
        mDx[i] = 0.0f;
        mQ[i] = 0.0f;
        mV[i] = 0.0f;
    }
}

