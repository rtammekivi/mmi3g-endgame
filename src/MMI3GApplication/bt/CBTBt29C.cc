/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN7CHBListI9E0883e8a4EC1ERKS1_=0x0883e810 _ZN7CHBListI9E0883e8a4ED1Ev=0x08839524 _ZN7CHBListI9E0883e8a4E4swapERS1_=0x08839cf0 _ZN7CHBListI9E0883e8a4EaSERKS1_=0x0883e8a4 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

template <class T> CHBList<T> &CHBList<T>::operator=(const CHBList &other)
{
    if (this != &other) {
        CHBList tmp(other);
        swap(tmp);
    }
    return *this;
}

struct E0883e8a4 { char m[12]; };

template <> CHBList<E0883e8a4>::CHBList(const CHBList &other);
template <> CHBList<E0883e8a4>::~CHBList();
template <> void CHBList<E0883e8a4>::swap(CHBList &other);

template CHBList<E0883e8a4> &CHBList<E0883e8a4>::operator=(const CHBList &other);

