/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN9I084a45b4C1Ev=0x084a22f8 _Z10hbListCopyI9I084a45b4EvPT_PKS1_i=0x084a4538 _ZN7CHBListI9I084a45b4E6insertEiiPKS0_=0x084a45b4 _ZN9I084a5d60C1Ev=0x084a316c _Z10hbListCopyI9I084a5d60EvPT_PKS1_i=0x084a5b24 _ZN7CHBListI9I084a5d60E6insertEiiPKS0_=0x084a5d60 _ZN9I084a6170C1Ev=0x084a2f74 _Z10hbListCopyI9I084a6170EvPT_PKS1_i=0x084a5f34 _ZN7CHBListI9I084a6170E6insertEiiPKS0_=0x084a6170 _ZN9I084b5fe4C1Ev=0x084af774 _Z10hbListCopyI9I084b5fe4EvPT_PKS1_i=0x084b5f68 _ZN7CHBListI9I084b5fe4E6insertEiiPKS0_=0x084b5fe4 _ZN9I084ba010C1Ev=0x084b3ce8 _Z10hbListCopyI9I084ba010EvPT_PKS1_i=0x084b9dd4 _ZN7CHBListI9I084ba010E6insertEiiPKS0_=0x084ba010 _ZN9I084ba420C1Ev=0x084b3ae8 _Z10hbListCopyI9I084ba420EvPT_PKS1_i=0x084ba1e4 _ZN7CHBListI9I084ba420E6insertEiiPKS0_=0x084ba420 _ZN9I084ba830C1Ev=0x084b3938 _Z10hbListCopyI9I084ba830EvPT_PKS1_i=0x084ba5f4 _ZN7CHBListI9I084ba830E6insertEiiPKS0_=0x084ba830 _ZN9I084bac40C1Ev=0x084b3788 _Z10hbListCopyI9I084bac40EvPT_PKS1_i=0x084baa04 _ZN7CHBListI9I084bac40E6insertEiiPKS0_=0x084bac40 _ZN9I084bb050C1Ev=0x084b35d8 _Z10hbListCopyI9I084bb050EvPT_PKS1_i=0x084bae14 _ZN7CHBListI9I084bb050E6insertEiiPKS0_=0x084bb050 _ZN9I084bb460C1Ev=0x084b3428 _Z10hbListCopyI9I084bb460EvPT_PKS1_i=0x084bb224 _ZN7CHBListI9I084bb460E6insertEiiPKS0_=0x084bb460 _ZN9I084bb870C1Ev=0x084b3268 _Z10hbListCopyI9I084bb870EvPT_PKS1_i=0x084bb634 _ZN7CHBListI9I084bb870E6insertEiiPKS0_=0x084bb870 _ZN9I084c0408C1Ev=0x084be2a4 _Z10hbListCopyI9I084c0408EvPT_PKS1_i=0x084c038c _ZN7CHBListI9I084c0408E6insertEiiPKS0_=0x084c0408 _ZN9I084c1978C1Ev=0x084be008 _Z10hbListCopyI9I084c1978EvPT_PKS1_i=0x084c173c _ZN7CHBListI9I084c1978E6insertEiiPKS0_=0x084c1978 _ZN9I084c1d88C1Ev=0x084beedc _Z10hbListCopyI9I084c1d88EvPT_PKS1_i=0x084c1b4c _ZN7CHBListI9I084c1d88E6insertEiiPKS0_=0x084c1d88 _ZN9I08822cc8C1Ev=0x0881fbf0 _Z10hbListCopyI9I08822cc8EvPT_PKS1_i=0x08822c4c _ZN7CHBListI9I08822cc8E6insertEiiPKS0_=0x08822cc8 */
#include "CHBList.h"

struct I084a45b4 {
    I084a45b4();
    virtual ~I084a45b4();
    I084a45b4 &operator=(const I084a45b4 &e) __asm__("FUN_084a4510");
    char m_d[8];
};
template void CHBList<I084a45b4>::insert(int index, int n, const I084a45b4 *values);

