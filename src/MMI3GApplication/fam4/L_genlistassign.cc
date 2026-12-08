/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN7CHBListI9E086c5ffcEC1ERKS1_=0x08635404 _ZN7CHBListI9E086c5ffcED1Ev=0x0860ca4c _ZN7CHBListI9E086c5ffcE4swapERS1_=0x086c5fd0 _ZN7CHBListI9E086c5ffcEaSERKS1_=0x086c5ffc _ZN7CHBListI9E086f6b58EC1ERKS1_=0x086f6178 _ZN7CHBListI9E086f6b58ED1Ev=0x086f60d4 _ZN7CHBListI9E086f6b58E4swapERS1_=0x086f6b2c _ZN7CHBListI9E086f6b58EaSERKS1_=0x086f6b58 */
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

struct E086c5ffc { char m[12]; };

template <> CHBList<E086c5ffc>::CHBList(const CHBList &other);
template <> CHBList<E086c5ffc>::~CHBList();
template <> void CHBList<E086c5ffc>::swap(CHBList &other);

template CHBList<E086c5ffc> &CHBList<E086c5ffc>::operator=(const CHBList &other);

struct E086f6b58 { char m[16]; };

template <> CHBList<E086f6b58>::CHBList(const CHBList &other);
template <> CHBList<E086f6b58>::~CHBList();
template <> void CHBList<E086f6b58>::swap(CHBList &other);

template CHBList<E086f6b58> &CHBList<E086f6b58>::operator=(const CHBList &other);

