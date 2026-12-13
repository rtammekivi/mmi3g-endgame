/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN8CDDOrderC1Ev=0x088bc9e0 _Z10hbListCopyI8CDDOrderEvPT_PKS1_i=0x088bf9c4 _ZN7CHBListI8CDDOrderE6insertEiiPKS0_=0x088bfa40 _ZN7CHBListI8CDDOrderE7reserveEi=0x088bfbb8 */
#include "CHBList.h"

struct CDDOrder {
    CDDOrder();
    ~CDDOrder() {}
    CDDOrder &operator=(const CDDOrder &o) __asm__("FUN_088bd8a8");
    int m_param;
    int m_order;
};

template void CHBList<CDDOrder>::insert(int index, int n, const CDDOrder *values);
template void CHBList<CDDOrder>::reserve(int n);
