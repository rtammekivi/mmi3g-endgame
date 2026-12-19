/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyI9Ra85cdd30EvPT_PKS1_i=0x0857678c _ZN7CHBListI9Ra85cdd30E7reserveEi=0x085cdd30 _ZN7CHBListI9Ra85cdd30E6resizeEiRKS0_=0xa85cdd30 _Z10hbListCopyI9Ra869cab4EvPT_PKS1_i=0x0869c308 _ZN7CHBListI9Ra869cab4E7reserveEi=0x0869cab4 _ZN7CHBListI9Ra869cab4E6resizeEiRKS0_=0xa869cab4 _Z10hbListCopyI9Ra899fe60EvPT_PKS1_i=0x0899fe00 _ZN7CHBListI9Ra899fe60E7reserveEi=0x0899fe60 _ZN7CHBListI9Ra899fe60E6resizeEiRKS0_=0xa899fe60 _Z10hbListCopyI9Ra8d2e8a4EvPT_PKS1_i=0x08124ec4 _ZN7CHBListI9Ra8d2e8a4E7reserveEi=0x08d2e8a4 _ZN7CHBListI9Ra8d2e8a4E6resizeEiRKS0_=0xa8d2e8a4 */
#include "CHBList.h"

struct Ra85cdd30 {
    int m_d[2];
};

template void CHBList<Ra85cdd30>::reserve(int n);
template void CHBList<Ra85cdd30>::resize(int n, const Ra85cdd30 &fill);


struct Ra869cab4 {
    int m_d[2];
};

template void CHBList<Ra869cab4>::reserve(int n);
template void CHBList<Ra869cab4>::resize(int n, const Ra869cab4 &fill);


struct Ra899fe60 {
    int m_d[2];
};

template void CHBList<Ra899fe60>::reserve(int n);
template void CHBList<Ra899fe60>::resize(int n, const Ra899fe60 &fill);


struct Ra8d2e8a4 {
    int m_d[2];
};

template void CHBList<Ra8d2e8a4>::reserve(int n);
template void CHBList<Ra8d2e8a4>::resize(int n, const Ra8d2e8a4 &fill);

