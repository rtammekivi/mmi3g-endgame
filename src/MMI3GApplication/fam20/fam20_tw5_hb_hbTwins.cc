/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN9S0936167caSERKS_=0x0936167c _ZdaPv=0x0807e79c _ZN7CHBListI9D0806ecb8ED1Ev=0x0806ecb8 */
#include "CHBList.h"

struct E12 {
    int a, b, c;
};

struct D0806ecb8 { ~D0806ecb8() {} int m_d[4]; };
template CHBList<D0806ecb8>::~CHBList();
