/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN9I0868bb34C1Ev=0x0868ad04 _ZN9I0868bb34D1Ev=0x0868a3bc _Z10hbListCopyI9I0868bb34EvPT_PKS1_i=0x0868b8bc _ZN7CHBListI9I0868bb34E6insertEiiPKS0_=0x0868bb34 _ZN9I0868c124C1Ev=0x0868ad8c _ZN9I0868c124D1Ev=0x0868a5d8 _Z10hbListCopyI9I0868c124EvPT_PKS1_i=0x0868c0a8 _ZN7CHBListI9I0868c124E6insertEiiPKS0_=0x0868c124 _ZN9I0869b3fcC1Ev=0x086d0274 _Z10hbListCopyI9I0869b3fcEvPT_PKS1_i=0x0869b380 _ZN7CHBListI9I0869b3fcE6insertEiiPKS0_=0x0869b3fc _Z10hbListCopyI9I0869cba4EvPT_PKS1_i=0x0869c308 _ZN7CHBListI9I0869cba4E6insertEiiPKS0_=0x0869cba4 _ZN9I086a236cC1Ev=0x086a1458 _ZN9I086a236cD1Ev=0x086a13d6 _Z10hbListCopyI9I086a236cEvPT_PKS1_i=0x086a22f0 _ZN7CHBListI9I086a236cE6insertEiiPKS0_=0x086a236c _ZN9I086bd574C1Ev=0x086bcfb0 _ZN9I086bd574D1Ev=0x086bcd44 _Z10hbListCopyI9I086bd574EvPT_PKS1_i=0x086bd4f8 _ZN7CHBListI9I086bd574E6insertEiiPKS0_=0x086bd574 _ZN9I086c828cC1Ev=0x086c79cc _ZN9I086c828cD1Ev=0x08609ae0 _Z10hbListCopyI9I086c828cEvPT_PKS1_i=0x086c7e84 _ZN7CHBListI9I086c828cE6insertEiiPKS0_=0x086c828c _ZN9I086c9048C1Ev=0x086c8708 _ZN9I086c9048D1Ev=0x08609ae0 _Z10hbListCopyI9I086c9048EvPT_PKS1_i=0x086c8fcc _ZN7CHBListI9I086c9048E6insertEiiPKS0_=0x086c9048 _ZN9I086cabc0C1Ev=0x086c9bfc _ZN9I086cabc0D1Ev=0x08609ae0 _Z10hbListCopyI9I086cabc0EvPT_PKS1_i=0x086ca7bc _ZN7CHBListI9I086cabc0E6insertEiiPKS0_=0x086cabc0 _ZN9I086cce04C1Ev=0x086cc6ac _ZN9I086cce04D1Ev=0x086cc628 _Z10hbListCopyI9I086cce04EvPT_PKS1_i=0x086ccd88 _ZN7CHBListI9I086cce04E6insertEiiPKS0_=0x086cce04 _ZN9I086d3254C1Ev=0x086ab764 _ZN9I086d3254D1Ev=0x08609ae0 _Z10hbListCopyI9I086d3254EvPT_PKS1_i=0x086d31d8 _ZN7CHBListI9I086d3254E6insertEiiPKS0_=0x086d3254 _ZN9I086ecaa4C1Ev=0x086ec4bc _ZN9I086ecaa4D1Ev=0x086ec494 _Z10hbListCopyI9I086ecaa4EvPT_PKS1_i=0x086eca28 _ZN7CHBListI9I086ecaa4E6insertEiiPKS0_=0x086ecaa4 _ZN9I086efe74C1Ev=0x086efb60 _Z10hbListCopyI9I086efe74EvPT_PKS1_i=0x086efdf8 _ZN7CHBListI9I086efe74E6insertEiiPKS0_=0x086efe74 _ZN9I086f0034C1Ev=0x08544de4 _ZN9I086f0034D1Ev=0x08544564 _Z10hbListCopyI9I086f0034EvPT_PKS1_i=0x085459b8 _ZN7CHBListI9I086f0034E6insertEiiPKS0_=0x086f0034 _ZN9I086f3734C1Ev=0x086f2784 _ZN9I086f3734D1Ev=0x086f1f52 _Z10hbListCopyI9I086f3734EvPT_PKS1_i=0x086f36b8 _ZN7CHBListI9I086f3734E6insertEiiPKS0_=0x086f3734 _ZN9I086f49a0C1Ev=0x086f2b92 _ZN9I086f49a0D1Ev=0x086f2ba6 _Z10hbListCopyI9I086f49a0EvPT_PKS1_i=0x086f4924 _ZN7CHBListI9I086f49a0E6insertEiiPKS0_=0x086f49a0 _ZN9I086f6df4C1Ev=0x086f5f84 _Z10hbListCopyI9I086f6df4EvPT_PKS1_i=0x086f60fc _ZN7CHBListI9I086f6df4E6insertEiiPKS0_=0x086f6df4 _ZN9I086fe298C1Ev=0x086fd968 _ZN9I086fe298D1Ev=0x086fd788 _Z10hbListCopyI9I086fe298EvPT_PKS1_i=0x086fe21c _ZN7CHBListI9I086fe298E6insertEiiPKS0_=0x086fe298 */
#include "CHBList.h"

