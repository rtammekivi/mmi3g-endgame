/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-mv2trace/hb */
/* asmtree-syms: _Znaj=0x08045874 _ZdaPv=0x080458b0 _ZN7CHBListIcEC1Ei=0x08047bc0 _ZN7CHBListIjEC1Ei=0x0804c23c _Z10hbListCopyIjEvPT_PKS0_i=0x0804c07c _ZN7CHBListIjE7reserveEi=0x0804c344 _ZN7CHBListIjE6resizeEiRKj=0x0804c3b4 _ZN7CHBListIsE4swapERS0_=0x08048498 */
#include "CHBList.h"

template CHBList<char>::CHBList(int capacity);
template CHBList<unsigned int>::CHBList(int capacity);
template void CHBList<unsigned int>::reserve(int n);
template void CHBList<unsigned int>::resize(int n, const unsigned int &fill);
template void CHBList<short>::swap(CHBList<short> &other);
