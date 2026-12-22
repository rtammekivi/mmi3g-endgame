/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _Z10hbListCopyI13CDVDTestBlockEvPT_PKS1_i=0x085e1e40 _ZN7CHBListI13CDVDTestBlockE6insertEiiPKS0_=0x085e1eb0 _ZN13CDVDTestBlockC1Ev=0x085e18cc _Z10hbListCopyI9CDMSValueEvPT_PKS1_i=0x085c0f28 _ZN7CHBListI9CDMSValueE6insertEiiPKS0_=0x085c27f4 _ZN9CDMSValueC1Ev=0x0832ccb8 */
#include "CHBList.h"

struct CDVDTestBlock {
    CDVDTestBlock();

    float m_time;
    unsigned char m_flags;
    int m_value;
};

template void CHBList<CDVDTestBlock>::insert(int index, int n, const CDVDTestBlock *values);

struct CDMSValue {
    CDMSValue();

    int m_0[5];
};

template void CHBList<CDMSValue>::insert(int index, int n, const CDMSValue *values);
