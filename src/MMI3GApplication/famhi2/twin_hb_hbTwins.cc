/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN9S0936167caSERKS_=0x0936167c _ZdaPv=0x0807e79c _ZN7CHBListI9D09323aecED1Ev=0x09323aec */
#include "CHBList.h"

struct E12 {
    int a, b, c;
};

struct D09323aec { ~D09323aec() {} int m_d[4]; };
template CHBList<D09323aec>::~CHBList();
