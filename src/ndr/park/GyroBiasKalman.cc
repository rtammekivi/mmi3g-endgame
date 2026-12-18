/* asmtree-syms: _ZTV7CKalmanILi5EE=0x08094950 _ZN7CKalmanILi5EEC2Ev=0x08073394 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include "../Kalman.h"

template <int N> CKalman<N>::CKalman()
{
    int i, j;
    memset(mP, 0, sizeof(mP));
    memset(mPold, 0, sizeof(mPold));
    memset(mA, 0, sizeof(mA));
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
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

template CKalman<5>::CKalman();