struct I0868bb34 {
    I0868bb34();
    ~I0868bb34();
    I0868bb34 &operator=(const I0868bb34 &e) __asm__("FUN_0868b7f0");
    char m_d[20];
};
template void CHBList<I0868bb34>::insert(int index, int n, const I0868bb34 *values);

struct I0868c124 {
    I0868c124();
    ~I0868c124();
    I0868c124 &operator=(const I0868c124 &e) __asm__("FUN_0868c070");
    char m_d[8];
};
template void CHBList<I0868c124>::insert(int index, int n, const I0868c124 *values);

struct I0869b3fc {
    I0869b3fc();
    virtual ~I0869b3fc();
    I0869b3fc &operator=(const I0869b3fc &e) __asm__("FUN_0869b248");
    char m_d[56];
};
template void CHBList<I0869b3fc>::insert(int index, int n, const I0869b3fc *values);

struct I0869cba4 { int m[2]; };
template void CHBList<I0869cba4>::insert(int index, int n, const I0869cba4 *values);

struct I086a236c {
    I086a236c();
    ~I086a236c();
    I086a236c &operator=(const I086a236c &e) __asm__("FUN_086a13e4");
    char m_d[8];
};
template void CHBList<I086a236c>::insert(int index, int n, const I086a236c *values);

struct I086bd574 {
    I086bd574();
    ~I086bd574();
    I086bd574 &operator=(const I086bd574 &e) __asm__("FUN_086bcd5c");
    char m_d[8];
};
template void CHBList<I086bd574>::insert(int index, int n, const I086bd574 *values);

struct I086c828c {
    I086c828c();
    ~I086c828c();
    I086c828c &operator=(const I086c828c &e) __asm__("FUN_086c7e54");
    char m_d[24];
};
template void CHBList<I086c828c>::insert(int index, int n, const I086c828c *values);

struct I086c9048 {
    I086c9048();
    ~I086c9048();
    I086c9048 &operator=(const I086c9048 &e) __asm__("FUN_086c8e04");
    char m_d[20];
};
template void CHBList<I086c9048>::insert(int index, int n, const I086c9048 *values);

struct I086cabc0 {
    I086cabc0();
    ~I086cabc0();
    I086cabc0 &operator=(const I086cabc0 &e) __asm__("FUN_086ca784");
    char m_d[32];
};
template void CHBList<I086cabc0>::insert(int index, int n, const I086cabc0 *values);

struct I086cce04 {
    I086cce04();
    ~I086cce04();
    I086cce04 &operator=(const I086cce04 &e) __asm__("FUN_086cc636");
    char m_d[8];
};
template void CHBList<I086cce04>::insert(int index, int n, const I086cce04 *values);

struct I086d3254 {
    I086d3254();
    ~I086d3254();
    I086d3254 &operator=(const I086d3254 &e) __asm__("FUN_086d31a4");
    char m_d[28];
};
template void CHBList<I086d3254>::insert(int index, int n, const I086d3254 *values);

struct I086ecaa4 {
    I086ecaa4();
    ~I086ecaa4();
    I086ecaa4 &operator=(const I086ecaa4 &e) __asm__("FUN_086ec9f8");
    char m_d[16];
};
template void CHBList<I086ecaa4>::insert(int index, int n, const I086ecaa4 *values);

struct I086efe74 {
    I086efe74();
    virtual ~I086efe74();
    I086efe74 &operator=(const I086efe74 &e) __asm__("FUN_086efbcc");
    char m_d[36];
};
template void CHBList<I086efe74>::insert(int index, int n, const I086efe74 *values);

struct I086f0034 {
    I086f0034();
    ~I086f0034();
    I086f0034 &operator=(const I086f0034 &e) __asm__("FUN_0854598c");
    char m_d[44];
};
template void CHBList<I086f0034>::insert(int index, int n, const I086f0034 *values);

struct I086f3734 {
    I086f3734();
    ~I086f3734();
    I086f3734 &operator=(const I086f3734 &e) __asm__("FUN_086f3110");
    char m_d[12];
};
template void CHBList<I086f3734>::insert(int index, int n, const I086f3734 *values);

struct I086f49a0 {
    I086f49a0();
    ~I086f49a0();
    I086f49a0 &operator=(const I086f49a0 &e) __asm__("FUN_086f4908");
    char m_d[8];
};
template void CHBList<I086f49a0>::insert(int index, int n, const I086f49a0 *values);

struct I086f6df4 {
    I086f6df4();
    I086f6df4 &operator=(const I086f6df4 &e) __asm__("FUN_086f5f9c");
    char m_d[16];
};
template void CHBList<I086f6df4>::insert(int index, int n, const I086f6df4 *values);

struct I086fe298 {
    I086fe298();
    ~I086fe298();
    I086fe298 &operator=(const I086fe298 &e) __asm__("FUN_086fd798");
    char m_d[24];
};
template void CHBList<I086fe298>::insert(int index, int n, const I086fe298 *values);

