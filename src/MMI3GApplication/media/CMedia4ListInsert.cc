/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN9I087cb7c4C1Ev=0x087cb328 _ZN9I087cb7c4D1Ev=0x087cb2c0 _Z10hbListCopyI9I087cb7c4EvPT_PKS1_i=0x087cb748 _ZN7CHBListI9I087cb7c4E6insertEiiPKS0_=0x087cb7c4 _ZN9I087d02c8C1Ev=0x087d0034 _ZN9I087d02c8D1Ev=0x087cff30 _Z10hbListCopyI9I087d02c8EvPT_PKS1_i=0x087d024c _ZN7CHBListI9I087d02c8E6insertEiiPKS0_=0x087d02c8 */
#include "CHBList.h"

struct I087cb7c4 {
    I087cb7c4();
    ~I087cb7c4();
    I087cb7c4 &operator=(const I087cb7c4 &e) __asm__("FUN_087cb70c");
    char m_d[12];
};
template void CHBList<I087cb7c4>::insert(int index, int n, const I087cb7c4 *values);

struct I087d02c8 {
    I087d02c8();
    ~I087d02c8();
    I087d02c8 &operator=(const I087d02c8 &e) __asm__("FUN_087d0220");
    char m_d[20];
};
template void CHBList<I087d02c8>::insert(int index, int n, const I087d02c8 *values);
