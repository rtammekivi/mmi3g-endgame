/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-mv2trace/hb */
/* asmtree-syms: _ZNK7CHBListI9E0804455cEixEi=0x0804455c _ZNK7CHBListI9E080445a8EixEi=0x080445a8 _ZN7CHBListI9E080445f8EixEi=0x080445f8 _ZN7CHBListI9E08044630EixEi=0x08044630 _ZN7CHBListI9E08047c90EixEi=0x08047c90 _ZN7CHBListI9E08047cc8EixEi=0x08047cc8 _ZN7CHBListI9E08047fc4EixEi=0x08047fc4 _ZNK7CHBListI9E08048104EixEi=0x08048104 _ZNK7CHBListI9E0804b590EixEi=0x0804b590 _ZN7CHBListI9E0804c2f8EixEi=0x0804c2f8 */
#include "CHBList.h"

struct E0804455c { char m_d[8]; };
template const E0804455c &CHBList<E0804455c>::operator[](int i) const;

struct E080445a8 { char m_d[16]; };
template const E080445a8 &CHBList<E080445a8>::operator[](int i) const;

struct E080445f8 { char m_d[16]; };
template E080445f8 &CHBList<E080445f8>::operator[](int i);

struct E08044630 { char m_d[8]; };
template E08044630 &CHBList<E08044630>::operator[](int i);

struct E08047c90 { char m_d[64]; };
template E08047c90 &CHBList<E08047c90>::operator[](int i);

struct E08047cc8 { char m_d[4]; };
template E08047cc8 &CHBList<E08047cc8>::operator[](int i);

struct E08047fc4 { char m_d[1]; };
template E08047fc4 &CHBList<E08047fc4>::operator[](int i);

struct E08048104 { char m_d[4]; };
template const E08048104 &CHBList<E08048104>::operator[](int i) const;

struct E0804b590 { char m_d[8]; };
template const E0804b590 &CHBList<E0804b590>::operator[](int i) const;

struct E0804c2f8 { char m_d[4]; };
template E0804c2f8 &CHBList<E0804c2f8>::operator[](int i);
