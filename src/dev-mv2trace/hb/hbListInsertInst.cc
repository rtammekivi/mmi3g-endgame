/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-mv2trace/hb */
/* asmtree-syms: _Znaj=0x08045874 _ZdaPv=0x080458b0 _ZN9I08044a20C1Ev=0x080444e0 _ZN9I08044a20D1Ev=0x0804434c _ZN9I08044a20aSERKS_=0x080449a8 _Z10hbListCopyI9I08044a20EvPT_PKS1_i=0x080449c4 _ZN7CHBListI9I08044a20E6insertEiiPKS0_=0x08044a20 _ZN9I08044d9cC1Ev=0x0804440c _ZN9I08044d9cD1Ev=0x080442f4 _ZN9I08044d9caSERKS_=0x08044d1c _Z10hbListCopyI9I08044d9cEvPT_PKS1_i=0x08044d40 _ZN7CHBListI9I08044d9cE6insertEiiPKS0_=0x08044d9c _ZN9I0804885cC1Ev=0x08047e48 _ZN9I0804885cD1Ev=0x08047a54 _ZN9I0804885caSERKS_=0x080487d4 _Z10hbListCopyI9I0804885cEvPT_PKS1_i=0x08048800 _ZN7CHBListI9I0804885cE6insertEiiPKS0_=0x0804885c _Z10hbListCopyIcEvPT_PKS0_i=0x08047994 _ZN7CHBListIcE6insertEiiPKc=0x08048558 _Z10hbListCopyIiEvPT_PKS0_i=0x08046a04 _ZN7CHBListIiE6insertEiiPKi=0x08048644 _Z10hbListCopyIjEvPT_PKS0_i=0x0804c07c _ZN7CHBListIjE6insertEiiPKj=0x0804c4ec */
#include "CHBList.h"

struct I08044a20 {
    char m_d[8];
    I08044a20();
    ~I08044a20();
    I08044a20 &operator=(const I08044a20 &);
};
template void CHBList<I08044a20>::insert(int index, int n, const I08044a20 *values);

struct I08044d9c {
    char m_d[16];
    I08044d9c();
    ~I08044d9c();
    I08044d9c &operator=(const I08044d9c &);
};
template void CHBList<I08044d9c>::insert(int index, int n, const I08044d9c *values);

struct I0804885c {
    char m_d[64];
    I0804885c();
    ~I0804885c();
    I0804885c &operator=(const I0804885c &);
};
template void CHBList<I0804885c>::insert(int index, int n, const I0804885c *values);

template void CHBList<char>::insert(int index, int n, const char *values);

template void CHBList<int>::insert(int index, int n, const int *values);

template void CHBList<unsigned int>::insert(int index, int n, const unsigned int *values);
