/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN7CHBListI9CHBStringE4swapERS1_=0x080b11e4 _ZN7CHBListI9CHBStringEaSERKS1_=0x080b1208 */
#include "CHBString.h"
#include "CHBList.h"

template <> CHBList<CHBString>::CHBList(const CHBList &other);
template <> CHBList<CHBString>::~CHBList();
template <> void CHBList<CHBString>::swap(CHBList &other);

template <class T> CHBList<T> &CHBList<T>::operator=(const CHBList &other)
{
    if (this != &other) {
        CHBList copy(other);
        swap(copy);
    }
    return *this;
}

template CHBList<CHBString> &CHBList<CHBString>::operator=(const CHBList<CHBString> &other);