struct I084a5d60 {
    I084a5d60();
    virtual ~I084a5d60();
    I084a5d60 &operator=(const I084a5d60 &e) __asm__("FUN_084a5914");
    char m_d[8];
};
template void CHBList<I084a5d60>::insert(int index, int n, const I084a5d60 *values);

struct I084a6170 {
    I084a6170();
    virtual ~I084a6170();
    I084a6170 &operator=(const I084a6170 &e) __asm__("FUN_084a593c");
    char m_d[8];
};
template void CHBList<I084a6170>::insert(int index, int n, const I084a6170 *values);

struct I084b5fe4 {
    I084b5fe4();
    virtual ~I084b5fe4();
    I084b5fe4 &operator=(const I084b5fe4 &e) __asm__("FUN_084b5f40");
    char m_d[8];
};
template void CHBList<I084b5fe4>::insert(int index, int n, const I084b5fe4 *values);

struct I084ba010 {
    I084ba010();
    virtual ~I084ba010();
    I084ba010 &operator=(const I084ba010 &e) __asm__("FUN_084b9b58");
    char m_d[8];
};
template void CHBList<I084ba010>::insert(int index, int n, const I084ba010 *values);

struct I084ba420 {
    I084ba420();
    virtual ~I084ba420();
    I084ba420 &operator=(const I084ba420 &e) __asm__("FUN_084b9b80");
    char m_d[8];
};
template void CHBList<I084ba420>::insert(int index, int n, const I084ba420 *values);

struct I084ba830 {
    I084ba830();
    virtual ~I084ba830();
    I084ba830 &operator=(const I084ba830 &e) __asm__("FUN_084b9ba8");
    char m_d[8];
};
template void CHBList<I084ba830>::insert(int index, int n, const I084ba830 *values);

struct I084bac40 {
    I084bac40();
    virtual ~I084bac40();
    I084bac40 &operator=(const I084bac40 &e) __asm__("FUN_084b9bd0");
    char m_d[8];
};
template void CHBList<I084bac40>::insert(int index, int n, const I084bac40 *values);

struct I084bb050 {
    I084bb050();
    virtual ~I084bb050();
    I084bb050 &operator=(const I084bb050 &e) __asm__("FUN_084b9bf8");
    char m_d[8];
};
template void CHBList<I084bb050>::insert(int index, int n, const I084bb050 *values);

struct I084bb460 {
    I084bb460();
    virtual ~I084bb460();
    I084bb460 &operator=(const I084bb460 &e) __asm__("FUN_084b9c20");
    char m_d[8];
};
template void CHBList<I084bb460>::insert(int index, int n, const I084bb460 *values);

struct I084bb870 {
    I084bb870();
    virtual ~I084bb870();
    I084bb870 &operator=(const I084bb870 &e) __asm__("FUN_084b9c48");
    char m_d[8];
};
template void CHBList<I084bb870>::insert(int index, int n, const I084bb870 *values);

struct I084c0408 {
    I084c0408();
    virtual ~I084c0408();
    I084c0408 &operator=(const I084c0408 &e) __asm__("FUN_084c0364");
    char m_d[8];
};
template void CHBList<I084c0408>::insert(int index, int n, const I084c0408 *values);

struct I084c1978 {
    I084c1978();
    virtual ~I084c1978();
    I084c1978 &operator=(const I084c1978 &e) __asm__("FUN_084c152c");
    char m_d[8];
};
template void CHBList<I084c1978>::insert(int index, int n, const I084c1978 *values);

struct I084c1d88 {
    I084c1d88();
    virtual ~I084c1d88();
    I084c1d88 &operator=(const I084c1d88 &e) __asm__("FUN_084c1554");
    char m_d[8];
};
template void CHBList<I084c1d88>::insert(int index, int n, const I084c1d88 *values);

struct I08822cc8 {
    I08822cc8();
    virtual ~I08822cc8();
    I08822cc8 &operator=(const I08822cc8 &e) __asm__("FUN_08822bc0");
    char m_d[76];
};
template void CHBList<I08822cc8>::insert(int index, int n, const I08822cc8 *values);

