/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN7CHBListI9E0848977cEC1ERKS1_=0x08489690 _ZN7CHBListI9E0848977cED1Ev=0x08480550 _ZN7CHBListI9E0848977cE4swapERS1_=0x08489750 _ZN7CHBListI9E0848977cEaSERKS1_=0x0848977c _ZN7CHBListI9E08489fe8EC1ERKS1_=0x08489f54 _ZN7CHBListI9E08489fe8ED1Ev=0x084804d0 _ZN7CHBListI9E08489fe8E4swapERS1_=0x08489724 _ZN7CHBListI9E08489fe8EaSERKS1_=0x08489fe8 _ZN7CHBListI9E0848a168EC1ERKS1_=0x0848a0d4 _ZN7CHBListI9E0848a168ED1Ev=0x084805a4 _ZN7CHBListI9E0848a168E4swapERS1_=0x084897bc _ZN7CHBListI9E0848a168EaSERKS1_=0x0848a168 _ZN7CHBListI9E084ab958EC1ERKS1_=0x084ab90c _ZN7CHBListI9E084ab958ED1Ev=0x084aafcc _ZN7CHBListI9E084ab958E4swapERS1_=0x084ab7e0 _ZN7CHBListI9E084ab958EaSERKS1_=0x084ab958 _ZN7CHBListI9E084aba34EC1ERKS1_=0x084ab9e8 _ZN7CHBListI9E084aba34ED1Ev=0x084aaff4 _ZN7CHBListI9E084aba34E4swapERS1_=0x084ab80c _ZN7CHBListI9E084aba34EaSERKS1_=0x084aba34 _ZN7CHBListI9E084abb10EC1ERKS1_=0x084abac4 _ZN7CHBListI9E084abb10ED1Ev=0x084ab01c _ZN7CHBListI9E084abb10E4swapERS1_=0x084ab838 _ZN7CHBListI9E084abb10EaSERKS1_=0x084abb10 _ZN7CHBListI9E084abbecEC1ERKS1_=0x084abba0 _ZN7CHBListI9E084abbecED1Ev=0x084ab044 _ZN7CHBListI9E084abbecE4swapERS1_=0x084ab864 _ZN7CHBListI9E084abbecEaSERKS1_=0x084abbec _ZN7CHBListI9E08822b50EC1ERKS1_=0x08822a90 _ZN7CHBListI9E08822b50ED1Ev=0x0881fa74 _ZN7CHBListI9E08822b50E4swapERS1_=0x08822b24 _ZN7CHBListI9E08822b50EaSERKS1_=0x08822b50 _ZN7CHBListI9E0882df00EC1ERKS1_=0x0882cb0c _ZN7CHBListI9E0882df00ED1Ev=0x0882c4b8 _ZN7CHBListI9E0882df00E4swapERS1_=0x0882ded4 _ZN7CHBListI9E0882df00EaSERKS1_=0x0882df00 _ZN7CHBListI9E08985b70EC1ERKS1_=0x08985adc _ZN7CHBListI9E08985b70ED1Ev=0x08985768 _ZN7CHBListI9E08985b70E4swapERS1_=0x089856dc _ZN7CHBListI9E08985b70EaSERKS1_=0x08985b70 */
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

struct E0848977c { char m[4]; };

template <> CHBList<E0848977c>::CHBList(const CHBList &other);
template <> CHBList<E0848977c>::~CHBList();
template <> void CHBList<E0848977c>::swap(CHBList &other);

template CHBList<E0848977c> &CHBList<E0848977c>::operator=(const CHBList &other);

struct E08489fe8 { char m[8]; };

template <> CHBList<E08489fe8>::CHBList(const CHBList &other);
template <> CHBList<E08489fe8>::~CHBList();
template <> void CHBList<E08489fe8>::swap(CHBList &other);

template CHBList<E08489fe8> &CHBList<E08489fe8>::operator=(const CHBList &other);

struct E0848a168 { char m[24]; };

template <> CHBList<E0848a168>::CHBList(const CHBList &other);
template <> CHBList<E0848a168>::~CHBList();
template <> void CHBList<E0848a168>::swap(CHBList &other);

template CHBList<E0848a168> &CHBList<E0848a168>::operator=(const CHBList &other);

struct E084ab958 { char m[4]; };

template <> CHBList<E084ab958>::CHBList(const CHBList &other);
template <> CHBList<E084ab958>::~CHBList();
template <> void CHBList<E084ab958>::swap(CHBList &other);

template CHBList<E084ab958> &CHBList<E084ab958>::operator=(const CHBList &other);

struct E084aba34 { char m[4]; };

template <> CHBList<E084aba34>::CHBList(const CHBList &other);
template <> CHBList<E084aba34>::~CHBList();
template <> void CHBList<E084aba34>::swap(CHBList &other);

template CHBList<E084aba34> &CHBList<E084aba34>::operator=(const CHBList &other);

struct E084abb10 { char m[4]; };

template <> CHBList<E084abb10>::CHBList(const CHBList &other);
template <> CHBList<E084abb10>::~CHBList();
template <> void CHBList<E084abb10>::swap(CHBList &other);

template CHBList<E084abb10> &CHBList<E084abb10>::operator=(const CHBList &other);

struct E084abbec { char m[4]; };

template <> CHBList<E084abbec>::CHBList(const CHBList &other);
template <> CHBList<E084abbec>::~CHBList();
template <> void CHBList<E084abbec>::swap(CHBList &other);

template CHBList<E084abbec> &CHBList<E084abbec>::operator=(const CHBList &other);

struct E08822b50 { char m[8]; };

template <> CHBList<E08822b50>::CHBList(const CHBList &other);
template <> CHBList<E08822b50>::~CHBList();
template <> void CHBList<E08822b50>::swap(CHBList &other);

template CHBList<E08822b50> &CHBList<E08822b50>::operator=(const CHBList &other);

struct E0882df00 { char m[4]; };

template <> CHBList<E0882df00>::CHBList(const CHBList &other);
template <> CHBList<E0882df00>::~CHBList();
template <> void CHBList<E0882df00>::swap(CHBList &other);

template CHBList<E0882df00> &CHBList<E0882df00>::operator=(const CHBList &other);

struct E08985b70 { char m[24]; };

template <> CHBList<E08985b70>::CHBList(const CHBList &other);
template <> CHBList<E08985b70>::~CHBList();
template <> void CHBList<E08985b70>::swap(CHBList &other);

template CHBList<E08985b70> &CHBList<E08985b70>::operator=(const CHBList &other);

