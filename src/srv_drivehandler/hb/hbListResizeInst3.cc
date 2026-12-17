/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: __movstrSI12_i4=0x08074460 _ZN7CHBListI9E08046dccE7reserveEi=0x08046d5c _ZN7CHBListI9E08046dccE6resizeEiRKS0_=0x08046dcc _ZN7CHBListI9E0804fa9cE7reserveEi=0x0804fa2c _ZN7CHBListI9E0804fa9cE6resizeEiRKS0_=0x0804fa9c */
#include "CHBList.h"


struct E08046dcc { short v; };
template <> void CHBList<E08046dcc>::reserve(int n);
template void CHBList<E08046dcc>::resize(int n, const E08046dcc &fill);

struct E0804fa9c { int v; };
template <> void CHBList<E0804fa9c>::reserve(int n);
template void CHBList<E0804fa9c>::resize(int n, const E0804fa9c &fill);
