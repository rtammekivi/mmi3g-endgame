/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN9I087b4b74C1Ev=0x087b43f4 _ZN9I087b4b74D1Ev=0x087b3748 _Z10hbListCopyI9I087b4b74EvPT_PKS1_i=0x087b460c _ZN7CHBListI9I087b4b74E6insertEiiPKS0_=0x087b4b74 _ZN9I087bd4bcC1Ev=0x087bce9c _ZN9I087bd4bcD1Ev=0x087ba7c0 _Z10hbListCopyI9I087bd4bcEvPT_PKS1_i=0x087bd440 _ZN7CHBListI9I087bd4bcE6insertEiiPKS0_=0x087bd4bc _ZN9I087bf504C1Ev=0x087bd22c _ZN9I087bf504D1Ev=0x087bce34 _Z10hbListCopyI9I087bf504EvPT_PKS1_i=0x087bf488 _ZN7CHBListI9I087bf504E6insertEiiPKS0_=0x087bf504 */
#include "CHBList.h"

struct I087b4b74 {
    I087b4b74();
    ~I087b4b74();
    I087b4b74 &operator=(const I087b4b74 &e) __asm__("FUN_087b457c");
    char m_d[20];
};
template void CHBList<I087b4b74>::insert(int index, int n, const I087b4b74 *values);

struct I087bd4bc {
    I087bd4bc();
    ~I087bd4bc();
    I087bd4bc &operator=(const I087bd4bc &e) __asm__("FUN_087ba7d8");
    char m_d[36];
};
template void CHBList<I087bd4bc>::insert(int index, int n, const I087bd4bc *values);

struct I087bf504 {
    I087bf504();
    ~I087bf504();
    I087bf504 &operator=(const I087bf504 &e) __asm__("FUN_087bf220");
    char m_d[20];
};
template void CHBList<I087bf504>::insert(int index, int n, const I087bf504 *values);
